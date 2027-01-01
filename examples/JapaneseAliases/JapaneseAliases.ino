#include <LexusXE10NavigationRemote.h>

LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  // Select the physical controller, not its market or label language.
  if (!Remote.begin(LexusRemoteDefaultPin,RemoteTypeWired))
    Serial.println(F("Check the input pin"));
  // For a Japanese IR handset, use RemoteTypeIR instead.
}

void loop() {
  Remote.update();
  if (Remote.TV.JustPressed) Serial.println(F("TV (OFF on EU/US wired)"));
  if (Remote.CURRENT_POSITION.JustPressed) Serial.println(F("Current position (MAP/POS)"));
  if (Remote.DETAIL.JustPressed) Serial.println(F("Detail / zoom in"));
  if (Remote.WIDE.JustPressed) Serial.println(F("Wide area / zoom out"));
  if (Remote.SCREEN.JustPressed) Serial.println(F("Screen (DISP)"));
  if (Remote.CONFIRM.JustPressed) Serial.println(F("Confirm (ENTER)"));
  if (Remote.RETURN.JustPressed) Serial.println(F("Return (BACK)"));
  if (Remote.INFORMATION.JustPressed) Serial.println(F("Information (INFO)"));
  if (Remote.DEST.JustPressed) Serial.println(F("Set destination (DEST)"));
  // TV, RETURN, INFORMATION and DEST remain inactive on the IR profile.
  // PICTURE_QUALITY_OFF and SCREEN both access the DISP state.
}
