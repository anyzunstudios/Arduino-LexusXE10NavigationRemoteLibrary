#pragma once
#include <Arduino.h>
#include "NecDecoder.h"
#include "RemoteButtons.h"

// Simple, typed names for sketches. No macros and no automatic profile guessing.
constexpr nec::RemoteProfile RemoteTypeWired=nec::RemoteProfile::Wired;
constexpr nec::RemoteProfile RemoteTypeIR=nec::RemoteProfile::IR;
#if defined(ARDUINO_ARCH_AVR)
constexpr uint8_t LexusRemoteDefaultPin=2, LexusRemoteSecondPin=3;
#else
constexpr uint8_t LexusRemoteDefaultPin=4, LexusRemoteSecondPin=5;
#endif

struct LexusButton {
  bool Pressed=false, Held=false;
  bool JustPressed=false, JustHeld=false, JustReleased=false;
  uint32_t PressedMs=0; // Confirmed duration; zero when inactive.
};

struct LexusJoystick {
  int8_t X=0, Y=0; // Right/Up = +1; Left/Down = -1.
};

// Compact, stable public button IDs; aliases do not change the decoded wire code.
enum class RemoteButton : uint8_t {
  MENU=0, MAP, DESTINATION, UP, DOWN, RIGHT, LEFT, UP_RIGHT,
  DOWN_RIGHT, UP_LEFT, DOWN_LEFT, ENTER, PLUS, MINUS, BACK, OFF, DISP, INFO,
  NONE, DETAIL, WIDE,
  POS=MAP, DEST=DESTINATION, TV=OFF, CURRENT_POSITION=MAP, CONFIRM=ENTER,
  RETURN=BACK, INFORMATION=INFO, SCREEN=DISP, PICTURE_QUALITY_OFF=DISP
};

class LexusRemoteCore {
private:
  // Store full timestamps but pack pulse width and level into 16 bits.
  // 48 entries per input on AVR: less RAM than two legacy pulse queues.
#if defined(ARDUINO_ARCH_AVR)
  static constexpr uint8_t Capacity=48;
#else
  static constexpr uint8_t Capacity=64;
#endif
  struct Pulse { uint32_t end; uint16_t widthLevel; };
  volatile Pulse ring_[Capacity];
  volatile uint8_t head_=0, tail_=0, lastLevel_=1;
  volatile uint32_t lastEdge_=0, dropped_=0;
  uint32_t reportedDropped_=0;
  uint8_t pin_=LexusRemoteDefaultPin;
  int irq_=-1;
  int8_t slot_=-1;
  bool inverted_=false;
  nec::Decoder decoder_;
  nec::RemoteProfile profile_=RemoteTypeWired;
  nec::ButtonId active_=nec::ButtonId::Unknown;
  uint32_t firstStart_=0,lastEnd_=0;
  uint32_t pressedMs_=0,heldMs_=400,releasedMs_=180;
  static LexusRemoteCore* slots_[2];
  static void edge0();
  static void edge1();
  void captureEdge();
  static uint8_t next(uint8_t n) { return ++n==Capacity ? 0 : n; }
  void clearEvents();
  void release();
  void accept(const nec::Frame& frame,uint32_t end);
  void syncState();
  bool pressed_=false, held_=false;
  uint32_t duration_=0, pressedEvents_=0, heldEvents_=0, releasedEvents_=0;
  RemoteButton justPressed_=RemoteButton::NONE, justHeld_=RemoteButton::NONE, justReleased_=RemoteButton::NONE;
  static uint32_t mask(nec::ButtonId id) { return id==nec::ButtonId::Unknown ? 0u : (uint32_t(1)<<uint8_t(id)); }
  nec::ButtonId resolve(RemoteButton id) const;
  void resetStates();


protected:
  nec::RemoteProfile profile() const { return profile_; }
public:
  LexusJoystick Joystick;
  bool AnyPressed=false, AnyHeld=false;
  bool AnyJustPressed=false, AnyJustHeld=false, AnyJustReleased=false;
  RemoteButton LastButton=RemoteButton::NONE;
  bool RawAvailable=false;
  uint16_t RemoteRawID=0;
  uint32_t RemoteDataRaw=0;
  uint8_t RemoteCommandRaw=0;

  LexusRemoteCore()=default;
  ~LexusRemoteCore() { end(); }
  LexusRemoteCore(const LexusRemoteCore&)=delete;
  LexusRemoteCore& operator=(const LexusRemoteCore&)=delete;
  bool begin(uint8_t pin=LexusRemoteDefaultPin,nec::RemoteProfile type=RemoteTypeWired,
             bool activeLow=true);
  void end();
  void update();
  bool setTiming(uint32_t pressedMs,uint32_t heldMs,uint32_t releasedMs);
  uint32_t takeDropped();

  RemoteButton getPressed() const { return pressed_ ? RemoteButton(active_) : RemoteButton::NONE; }
  RemoteButton getHeld() const { return held_ ? RemoteButton(active_) : RemoteButton::NONE; }
  RemoteButton getReleased() const { return justReleased_; }
  RemoteButton getJustPressed() const { return justPressed_; }
  RemoteButton getJustHeld() const { return justHeld_; }
  bool isPressed(RemoteButton id) const { return pressed_ && resolve(id)==active_; }
  bool isHeld(RemoteButton id) const { return held_ && resolve(id)==active_; }
  bool isReleased(RemoteButton id) const { return (releasedEvents_ & mask(resolve(id)))!=0; }
  bool isJustPressed(RemoteButton id) const { return (pressedEvents_ & mask(resolve(id)))!=0; }
  bool isJustHeld(RemoteButton id) const { return (heldEvents_ & mask(resolve(id)))!=0; }
  // Returns an independent, read-only snapshot; NONE/unknown is always inactive.
  LexusButton Button(RemoteButton id) const;
};

// Compact profile: constant identifiers can be used directly in switch cases.
class LexusRemoteLite final : public LexusRemoteCore {
public:
  static constexpr RemoteButton MENU=RemoteButton::MENU;
  static constexpr RemoteButton MAP=RemoteButton::MAP;
  static constexpr RemoteButton DESTINATION=RemoteButton::DESTINATION;
  static constexpr RemoteButton UP=RemoteButton::UP;
  static constexpr RemoteButton DOWN=RemoteButton::DOWN;
  static constexpr RemoteButton RIGHT=RemoteButton::RIGHT;
  static constexpr RemoteButton LEFT=RemoteButton::LEFT;
  static constexpr RemoteButton UP_RIGHT=RemoteButton::UP_RIGHT;
  static constexpr RemoteButton DOWN_RIGHT=RemoteButton::DOWN_RIGHT;
  static constexpr RemoteButton UP_LEFT=RemoteButton::UP_LEFT;
  static constexpr RemoteButton DOWN_LEFT=RemoteButton::DOWN_LEFT;
  static constexpr RemoteButton ENTER=RemoteButton::ENTER;
  static constexpr RemoteButton PLUS=RemoteButton::PLUS;
  static constexpr RemoteButton MINUS=RemoteButton::MINUS;
  static constexpr RemoteButton BACK=RemoteButton::BACK;
  static constexpr RemoteButton OFF=RemoteButton::OFF;
  static constexpr RemoteButton DISP=RemoteButton::DISP;
  static constexpr RemoteButton INFO=RemoteButton::INFO;
  static constexpr RemoteButton NONE=RemoteButton::NONE;
  static constexpr RemoteButton DETAIL=RemoteButton::DETAIL;
  static constexpr RemoteButton WIDE=RemoteButton::WIDE;
  static constexpr RemoteButton POS=RemoteButton::POS;
  static constexpr RemoteButton DEST=RemoteButton::DEST;
  static constexpr RemoteButton TV=RemoteButton::TV;
  static constexpr RemoteButton CURRENT_POSITION=RemoteButton::CURRENT_POSITION;
  static constexpr RemoteButton CONFIRM=RemoteButton::CONFIRM;
  static constexpr RemoteButton RETURN=RemoteButton::RETURN;
  static constexpr RemoteButton INFORMATION=RemoteButton::INFORMATION;
  static constexpr RemoteButton SCREEN=RemoteButton::SCREEN;
  static constexpr RemoteButton PICTURE_QUALITY_OFF=RemoteButton::PICTURE_QUALITY_OFF;
  static constexpr RemoteButton Display=RemoteButton::DISP;
};
