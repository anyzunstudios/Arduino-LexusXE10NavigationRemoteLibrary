#include <LexusXE10NavigationRemote.h>
LexusRemoteLite Remote;
volatile uint8_t observed;
void setup() { Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired); }
void loop() {
  Remote.update();
  observed=uint8_t(Remote.getPressed()) ^ uint8_t(Remote.getHeld()) ^
           uint8_t(Remote.getReleased()) ^ uint8_t(Remote.RemoteCommandRaw);
  if (Remote.isJustPressed(RemoteButton::MENU)) observed=1;
}
