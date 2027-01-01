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
// Keep the legacy capture state lazy, so a sketch using only LexusRemote
// does not reserve a second, unused capture ring on a 2 KB AVR.
struct LegacyCapture {
  volatile Pulse ring[SIZE];
  volatile uint8_t head=0,tail=0;
  volatile uint32_t dropped=0,lastEdge=0;
  volatile uint8_t lastLevel=1;
  uint8_t inputPin=DEFAULT_PIN;
  bool inverted=false, running=false;
  uint32_t reportedDropped=0;
  Decoder decoder;
};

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

LegacyCapture& NEC_ISR legacy() {
  static LegacyCapture capture;
  return capture;
}
uint8_t NEC_ISR readLevel() {
  auto& c=legacy();
  const uint8_t level=digitalRead(c.inputPin)==HIGH;
  return c.inverted ? !level : level;
}
void NEC_ISR onEdge() {
  auto& c=legacy();
  const uint32_t now=micros();
  const uint8_t current=readLevel();
#if defined(ARDUINO_ARCH_ESP32)
  portENTER_CRITICAL_ISR(&mux);
#endif
  const uint8_t previous=c.lastLevel;
  if (current!=previous) {
    const uint32_t width=now-c.lastEdge;
    c.lastEdge=now; c.lastLevel=current;
    const uint8_t next=(c.head+1)&MASK;
    if (next==c.tail) ++c.dropped;
    else {
      c.ring[c.head].end=now; c.ring[c.head].width=width; c.ring[c.head].level=previous;
      c.head=next;
    }
  }
#if defined(ARDUINO_ARCH_ESP32)
  portEXIT_CRITICAL_ISR(&mux);
#endif
}
}

bool begin(uint8_t pin,bool activeLow) {
  auto& c=legacy();
  end();
  const int irq=digitalPinToInterrupt(pin);
#ifdef NOT_AN_INTERRUPT
  if (irq==NOT_AN_INTERRUPT) return false;
#else
  if (irq<0) return false;
#endif
  c.inputPin=pin; c.inverted=!activeLow;
  pinMode(c.inputPin,INPUT);
  c.lastLevel=readLevel(); c.lastEdge=micros();
  c.running=true;
  attachInterrupt(irq,onEdge,CHANGE);
  return true;
}
void end() {
  auto& c=legacy();
  if (c.running) detachInterrupt(digitalPinToInterrupt(c.inputPin));
  c.running=false;
  lock();
  c.head=c.tail=0; c.dropped=0;
  unlock();
  c.reportedDropped=0;
  c.decoder.reset();
}
bool read(Frame& frame) {
  auto& c=legacy();
  if (!c.running) return false;
  // Bound one call even when the signal is noisy.
  for (uint8_t i=0;i<SIZE;++i) {
    Pulse p;
    lock();
    if (c.dropped) {
      c.reportedDropped+=c.dropped; c.dropped=0; c.tail=c.head;
      unlock();
      c.decoder.reset(); return false;
    }
    if (c.tail==c.head) { unlock(); return false; }
    p.end=c.ring[c.tail].end; p.width=c.ring[c.tail].width; p.level=c.ring[c.tail].level;
    c.tail=(c.tail+1)&MASK;
    unlock();
    if (c.decoder.feed(p.level,p.width,p.end,frame)) return true;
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
  auto& c=legacy();
  uint32_t result=c.reportedDropped; c.reportedDropped=0; return result;
}
}
