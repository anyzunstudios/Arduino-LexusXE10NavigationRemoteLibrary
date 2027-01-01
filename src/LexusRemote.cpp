#include "LexusRemote.h"

#if defined(ARDUINO_ARCH_ESP32)
#define LEXUS_ISR ARDUINO_ISR_ATTR
namespace {
portMUX_TYPE captureMux=portMUX_INITIALIZER_UNLOCKED;
void lockCapture() { portENTER_CRITICAL(&captureMux); }
void unlockCapture() { portEXIT_CRITICAL(&captureMux); }
}
#else
#define LEXUS_ISR
namespace {
void lockCapture() { noInterrupts(); }
void unlockCapture() { interrupts(); }
}
#endif

using B=nec::ButtonId;
LexusRemote* LexusRemote::slots_[2]={nullptr,nullptr};

void LEXUS_ISR LexusRemote::edge0() { if (slots_[0]) slots_[0]->captureEdge(); }
void LEXUS_ISR LexusRemote::edge1() { if (slots_[1]) slots_[1]->captureEdge(); }
void LEXUS_ISR LexusRemote::captureEdge() {
#if defined(ARDUINO_ARCH_ESP32)
  portENTER_CRITICAL_ISR(&captureMux);
#endif
  const uint32_t now=micros();
  uint8_t level=digitalRead(pin_)==HIGH;
  if (inverted_) level=!level;
  if (level!=lastLevel_) {
    const uint32_t width=now-lastEdge_;
    const uint8_t n=next(head_);
    if (n==tail_) ++dropped_;
    else {
      ring_[head_].end=now;
      // Saturated idle gaps are never valid NEC marks/spaces; end stays exact.
      ring_[head_].widthLevel=uint16_t((width>32767u ? 32767u : width)<<1)|lastLevel_;
      head_=n;
    }
    lastEdge_=now; lastLevel_=level;
  }
#if defined(ARDUINO_ARCH_ESP32)
  portEXIT_CRITICAL_ISR(&captureMux);
#endif
}

bool LexusRemote::begin(uint8_t pin,nec::RemoteProfile type,bool activeLow) {
  end();
  if (type!=RemoteTypeWired && type!=RemoteTypeIR) return false;
  const int irq=digitalPinToInterrupt(pin);
#ifdef NOT_AN_INTERRUPT
  if (irq==NOT_AN_INTERRUPT) return false;
#else
  if (irq<0) return false;
#endif
  int8_t freeSlot=-1;
  for (int8_t i=0;i<2;++i) {
    if (slots_[i] && (slots_[i]->pin_==pin || slots_[i]->irq_==irq)) return false;
    if (!slots_[i] && freeSlot<0) freeSlot=i;
  }
  if (freeSlot<0) return false;
  pin_=pin; irq_=irq; slot_=freeSlot; profile_=type; inverted_=!activeLow;
  pinMode(pin_,INPUT);
  uint8_t level=digitalRead(pin_)==HIGH;
  lastLevel_=inverted_ ? !level : level;
  lastEdge_=micros();
  lockCapture(); slots_[slot_]=this; unlockCapture();
  attachInterrupt(irq_,slot_==0 ? edge0 : edge1,CHANGE);
  return true;
}
void LexusRemote::end() {
  if (slot_>=0) {
    detachInterrupt(irq_);
    lockCapture(); slots_[slot_]=nullptr; unlockCapture();
    slot_=-1;
  }
  head_=tail_=0; dropped_=0; reportedDropped_=0; decoder_.reset();
  resetStates();
}
bool LexusRemote::setTiming(uint32_t pressedMs,uint32_t heldMs,uint32_t releasedMs) {
  if (pressedMs>heldMs || heldMs>60000u || releasedMs==0 || releasedMs>60000u)
    return false;
  pressedMs_=pressedMs; heldMs_=heldMs; releasedMs_=releasedMs;
  return true;
}
LexusButton& LexusRemote::state(B id) {
  switch(id) {
    case B::Menu: return MENU;
    case B::Map: return MAP;
    case B::Destination: return DESTINATION;
    case B::Up: return UP;
    case B::Down: return DOWN;
    case B::Right: return RIGHT;
    case B::Left: return LEFT;
    case B::UpRight: return UP_RIGHT;
    case B::DownRight: return DOWN_RIGHT;
    case B::UpLeft: return UP_LEFT;
    case B::DownLeft: return DOWN_LEFT;
    case B::Enter: return ENTER;
    case B::Plus: return PLUS;
    case B::Minus: return MINUS;
    case B::Back: return BACK;
    case B::Off: return OFF;
    case B::Display: return DISP;
    case B::Info: return INFO;
    default: return MENU; // Internal callers never pass Unknown.
  }
}
void LexusRemote::resetStates() {
  for (uint8_t i=0;i<uint8_t(B::Unknown);++i) state(B(i))=LexusButton{};
  active_=B::Unknown; RawAvailable=false;
  AnyJustPressed=AnyJustHeld=AnyJustReleased=false;
  RemoteRawID=0; RemoteDataRaw=0; RemoteCommandRaw=0;
  LastButtonName="UNKNOWN"; syncState();
}
void LexusRemote::clearEvents() {
  RawAvailable=false;
  AnyJustPressed=AnyJustHeld=AnyJustReleased=false;
  for (uint8_t i=0;i<uint8_t(B::Unknown);++i) {
    auto& button=state(B(i));
    button.JustPressed=button.JustHeld=button.JustReleased=false;
  }
}
void LexusRemote::release() {
  if (active_==B::Unknown) return;
  auto& button=state(active_);
  if (button.Pressed) { button.JustReleased=true; AnyJustReleased=true; }
  button.Pressed=button.Held=false; button.PressedMs=0;
  active_=B::Unknown;
}
void LexusRemote::accept(const nec::Frame& f,uint32_t end) {
  if (!f.valid) return;
  RawAvailable=true; RemoteRawID=f.address; RemoteDataRaw=f.raw; RemoteCommandRaw=f.command;
  const B id=nec::buttonId(f.address,f.command,f.extended,f.valid,profile_);
  if (id==B::Unknown) return; // Cannot extend a valid button's lifetime.
  if (active_!=B::Unknown && (id!=active_ || uint32_t(end-lastEnd_)>=releasedMs_*1000u))
    release();
  if (active_==B::Unknown) {
    active_=id; firstStart_=f.start_us;
  }
  lastEnd_=end;
  LastButtonName=nec::buttonName(id,profile_);
  auto& button=state(id);
  const uint32_t duration=uint32_t(f.start_us-firstStart_)/1000u;
  // Only a new valid frame can promote a pending press or confirm Held.
  if (!button.Pressed && duration>=pressedMs_) {
    button.Pressed=true; button.JustPressed=true; AnyJustPressed=true;
  }
  if (button.Pressed) {
    button.PressedMs=duration;
    if (!button.Held && duration>=heldMs_) {
      button.Held=true; button.JustHeld=true; AnyJustHeld=true;
    }
  }
}
void LexusRemote::syncState() {
  DETAIL=profile_==RemoteTypeIR ? MINUS : PLUS;
  WIDE=profile_==RemoteTypeIR ? PLUS : MINUS;
  AnyPressed=active_!=B::Unknown && state(active_).Pressed;
  AnyHeld=AnyPressed && state(active_).Held;
  Joystick.X=Joystick.Y=0;
  if (!AnyPressed) return;
  switch(active_) {
    case B::Up: Joystick.Y=1; break;
    case B::Down: Joystick.Y=-1; break;
    case B::Right: Joystick.X=1; break;
    case B::Left: Joystick.X=-1; break;
    case B::UpRight: Joystick.X=1; Joystick.Y=1; break;
    case B::DownRight: Joystick.X=1; Joystick.Y=-1; break;
    case B::UpLeft: Joystick.X=-1; Joystick.Y=1; break;
    case B::DownLeft: Joystick.X=-1; Joystick.Y=-1; break;
    default: break;
  }
}
void LexusRemote::update() {
  clearEvents();
  if (slot_<0) { syncState(); return; }
  // Bounded work per call. Overflow releases the button instead of leaving it stuck.
  for (uint8_t i=0;i<Capacity;++i) {
    Pulse p;
    lockCapture();
    if (dropped_) {
      reportedDropped_+=dropped_; dropped_=0; tail_=head_;
      unlockCapture(); decoder_.reset(); release(); break;
    }
    if (tail_==head_) { unlockCapture(); break; }
    p.end=ring_[tail_].end; p.widthLevel=ring_[tail_].widthLevel;
    tail_=next(tail_); unlockCapture();
    nec::Frame f{};
    if (decoder_.feed(p.widthLevel&1,p.widthLevel>>1,p.end,f)) accept(f,p.end);
  }
  if (active_!=B::Unknown && uint32_t(micros()-lastEnd_)>=releasedMs_*1000u)
    release();
  syncState();
}
uint32_t LexusRemote::takeDropped() {
  const uint32_t n=reportedDropped_; reportedDropped_=0; return n;
}
