#include "../../src/RemoteButtons.h"
#include "../../src/NecDecoder.h"
#include <cassert>
#include <cstring>
#include <cstdio>
int main(){
  assert(!std::strcmp(nec::buttonName(0x4480,0xCE,true,true),"MENU"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCF,true,true),"MAP"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCB,true,true),"DESTINATION"));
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
  assert(!std::strcmp(nec::buttonName(0x4480,0xD2,true,true),"DISPLAY"));
  assert(!std::strcmp(nec::buttonName(0x4480,0x94,true,true),"INFO"));
  assert(!std::strcmp(nec::buttonName(0x0480,0xCE,true,true),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCE,true,false),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xCE,false,true),"UNKNOWN"));
  assert(!std::strcmp(nec::buttonName(0x4480,0xFF,true,true),"UNKNOWN"));
  std::puts("PASS: all 18 mapped buttons and 4 unknown/invalid cases");
}
