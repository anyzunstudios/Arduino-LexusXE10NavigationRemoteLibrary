#pragma once
#include <stdint.h>

namespace nec {
inline const char* buttonName(uint16_t address, uint8_t command, bool extended, bool valid) {
  if (!valid || !extended || address!=0x4480) return "UNKNOWN";
  switch(command) {
    case 0xCE: return "MENU";
    case 0xCF: return "MAP";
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
    case 0xD0: return "PLUS";
    case 0xD1: return "MINUS";
    case 0xCC: return "BACK";
    case 0x89: return "OFF";
    case 0xD2: return "DISPLAY";
    case 0x94: return "INFO";
    default: return "UNKNOWN";
  }
}
}
