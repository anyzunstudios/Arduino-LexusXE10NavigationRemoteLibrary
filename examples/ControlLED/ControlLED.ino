#include <LexusXE10NavigationRemote.h>

LexusRemote Remote;
// If your board has no built-in simple LED, use an external LED + resistor on this pin.
#ifdef LED_BUILTIN
const uint8_t ledPin=LED_BUILTIN;
#else
const uint8_t ledPin=LexusRemoteSecondPin;
#endif

void setup() {
  Serial.begin(115200);
  pinMode(ledPin,OUTPUT);
  if (!Remote.begin(LexusRemoteDefaultPin,RemoteTypeWired))
    Serial.println(F("Check input pin"));
}

void loop() {
  Remote.update();
  // LED is on while PLUS is pressed; turns off on release.
  digitalWrite(ledPin,Remote.PLUS.Pressed ? HIGH : LOW);
}
