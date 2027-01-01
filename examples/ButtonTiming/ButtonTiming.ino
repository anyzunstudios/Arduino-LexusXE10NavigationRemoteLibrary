#include <LexusXE10NavigationRemote.h>

const uint32_t msPressed=0;     // Minimum confirmed press duration.
const uint32_t msHold=400;      // Minimum confirmed held duration.
const uint32_t msReleased=180; // Silence after last valid frame.

LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  if (!Remote.setTiming(msPressed,msHold,msReleased) ||
      !Remote.begin(LexusRemoteDefaultPin,RemoteTypeWired))
    Serial.println(F("Check remote settings"));
}

void loop() {
  Remote.update();
  if (Remote.MAP.JustPressed) Serial.println(F("MAP pressed"));
  if (Remote.MAP.JustHeld) Serial.println(F("MAP held"));
  if (Remote.MAP.JustReleased) Serial.println(F("MAP released"));
  if (Remote.PLUS.JustHeld && Remote.PLUS.PressedMs>=msHold)
    Serial.println(F("PLUS long press"));
}
