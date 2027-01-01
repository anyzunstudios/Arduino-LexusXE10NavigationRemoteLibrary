#pragma once
#include <Arduino.h>
#include <LexusXE10NavigationRemote.h>

#ifndef NEC_INPUT_PIN
#define NEC_INPUT_PIN nec::DEFAULT_PIN
#endif
#ifndef NEC_ACTIVE_LOW
#define NEC_ACTIVE_LOW 1
#endif
#if LEXUS_REMOTE_MODE
#ifndef NEC_REMOTE_PROFILE
#define NEC_REMOTE_PROFILE nec::RemoteProfile::Wired
#endif
static nec::RemoteProfile remoteProfile=NEC_REMOTE_PROFILE;
#endif
static uint32_t frameCount=0;
static bool inputReady=false;
static void hexFixed(uint32_t value,uint8_t digits) {
  for (int8_t i=digits-1;i>=0;--i) {
    uint8_t n=(value>>(4*i))&15;
    Serial.write(char(n<10 ? '0'+n : 'A'+n-10));
  }
}
static void report(const nec::Frame& f) {
  ++frameCount;
  if (!Serial) return;
  Serial.print('#'); Serial.print(frameCount);
  Serial.print(F(" t=")); Serial.print(f.start_us);
  Serial.print(F(" delta=")); Serial.print(f.delta_us);
  Serial.print(' ');
  switch (f.kind) {
    case nec::Kind::Full: Serial.print(F("NEC_FULL")); break;
    case nec::Kind::FullRepeat: Serial.print(F("NEC2_FULL_REPEAT")); break;
    case nec::Kind::ShortRepeat: Serial.print(F("NEC_SHORT_REPEAT")); break;
    case nec::Kind::OrphanRepeat: Serial.println(F("NEC_ORPHAN_REPEAT")); return;
  }
  Serial.print(F(" addr=0x")); hexFixed(f.address,4);
  Serial.print(F(" cmd=0x")); hexFixed(f.command,2);
  Serial.print(F(" inv=0x")); hexFixed(f.inverse,2);
  Serial.print(F(" raw=0x")); hexFixed(f.raw,8);
  Serial.print(f.valid ? F(" check=OK") : F(" check=BAD"));
  Serial.print(f.extended ? F(" EXTENDED") : F(" CLASSIC"));
#if LEXUS_REMOTE_MODE
  Serial.print(F(" button="));
  Serial.print(nec::buttonName(f,remoteProfile));
#endif
  Serial.println();
}
static void printHelp() {
#if LEXUS_REMOTE_MODE
  Serial.print(F("# Arduino Lexus XE10 Navigation Remote Library | Lexus buttons"));
  Serial.print(remoteProfile==nec::RemoteProfile::IR ? F(" | IR (i)") : F(" | WIRED (w)"));
#else
  Serial.print(F("# Arduino Lexus XE10 Navigation Remote Library | Generic NEC/NEC2"));
#endif
  Serial.print(F(" v0.3.1-alpha | GPIO/D"));
  Serial.print(NEC_INPUT_PIN);
  Serial.println(F(" | live | 115200 baud | ?=help"));
#if LEXUS_REMOTE_MODE
  Serial.println(F("# i=IR remote, w=wired remote (profile selection is not automatic)"));
#endif
  if (!inputReady) Serial.println(F("# ERROR: selected pin does not support external interrupts"));
}
void setup() {
  Serial.begin(115200);
  inputReady=nec::begin(NEC_INPUT_PIN,NEC_ACTIVE_LOW);
}
void loop() {
  static bool connected=false;
  if (Serial && !connected) { connected=true; printHelp(); }
  if (!Serial) connected=false;
  if (Serial.available()) {
    const int c=Serial.read();
    if (c=='?') printHelp();
#if LEXUS_REMOTE_MODE
    else if (c=='i' || c=='I') { remoteProfile=nec::RemoteProfile::IR; printHelp(); }
    else if (c=='w' || c=='W') { remoteProfile=nec::RemoteProfile::Wired; printHelp(); }
#endif
  }
  if (!inputReady) { delay(10); return; }
  nec::Frame f{};
  while (nec::read(f)) report(f);
  uint32_t lost=nec::takeDropped();
  if (lost && Serial) { Serial.print(F("# ERROR capture overflow, dropped=")); Serial.println(lost); }
  delay(1);
}
