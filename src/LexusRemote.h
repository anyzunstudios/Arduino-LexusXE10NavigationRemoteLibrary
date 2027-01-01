#pragma once
#include "LexusRemoteCore.h"

// Complete profile: existing named button snapshots and text conveniences.
class LexusRemote : public LexusRemoteCore {
  void syncComplete();
  static RemoteButton nameId(const char* name);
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
  const char* LastButtonName="UNKNOWN";

  using LexusRemoteCore::Button;
  using LexusRemoteCore::isPressed;
  using LexusRemoteCore::isHeld;
  using LexusRemoteCore::isReleased;
  using LexusRemoteCore::isJustPressed;
  using LexusRemoteCore::isJustHeld;
  bool begin(uint8_t pin=LexusRemoteDefaultPin,nec::RemoteProfile type=RemoteTypeWired,
             bool activeLow=true) {
    const bool ok=LexusRemoteCore::begin(pin,type,activeLow);
    syncComplete(); return ok;
  }
  void end() { LexusRemoteCore::end(); syncComplete(); }
  void update() { LexusRemoteCore::update(); syncComplete(); }

  LexusButton Button(const char* name) const { return Button(nameId(name)); }
  LexusButton Button(const LexusButton& button) const { return button; }
  bool isPressed(const char* name) const { return isPressed(nameId(name)); }
  bool isHeld(const char* name) const { return isHeld(nameId(name)); }
  bool isReleased(const char* name) const { return isReleased(nameId(name)); }
  bool isJustPressed(const char* name) const { return isJustPressed(nameId(name)); }
  bool isJustHeld(const char* name) const { return isJustHeld(nameId(name)); }
  bool isPressed(const LexusButton& button) const { return button.Pressed; }
  bool isHeld(const LexusButton& button) const { return button.Held; }
  bool isReleased(const LexusButton& button) const { return button.JustReleased; }
  bool isJustPressed(const LexusButton& button) const { return button.JustPressed; }
  bool isJustHeld(const LexusButton& button) const { return button.JustHeld; }
};
