#include "LexusRemote.h"
#include <string.h>
#if defined(__AVR__)
#include <avr/pgmspace.h>
#define MATCH(label) (strcmp_P(name,PSTR(label))==0)
#else
#define MATCH(label) (strcmp(name,label)==0)
#endif

RemoteButton LexusRemote::nameId(const char* name) {
  if (!name) return RemoteButton::NONE;
  if (MATCH("MENU")) return RemoteButton::MENU;
  if (MATCH("MAP")) return RemoteButton::MAP;
  if (MATCH("DESTINATION")) return RemoteButton::DESTINATION;
  if (MATCH("UP")) return RemoteButton::UP;
  if (MATCH("DOWN")) return RemoteButton::DOWN;
  if (MATCH("RIGHT")) return RemoteButton::RIGHT;
  if (MATCH("LEFT")) return RemoteButton::LEFT;
  if (MATCH("UP_RIGHT")) return RemoteButton::UP_RIGHT;
  if (MATCH("DOWN_RIGHT")) return RemoteButton::DOWN_RIGHT;
  if (MATCH("UP_LEFT")) return RemoteButton::UP_LEFT;
  if (MATCH("DOWN_LEFT")) return RemoteButton::DOWN_LEFT;
  if (MATCH("ENTER")) return RemoteButton::ENTER;
  if (MATCH("PLUS")) return RemoteButton::PLUS;
  if (MATCH("MINUS")) return RemoteButton::MINUS;
  if (MATCH("BACK")) return RemoteButton::BACK;
  if (MATCH("OFF")) return RemoteButton::OFF;
  if (MATCH("DISP")) return RemoteButton::DISP;
  if (MATCH("INFO")) return RemoteButton::INFO;
  if (MATCH("DETAIL")) return RemoteButton::DETAIL;
  if (MATCH("WIDE")) return RemoteButton::WIDE;
  if (MATCH("POS")) return RemoteButton::POS;
  if (MATCH("DEST")) return RemoteButton::DEST;
  if (MATCH("TV")) return RemoteButton::TV;
  if (MATCH("CURRENT_POSITION")) return RemoteButton::CURRENT_POSITION;
  if (MATCH("CONFIRM")) return RemoteButton::CONFIRM;
  if (MATCH("RETURN")) return RemoteButton::RETURN;
  if (MATCH("INFORMATION")) return RemoteButton::INFORMATION;
  if (MATCH("SCREEN")) return RemoteButton::SCREEN;
  if (MATCH("PICTURE_QUALITY_OFF")) return RemoteButton::PICTURE_QUALITY_OFF;
  if (MATCH("Display")) return RemoteButton::DISP;
  if (MATCH("DISPLAY")) return RemoteButton::DISP;
  if (MATCH("NONE")) return RemoteButton::NONE;
  if (MATCH("UNKNOWN")) return RemoteButton::NONE;
  return RemoteButton::NONE;
}
#undef MATCH

void LexusRemote::syncComplete() {
  MENU=Button(RemoteButton::MENU);
  MAP=Button(RemoteButton::MAP);
  DESTINATION=Button(RemoteButton::DESTINATION);
  UP=Button(RemoteButton::UP);
  DOWN=Button(RemoteButton::DOWN);
  RIGHT=Button(RemoteButton::RIGHT);
  LEFT=Button(RemoteButton::LEFT);
  UP_RIGHT=Button(RemoteButton::UP_RIGHT);
  DOWN_RIGHT=Button(RemoteButton::DOWN_RIGHT);
  UP_LEFT=Button(RemoteButton::UP_LEFT);
  DOWN_LEFT=Button(RemoteButton::DOWN_LEFT);
  ENTER=Button(RemoteButton::ENTER);
  PLUS=Button(RemoteButton::PLUS);
  MINUS=Button(RemoteButton::MINUS);
  BACK=Button(RemoteButton::BACK);
  OFF=Button(RemoteButton::OFF);
  DISP=Button(RemoteButton::DISP);
  INFO=Button(RemoteButton::INFO);
  DETAIL=Button(RemoteButton::DETAIL);
  WIDE=Button(RemoteButton::WIDE);
  LastButtonName=nec::buttonName(nec::ButtonId(LastButton),profile());
}
