#include <LexusXE10NavigationRemote.h>

LexusRemoteLite Remote; // Lite: no button name strings or per-button objects.

void setup() {
  Serial.begin(115200);
  Remote.setTiming(0, 400, 180);
  if (!Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired))
    Serial.println(F("Check remote settings"));
}

void loop() {
  Remote.update();

  switch (Remote.getJustPressed()) {
    case Remote.MENU: Serial.println(F("MENU pressed")); break;
    case Remote.MAP: Serial.println(F("MAP/POS pressed")); break;
    case Remote.ENTER: Serial.println(F("ENTER pressed")); break;
    default: break;
  }

  // getHeld() is a continuous state. Run repeated actions at your own cadence.
  switch (Remote.getHeld()) {
    case Remote.PLUS:
      if (Remote.isJustHeld(Remote.PLUS)) Serial.println(F("PLUS held"));
      break;
    case Remote.MINUS:
      if (Remote.isJustHeld(Remote.MINUS)) Serial.println(F("MINUS held"));
      break;
    default: break;
  }

  if (Remote.isPressed(Remote.UP) && Remote.isJustPressed(Remote.UP))
    Serial.println(F("UP pressed"));

  if (Remote.getReleased()!=Remote.NONE) {
    Serial.print(F("Released ID: "));
    Serial.println(uint8_t(Remote.getReleased()));
  }

  // Retrieve a lightweight snapshot only when needed.
  if (Remote.RawAvailable && Remote.isHeld(Remote.MAP)) {
    Serial.print(F("MAP held for ms: "));
    Serial.println(Remote.Button(Remote.MAP).PressedMs);
  }
}
