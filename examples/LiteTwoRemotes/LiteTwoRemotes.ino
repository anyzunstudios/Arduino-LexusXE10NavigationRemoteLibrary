#include <LexusXE10NavigationRemote.h>

LexusRemoteLite Remote[2];

void setup() {
  Serial.begin(115200);
  const bool wiredOK=Remote[0].begin(LexusRemoteDefaultPin, RemoteTypeWired);
  const bool irOK=Remote[1].begin(LexusRemoteSecondPin, RemoteTypeIR);
  if (!wiredOK || !irOK) Serial.println(F("Check both remote inputs"));
}

void loop() {
  for (uint8_t i=0; i<2; ++i) {
    Remote[i].update();
    if (Remote[i].AnyJustPressed) {
      Serial.print(F("Remote ")); Serial.print(i); Serial.print(F(": "));
      switch (Remote[i].getJustPressed()) {
        case LexusRemoteLite::MENU: Serial.println(F("MENU")); break;
        case LexusRemoteLite::PLUS: Serial.println(F("PLUS")); break;
        case LexusRemoteLite::MINUS: Serial.println(F("MINUS")); break;
        case LexusRemoteLite::MAP: Serial.println(F("MAP/POS")); break;
        default: Serial.println(uint8_t(Remote[i].getPressed())); break;
      }
    }
    if (Remote[i].isJustHeld(Remote[i].DETAIL)) Serial.println(F("DETAIL held"));
    if (Remote[i].isReleased(Remote[i].DETAIL)) Serial.println(F("DETAIL released"));
  }
}
