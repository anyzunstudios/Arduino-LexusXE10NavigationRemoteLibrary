#include "LexusXE10NavigationRemote.h"
#include <string.h>

namespace nec {
namespace {
#if defined(ARDUINO_ARCH_AVR)
constexpr uint8_t SIZE=64;
#else
constexpr uint8_t SIZE=128;
#endif
constexpr uint8_t MASK=SIZE-1;
struct Pulse { uint32_t end,width; uint8_t level; };
volatile Pulse ring[SIZE];
volatile uint8_t head=0,tail=0;
volatile uint32_t dropped=0,lastEdge=0;
volatile uint8_t lastLevel=1;
uint8_t inputPin=DEFAULT_PIN;
bool inverted=false, running=false;
uint32_t reportedDropped=0;
Decoder decoder;

#if defined(ARDUINO_ARCH_ESP32)
portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;
#define NEC_ISR ARDUINO_ISR_ATTR
void lock() { portENTER_CRITICAL(&mux); }
void unlock() { portEXIT_CRITICAL(&mux); }
#else
#define NEC_ISR
void lock() { noInterrupts(); }
void unlock() { interrupts(); }
#endif

uint8_t NEC_ISR readLevel() {
  const uint8_t level=digitalRead(inputPin)==HIGH;
  return inverted ? !level : level;
}
void NEC_ISR onEdge() {
  const uint32_t now=micros();
  const uint8_t current=readLevel();
#if defined(ARDUINO_ARCH_ESP32)
  portENTER_CRITICAL_ISR(&mux);
#endif
  const uint8_t previous=lastLevel;
  if (current!=previous) {
    const uint32_t width=now-lastEdge;
    lastEdge=now; lastLevel=current;
    const uint8_t next=(head+1)&MASK;
    if (next==tail) ++dropped;
    else {
      ring[head].end=now; ring[head].width=width; ring[head].level=previous;
      head=next;
    }
  }
#if defined(ARDUINO_ARCH_ESP32)
  portEXIT_CRITICAL_ISR(&mux);
#endif
}
}

bool begin(uint8_t pin,bool activeLow) {
  end();
  const int irq=digitalPinToInterrupt(pin);
#ifdef NOT_AN_INTERRUPT
  if (irq==NOT_AN_INTERRUPT) return false;
#else
  if (irq<0) return false;
#endif
  inputPin=pin; inverted=!activeLow;
  pinMode(inputPin,INPUT);
  lastLevel=readLevel(); lastEdge=micros();
  running=true;
  attachInterrupt(irq,onEdge,CHANGE);
  return true;
}
void end() {
  if (running) detachInterrupt(digitalPinToInterrupt(inputPin));
  running=false;
  lock();
  head=tail=0; dropped=0;
  unlock();
  reportedDropped=0;
  decoder.reset();
}
bool read(Frame& frame) {
  if (!running) return false;
  // Bound one call even when the signal is noisy.
  for (uint8_t i=0;i<SIZE;++i) {
    Pulse p;
    lock();
    if (dropped) {
      reportedDropped+=dropped; dropped=0; tail=head;
      unlock();
      decoder.reset(); return false;
    }
    if (tail==head) { unlock(); return false; }
    p.end=ring[tail].end; p.width=ring[tail].width; p.level=ring[tail].level;
    tail=(tail+1)&MASK;
    unlock();
    if (decoder.feed(p.level,p.width,p.end,frame)) return true;
  }
  return false;
}
bool readLexus(Frame& frame) {
  return readLexus(frame,RemoteProfile::Wired);
}
bool readLexus(Frame& frame,RemoteProfile profile) {
  for (uint8_t i=0;i<8 && read(frame);++i) {
    if (frame.valid && frame.extended && frame.address==0x4480 &&
        strcmp(buttonName(frame,profile),"UNKNOWN")!=0) return true;
  }
  return false;
}
uint32_t takeDropped() {
  uint32_t result=reportedDropped; reportedDropped=0; return result;
}
}
