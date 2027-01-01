#pragma once
#include <stdint.h>

namespace nec {
// Both remotes share address 0x4480; the hardware profile must be selected explicitly.
enum class RemoteProfile : uint8_t { Wired, IR };
inline const char* buttonName(uint16_t address, uint8_t command, bool extended, bool valid,
                              RemoteProfile profile) {
  if (!valid || !extended || address!=0x4480) return "UNKNOWN";
  switch(command) {
    case 0xCE: return "MENU";
    case 0xCF: return profile==RemoteProfile::IR ? "POS" : "MAP";
    case 0xCB: return "DESTINATION";
    case 0xC0: return "UP";
    case 0xC2: return "RIGHT";
    case 0xC1: return "DOWN";
    case 0xC3: return "LEFT";
    case 0xC4: return "UP_RIGHT";
    case 0xC6: return "UP_LEFT";
    case 0xC5: return "DOWN_RIGHT";
    case 0xC7: return "DOWN_LEFT";
    case 0xC8: return "ENTER";
    case 0xD0: return profile==RemoteProfile::IR ? "MINUS" : "PLUS";
    case 0xD1: return profile==RemoteProfile::IR ? "PLUS" : "MINUS";
    case 0xCC: return "BACK";
    case 0x89: return "OFF";
    case 0xCD: return profile==RemoteProfile::IR ? "DISP" : "UNKNOWN";
    case 0xD2: return profile==RemoteProfile::Wired ? "DISPLAY" : "UNKNOWN";
    case 0x94: return "INFO";
    default: return "UNKNOWN";
  }
}
// Preserve the original wired-default API.
inline const char* buttonName(uint16_t address, uint8_t command, bool extended, bool valid) {
  return buttonName(address,command,extended,valid,RemoteProfile::Wired);
}
}
