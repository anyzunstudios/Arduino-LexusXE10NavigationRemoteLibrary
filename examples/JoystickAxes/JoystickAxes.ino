#include <LexusXE10NavigationRemote.h>

LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  if (!Remote.begin(LexusRemoteDefaultPin,RemoteTypeWired))
    Serial.println(F("Check input pin"));
}

void loop() {
  Remote.update();
  static int8_t oldX=0,oldY=0;
  if (Remote.Joystick.X!=oldX || Remote.Joystick.Y!=oldY) {
    oldX=Remote.Joystick.X; oldY=Remote.Joystick.Y;
    Serial.print(F("X=")); Serial.print(int(oldX));
    Serial.print(F(" Y=")); Serial.println(int(oldY));
  }
  if (Remote.ENTER.JustPressed) Serial.println(F("ENTER"));
}
