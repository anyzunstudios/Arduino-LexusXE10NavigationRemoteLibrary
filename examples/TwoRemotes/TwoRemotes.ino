#include <LexusXE10NavigationRemote.h>

LexusRemote Remote[2];

void setup() {
  Serial.begin(115200);
  // D2 and D3 on classic AVR; GP4/GP5 on Pico; GPIO4/5 where available on ESP32.
  if (!Remote[0].begin(LexusRemoteDefaultPin, RemoteTypeWired))
    Serial.println(F("Wired remote input unavailable"));
  if (!Remote[1].begin(LexusRemoteSecondPin, RemoteTypeIR))
    Serial.println(F("IR remote input unavailable"));
}

void loop() {
  for (uint8_t i=0;i<2;++i) {
    Remote[i].update();
    if (Remote[i].AnyJustPressed) {
      Serial.print(i==0 ? F("Wired: ") : F("IR: "));
      Serial.println(Remote[i].LastButtonName);
    }
    if (Remote[i].AnyJustHeld) Serial.println(i==0 ? F("Wired held") : F("IR held"));
    if (Remote[i].AnyJustReleased) Serial.println(i==0 ? F("Wired released") : F("IR released"));
  }
}
