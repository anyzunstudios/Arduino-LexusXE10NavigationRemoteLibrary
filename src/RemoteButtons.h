#pragma once
#include <stdint.h>

namespace nec {
// The physical remote must be selected: both use address 0x4480.
enum class RemoteProfile : uint8_t { Wired, IR };
enum class ButtonId : uint8_t {
  Menu, Map, Destination, Up, Down, Right, Left, UpRight, DownRight,
  UpLeft, DownLeft, Enter, Plus, Minus, Back, Off, Display, Info, Unknown
};
inline ButtonId buttonId(uint16_t address, uint8_t command, bool extended, bool valid,
                         RemoteProfile profile) {
  using B=ButtonId;
  if (!valid || !extended || address!=0x4480) return B::Unknown;
  switch(command) {
    case 0xCE: return B::Menu;
    case 0xCF: return B::Map;
    case 0xCB: return profile==RemoteProfile::Wired ? B::Destination : B::Unknown;
    case 0xC0: return B::Up;
    case 0xC1: return B::Down;
    case 0xC2: return B::Right;
    case 0xC3: return B::Left;
    case 0xC4: return B::UpRight;
    case 0xC5: return B::DownRight;
    case 0xC6: return B::UpLeft;
    case 0xC7: return B::DownLeft;
    case 0xC8: return B::Enter;
    case 0xD0: return profile==RemoteProfile::IR ? B::Minus : B::Plus;
    case 0xD1: return profile==RemoteProfile::IR ? B::Plus : B::Minus;
    case 0xCC: return profile==RemoteProfile::Wired ? B::Back : B::Unknown;
    case 0x89: return profile==RemoteProfile::Wired ? B::Off : B::Unknown;
    case 0xCD: return profile==RemoteProfile::IR ? B::Display : B::Unknown;
    case 0xD2: return profile==RemoteProfile::Wired ? B::Display : B::Unknown;
    case 0x94: return profile==RemoteProfile::Wired ? B::Info : B::Unknown;
    default: return B::Unknown;
  }
}
inline const char* buttonName(ButtonId id, RemoteProfile profile) {
  using B=ButtonId;
  switch(id) {
    case B::Menu: return "MENU";
    case B::Map: return profile==RemoteProfile::IR ? "POS" : "MAP";
    case B::Destination: return "DEST";
    case B::Up: return "UP";
    case B::Down: return "DOWN";
    case B::Right: return "RIGHT";
    case B::Left: return "LEFT";
    case B::UpRight: return "UP_RIGHT";
    case B::DownRight: return "DOWN_RIGHT";
    case B::UpLeft: return "UP_LEFT";
    case B::DownLeft: return "DOWN_LEFT";
    case B::Enter: return "ENTER";
    case B::Plus: return "PLUS";
    case B::Minus: return "MINUS";
    case B::Back: return "BACK";
    case B::Off: return "OFF";
    case B::Display: return "DISP";
    case B::Info: return "INFO";
    default: return "UNKNOWN";
  }
}
inline const char* buttonName(uint16_t address,uint8_t command,bool extended,bool valid,
                              RemoteProfile profile) {
  return buttonName(buttonId(address,command,extended,valid,profile),profile);
}
inline const char* buttonName(uint16_t address,uint8_t command,bool extended,bool valid) {
  return buttonName(address,command,extended,valid,RemoteProfile::Wired);
}
}
