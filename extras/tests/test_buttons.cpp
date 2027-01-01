#include "../../src/RemoteButtons.h"
#include "../../src/NecDecoder.h"
#include <cassert>
#include <cstring>
#include <cstdio>
int main(){
  assert(!std::strcmp(nec::buttonName(0x4480,0xCE,true,true),"MENU"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCF,true,true),"MAP"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCB,true,true),"DEST"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC0,true,true),"UP"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC2,true,true),"RIGHT"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC1,true,true),"DOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC3,true,true),"LEFT"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC4,true,true),"UP_RIGHT"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC6,true,true),"UP_LEFT"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC5,true,true),"DOWN_RIGHT"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC7,true,true),"DOWN_LEFT"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xC8,true,true),"ENTER"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xD0,true,true),"PLUS"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xD1,true,true),"MINUS"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCC,true,true),"BACK"));
  assert(!std::strcmp(nec::buttonName(0x4480,0x89,true,true),"OFF"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xD2,true,true),"DISP"));
  assert(!std::strcmp(nec::buttonName(0x4480,0x94,true,true),"INFO"));
  assert(!std::strcmp(nec::buttonName(0x0480,0xCE,true,true),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCE,true,false),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCE,false,true),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xFF,true,true),"UNKNOWN"));
  using nec::RemoteProfile;
  const auto ir=RemoteProfile::IR;
  const auto wired=RemoteProfile::Wired;
  struct Mapping { uint8_t cmd; const char* fixed; const char* infrared; };
  const Mapping mappings[]={
    {0xC0,"UP","UP"},{0xC1,"DOWN","DOWN"},{0xC2,"RIGHT","RIGHT"},{0xC3,"LEFT","LEFT"},
    {0xC4,"UP_RIGHT","UP_RIGHT"},{0xC5,"DOWN_RIGHT","DOWN_RIGHT"},{0xC6,"UP_LEFT","UP_LEFT"},{0xC7,"DOWN_LEFT","DOWN_LEFT"},
    {0xC8,"ENTER","ENTER"},{0xCB,"DEST","UNKNOWN"},{0xCC,"BACK","UNKNOWN"},
    {0xCD,"UNKNOWN","DISP"},{0xCE,"MENU","MENU"},{0xCF,"MAP","POS"},
    {0xD0,"PLUS","MINUS"},{0xD1,"MINUS","PLUS"},{0xD2,"DISP","UNKNOWN"},
    {0x89,"OFF","UNKNOWN"},{0x94,"INFO","UNKNOWN"}
  };
  unsigned wiredCount=0, irCount=0;
  for (const auto& m:mappings) {
    assert(!std::strcmp(nec::buttonName(0x4480,m.cmd,true,true,wired),m.fixed));
    assert(!std::strcmp(nec::buttonName(0x4480,m.cmd,true,true,ir),m.infrared));
    assert(!std::strcmp(nec::buttonName(0x4480,m.cmd,true,true),m.fixed));
    wiredCount+=std::strcmp(m.fixed,"UNKNOWN")!=0;
    irCount+=std::strcmp(m.infrared,"UNKNOWN")!=0;
  }
  assert(wiredCount==18 && irCount==14);
  assert(!std::strcmp(nec::buttonName(0x0480,0xCD,true,true,ir),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCD,true,false,ir),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCD,false,true,ir),"UNKNOWN"));
  std::puts("PASS: 18 wired / 14 IR profiles, legacy wired defaults, unknown/invalid cases");
}
