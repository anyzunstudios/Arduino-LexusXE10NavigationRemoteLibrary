#include "LexusRemoteCore.h"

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
LexusRemoteCore* LexusRemoteCore::slots_[2]={nullptr,nullptr};

void LEXUS_ISR LexusRemoteCore::edge0() { if (slots_[0]) slots_[0]->captureEdge(); }
void LEXUS_ISR LexusRemoteCore::edge1() { if (slots_[1]) slots_[1]->captureEdge(); }
void LEXUS_ISR LexusRemoteCore::captureEdge() {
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

bool LexusRemoteCore::begin(uint8_t pin,nec::RemoteProfile type,bool activeLow) {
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
void LexusRemoteCore::end() {
  if (slot_>=0) {
    detachInterrupt(irq_);
    lockCapture(); slots_[slot_]=nullptr; unlockCapture();
    slot_=-1;
  }
  head_=tail_=0; dropped_=0; reportedDropped_=0; decoder_.reset();
  resetStates();
}
bool LexusRemoteCore::setTiming(uint32_t pressedMs,uint32_t heldMs,uint32_t releasedMs) {
  if (pressedMs>heldMs || heldMs>60000u || releasedMs==0 || releasedMs>60000u)
    return false;
  pressedMs_=pressedMs; heldMs_=heldMs; releasedMs_=releasedMs;
  return true;
}
nec::ButtonId LexusRemoteCore::resolve(RemoteButton id) const {
  if (id==RemoteButton::DETAIL) return profile_==RemoteTypeIR ? B::Minus : B::Plus;
  if (id==RemoteButton::WIDE) return profile_==RemoteTypeIR ? B::Plus : B::Minus;
  return uint8_t(id)<uint8_t(B::Unknown) ? B(id) : B::Unknown;
}
LexusButton LexusRemoteCore::Button(RemoteButton id) const {
  LexusButton s;
  const B b=resolve(id);
  const uint32_t m=mask(b);
  if (!m) return s;
  s.Pressed=pressed_ && active_==b;
  s.Held=held_ && active_==b;
  s.PressedMs=s.Pressed ? duration_ : 0;
  s.JustPressed=(pressedEvents_ & m)!=0;
  s.JustHeld=(heldEvents_ & m)!=0;
  s.JustReleased=(releasedEvents_ & m)!=0;
  return s;
}
void LexusRemoteCore::resetStates() {
  active_=B::Unknown; pressed_=held_=false; duration_=0;
  RawAvailable=false;
  RemoteRawID=0; RemoteDataRaw=0; RemoteCommandRaw=0;
  LastButton=RemoteButton::NONE;
  clearEvents(); syncState();
}
void LexusRemoteCore::clearEvents() {
  RawAvailable=false;
  AnyJustPressed=AnyJustHeld=AnyJustReleased=false;
  pressedEvents_=heldEvents_=releasedEvents_=0;
  justPressed_=justHeld_=justReleased_=RemoteButton::NONE;
}
void LexusRemoteCore::release() {
  if (active_==B::Unknown) return;
  if (pressed_) {
    releasedEvents_|=mask(active_);
    justReleased_=RemoteButton(active_);
    AnyJustReleased=true;
  }
  pressed_=held_=false; duration_=0; active_=B::Unknown;
}
void LexusRemoteCore::accept(const nec::Frame& f,uint32_t end) {
  if (!f.valid) return;
  RawAvailable=true; RemoteRawID=f.address; RemoteDataRaw=f.raw; RemoteCommandRaw=f.command;
  const B id=nec::buttonId(f.address,f.command,f.extended,f.valid,profile_);
  if (id==B::Unknown) return;
  if (active_!=B::Unknown && (id!=active_ || uint32_t(end-lastEnd_)>=releasedMs_*1000u))
    release();
  if (active_==B::Unknown) { active_=id; firstStart_=f.start_us; }
  lastEnd_=end; LastButton=RemoteButton(id);
  const uint32_t duration=uint32_t(f.start_us-firstStart_)/1000u;
  if (!pressed_ && duration>=pressedMs_) {
    pressed_=true; pressedEvents_|=mask(id); justPressed_=RemoteButton(id); AnyJustPressed=true;
  }
  if (pressed_) {
    duration_=duration;
    if (!held_ && duration>=heldMs_) {
      held_=true; heldEvents_|=mask(id); justHeld_=RemoteButton(id); AnyJustHeld=true;
    }
  }
}
void LexusRemoteCore::syncState() {
  AnyPressed=pressed_;
  AnyHeld=held_;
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
void LexusRemoteCore::update() {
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
uint32_t LexusRemoteCore::takeDropped() {
  const uint32_t n=reportedDropped_; reportedDropped_=0; return n;
}

// Definitions for C++11 code that takes an address/reference to these constants.
constexpr RemoteButton LexusRemoteLite::MENU;
constexpr RemoteButton LexusRemoteLite::MAP;
constexpr RemoteButton LexusRemoteLite::DESTINATION;
constexpr RemoteButton LexusRemoteLite::UP;
constexpr RemoteButton LexusRemoteLite::DOWN;
constexpr RemoteButton LexusRemoteLite::RIGHT;
constexpr RemoteButton LexusRemoteLite::LEFT;
constexpr RemoteButton LexusRemoteLite::UP_RIGHT;
constexpr RemoteButton LexusRemoteLite::DOWN_RIGHT;
constexpr RemoteButton LexusRemoteLite::UP_LEFT;
constexpr RemoteButton LexusRemoteLite::DOWN_LEFT;
constexpr RemoteButton LexusRemoteLite::ENTER;
constexpr RemoteButton LexusRemoteLite::PLUS;
constexpr RemoteButton LexusRemoteLite::MINUS;
constexpr RemoteButton LexusRemoteLite::BACK;
constexpr RemoteButton LexusRemoteLite::OFF;
constexpr RemoteButton LexusRemoteLite::DISP;
constexpr RemoteButton LexusRemoteLite::INFO;
constexpr RemoteButton LexusRemoteLite::NONE;
constexpr RemoteButton LexusRemoteLite::DETAIL;
constexpr RemoteButton LexusRemoteLite::WIDE;
constexpr RemoteButton LexusRemoteLite::POS;
constexpr RemoteButton LexusRemoteLite::DEST;
constexpr RemoteButton LexusRemoteLite::TV;
constexpr RemoteButton LexusRemoteLite::CURRENT_POSITION;
constexpr RemoteButton LexusRemoteLite::CONFIRM;
constexpr RemoteButton LexusRemoteLite::RETURN;
constexpr RemoteButton LexusRemoteLite::INFORMATION;
constexpr RemoteButton LexusRemoteLite::SCREEN;
constexpr RemoteButton LexusRemoteLite::PICTURE_QUALITY_OFF;
constexpr RemoteButton LexusRemoteLite::Display;

static_assert(uint8_t(RemoteButton::MENU)==uint8_t(nec::ButtonId::Menu), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::MAP)==uint8_t(nec::ButtonId::Map), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::DESTINATION)==uint8_t(nec::ButtonId::Destination), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::UP)==uint8_t(nec::ButtonId::Up), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::DOWN)==uint8_t(nec::ButtonId::Down), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::RIGHT)==uint8_t(nec::ButtonId::Right), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::LEFT)==uint8_t(nec::ButtonId::Left), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::UP_RIGHT)==uint8_t(nec::ButtonId::UpRight), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::DOWN_RIGHT)==uint8_t(nec::ButtonId::DownRight), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::UP_LEFT)==uint8_t(nec::ButtonId::UpLeft), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::DOWN_LEFT)==uint8_t(nec::ButtonId::DownLeft), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::ENTER)==uint8_t(nec::ButtonId::Enter), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::PLUS)==uint8_t(nec::ButtonId::Plus), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::MINUS)==uint8_t(nec::ButtonId::Minus), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::BACK)==uint8_t(nec::ButtonId::Back), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::OFF)==uint8_t(nec::ButtonId::Off), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::DISP)==uint8_t(nec::ButtonId::Display), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::INFO)==uint8_t(nec::ButtonId::Info), "Button ID mismatch");
static_assert(uint8_t(RemoteButton::NONE)==uint8_t(nec::ButtonId::Unknown), "Button ID mismatch");
