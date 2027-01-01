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

class LexusRemote {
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
  static LexusRemote* slots_[2];
  static void edge0();
  static void edge1();
  void captureEdge();
  static uint8_t next(uint8_t n) { return ++n==Capacity ? 0 : n; }
  LexusButton& state(nec::ButtonId id);
  void clearEvents();
  void release();
  void accept(const nec::Frame& frame,uint32_t end);
  void syncState();
  void resetStates();

public:
  LexusButton MENU, MAP, DESTINATION, UP, DOWN, RIGHT, LEFT, UP_RIGHT,
      DOWN_RIGHT, UP_LEFT, DOWN_LEFT, ENTER, PLUS, MINUS, BACK, OFF, DISP, INFO;
  LexusButton& POS=MAP;
  LexusButton& DEST=DESTINATION; // Physical label; retain original member for compatibility.
  // Arduino cores reserve DISPLAY as a macro. Use DISP or Display instead.
  LexusButton& Display=DISP;
  // English aliases of the Japanese handset markings. They do not add commands.
  LexusButton& TV=OFF;
  LexusButton& CURRENT_POSITION=MAP;
  LexusButton& CONFIRM=ENTER;
  LexusButton& RETURN=BACK;
  LexusButton& INFORMATION=INFO;
  LexusButton& SCREEN=DISP;
  LexusButton& PICTURE_QUALITY_OFF=DISP;
  // Zoom labels swap their physical PLUS/MINUS correspondence on IR vs wired.
  // These read-only state snapshots are refreshed on every update().
  LexusButton DETAIL, WIDE;
  LexusJoystick Joystick;
  bool AnyPressed=false, AnyHeld=false;
  bool AnyJustPressed=false, AnyJustHeld=false, AnyJustReleased=false;
  const char* LastButtonName="UNKNOWN";
  // Snapshot of the last valid NEC frame (including unknown/foreign commands).
  // RawAvailable is true only on an update that received valid raw data.
  bool RawAvailable=false;
  uint16_t RemoteRawID=0;
  uint32_t RemoteDataRaw=0;
  uint8_t RemoteCommandRaw=0;

  LexusRemote()=default;
  ~LexusRemote() { end(); }
  LexusRemote(const LexusRemote&)=delete;
  LexusRemote& operator=(const LexusRemote&)=delete;
  bool begin(uint8_t pin=LexusRemoteDefaultPin,nec::RemoteProfile type=RemoteTypeWired,
             bool activeLow=true);
  void end();
  // Call frequently, without long blocking delays. Events are reset on each call.
  void update();
  // Thresholds measured in milliseconds. Returns false for invalid configuration.
  bool setTiming(uint32_t pressedMs,uint32_t heldMs,uint32_t releasedMs);
  uint32_t takeDropped();
};
