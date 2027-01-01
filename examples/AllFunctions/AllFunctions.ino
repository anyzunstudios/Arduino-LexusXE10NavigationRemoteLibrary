#include <LexusXE10NavigationRemote.h>

const uint32_t msPressed=0, msHold=400, msReleased=180;
LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  if (!Remote.setTiming(msPressed,msHold,msReleased) ||
      !Remote.begin(LexusRemoteDefaultPin,RemoteTypeIR))
    Serial.println(F("Check remote settings"));
  Serial.println(F("All functions: 's' stops capture, 'r' restarts."));
}

void loop() {
  Remote.update();
  if (Remote.AnyJustPressed) {
    Serial.print(F("Pressed: ")); Serial.println(Remote.LastButtonName);
  }
  if (Remote.AnyJustHeld) {
    Serial.print(F("Held: ")); Serial.println(Remote.LastButtonName);
  }
  if (Remote.AnyJustReleased) Serial.println(F("Released"));
  // Pressed/Held are continuous states; Just... are single-update events.
  if (Remote.AnyPressed && Remote.MAP.Pressed && Remote.MAP.Held &&
      Remote.POS.PressedMs>=msHold && Remote.MAP.JustHeld)
    Serial.println(F("MAP/POS long action"));
  if (Remote.AnyHeld && Remote.Display.JustHeld && Remote.DISP.Held)
    Serial.println(F("DISPLAY/DISP long action"));
  // Japanese regional markings expose the same underlying button states.
  if (Remote.TV.JustPressed) Serial.println(F("TV/OFF"));
  if (Remote.WIDE.JustPressed || Remote.DETAIL.JustPressed)
    Serial.println(Remote.WIDE.JustPressed ? F("WIDE") : F("DETAIL"));
  if (Remote.CURRENT_POSITION.JustPressed) Serial.println(F("CURRENT_POSITION"));
  if (Remote.SCREEN.JustHeld) Serial.println(F("SCREEN held"));
  // DEST and DESTINATION refer to the same wired-only button state.
  if (Remote.DEST.JustPressed) Serial.println(F("DEST pressed"));
  if (Remote.MENU.JustPressed || Remote.BACK.JustReleased)
    Serial.println(F("MENU pressed or BACK released"));
  static int8_t previousX=0,previousY=0;
  if (Remote.Joystick.X!=previousX || Remote.Joystick.Y!=previousY) {
    previousX=Remote.Joystick.X; previousY=Remote.Joystick.Y;
    Serial.print(F("Joystick X=")); Serial.print(int(previousX));
    Serial.print(F(" Y=")); Serial.println(int(previousY));
  }
  if (Remote.RawAvailable) {
    Serial.print(F("ID: ")); Serial.print(Remote.RemoteRawID,HEX);
    Serial.print(F(" Command: ")); Serial.print(Remote.RemoteCommandRaw,HEX);
    Serial.print(F(" RAW: ")); Serial.println(Remote.RemoteDataRaw,HEX);
  }
  const uint32_t lost=Remote.takeDropped();
  if (lost) { Serial.print(F("Dropped edges: ")); Serial.println(lost); }
  if (Serial.available()) {
    const int key=Serial.read();
    if (key=='s') Remote.end();
    if (key=='r' && !Remote.begin(LexusRemoteDefaultPin,RemoteTypeIR))
      Serial.println(F("Unable to restart"));
  }
}
