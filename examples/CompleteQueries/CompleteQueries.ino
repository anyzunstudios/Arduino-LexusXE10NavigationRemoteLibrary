#include <LexusXE10NavigationRemote.h>

LexusRemote Remote; // Complete: named buttons, text and typed queries.

void setup() {
  Serial.begin(115200);
  if (!Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired))
    Serial.println(F("Check remote settings"));
}

void loop() {
  Remote.update();

  if (Remote.isJustPressed(Remote.MENU))
    Serial.println(F("MENU pressed"));

  // Every syntax below reads the same state.
  if (Remote.isHeld("MINUS") && Remote.isHeld(Remote.MINUS) &&
      Remote.isHeld(RemoteButton::MINUS) &&
      Remote.Button("MINUS").Held && Remote.Button(Remote.MINUS).Held &&
      Remote.Button(RemoteButton::MINUS).Held)
    if (Remote.MINUS.JustHeld) Serial.println(F("MINUS held"));

  if (Remote.isReleased("MINUS"))
    Serial.println(F("MINUS released"));

  // getPressed()/getHeld() are continuous; getJustPressed()/getReleased()
  // are events valid until the next update.
  switch (Remote.getJustPressed()) {
    case RemoteButton::MAP: Serial.println(F("MAP/POS pressed")); break;
    case RemoteButton::ENTER: Serial.println(F("ENTER pressed")); break;
    default: break;
  }
  if (Remote.AnyJustHeld && Remote.getHeld()!=RemoteButton::NONE)
    Serial.println(Remote.LastButtonName);
}
