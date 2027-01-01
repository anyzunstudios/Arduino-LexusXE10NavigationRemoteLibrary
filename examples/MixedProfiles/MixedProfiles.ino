#include <LexusXE10NavigationRemote.h>

LexusRemote Wired; // Complete
LexusRemoteLite IR; // Lite

void setup() {
  Serial.begin(115200);
  const bool wiredOK=Wired.begin(LexusRemoteDefaultPin, RemoteTypeWired);
  const bool irOK=IR.begin(LexusRemoteSecondPin, RemoteTypeIR);
  if (!wiredOK || !irOK) Serial.println(F("Check both remote inputs"));
}

void loop() {
  Wired.update();
  IR.update();

  if (Wired.isJustPressed("MENU"))
    Serial.println(F("Wired MENU"));

  if (IR.isJustPressed(IR.MENU))
    Serial.println(F("IR MENU"));

  if (Wired.DETAIL.JustHeld || IR.isJustHeld(IR.DETAIL))
    Serial.println(F("Zoom in/detail held"));

  if (Wired.isReleased(Wired.MAP) || IR.isReleased(IR.POS))
    Serial.println(F("Position button released"));
}
