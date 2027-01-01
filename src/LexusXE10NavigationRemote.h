#pragma once
// Arduino Lexus XE10 Navigation Remote Library — public API.
#include <Arduino.h>
#include "NecDecoder.h"
#include "RemoteButtons.h"

namespace nec {
#if defined(ARDUINO_ARCH_AVR)
constexpr uint8_t DEFAULT_PIN=2;
#else
constexpr uint8_t DEFAULT_PIN=4;
#endif

// One interrupt-driven input per sketch. Call begin once, from setup().
bool begin(uint8_t pin=DEFAULT_PIN,bool activeLow=true);
void end();

// Nonblocking; call frequently from loop(). Returns full and short repeat frames,
// including bad command complement/orphan diagnostics.
bool read(Frame& frame);

// Same queue as read(): select one reader, do not mix the two.
// Accepts only validated, mapped buttons for the selected remote.
// The original overload selects the wired controller.
bool readLexus(Frame& frame);
bool readLexus(Frame& frame, RemoteProfile profile);

// Count of dropped pulse edges since the last call; parser resynchronises on overflow.
uint32_t takeDropped();

inline const char* buttonName(const Frame& f) {
  return buttonName(f.address,f.command,f.extended,f.valid);
}
inline const char* buttonName(const Frame& f, RemoteProfile profile) {
  return buttonName(f.address,f.command,f.extended,f.valid,profile);
}
inline bool isRepeat(const Frame& f) {
  return f.kind==Kind::FullRepeat || f.kind==Kind::ShortRepeat;
}
}

// Beginner-friendly, independently timed remote objects (up to two inputs).
#include "LexusRemote.h"
