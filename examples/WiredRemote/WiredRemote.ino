#include <LexusXE10NavigationRemote.h>

LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  if (!Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired)) {
    Serial.println(F("Unable to start: check the input pin."));
    return;
  }
}

void loop() {
  Remote.update();
  // Print once per press, not once per repetition.
  if (Remote.AnyJustPressed) Serial.println(Remote.LastButtonName);
}
