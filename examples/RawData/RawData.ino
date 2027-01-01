#include <LexusXE10NavigationRemote.h>

LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  if (!Remote.begin(LexusRemoteDefaultPin,RemoteTypeIR))
    Serial.println(F("Check input pin"));
}

void loop() {
  Remote.update();
  if (Remote.RawAvailable) {
    Serial.print(F("ID=0x")); Serial.print(Remote.RemoteRawID,HEX);
    Serial.print(F(" CMD=0x")); Serial.print(Remote.RemoteCommandRaw,HEX);
    Serial.print(F(" RAW=0x")); Serial.println(Remote.RemoteDataRaw,HEX);
  }
  const uint32_t dropped=Remote.takeDropped();
  if (dropped) { Serial.print(F("Dropped edges: ")); Serial.println(dropped); }
}
