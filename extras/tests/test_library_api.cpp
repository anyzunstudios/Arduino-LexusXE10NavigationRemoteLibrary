#if defined(LEXUS_XE10_TEST_LEGACY_HEADER)
#include "../../src/AEandD_NEC2.h"
#else
#include "../../src/LexusXE10NavigationRemote.h"
#endif
#include <cassert>
#include <cstring>
#include <cstdio>

static uint32_t now=0;
static uint8_t level=1;
static void (*edgeHandler)()=nullptr;
int digitalPinToInterrupt(uint8_t pin) { return pin==2 ? 0 : NOT_AN_INTERRUPT; }
int digitalRead(uint8_t) { return level; }
uint32_t micros() { return now; }
void pinMode(uint8_t,int) {}
void attachInterrupt(int,void (*f)(),int) { edgeHandler=f; }
void detachInterrupt(int) { edgeHandler=nullptr; }
void noInterrupts() {}
void interrupts() {}

int main() {
  using namespace nec;
  Frame frame{};
  assert(!begin(99));
  assert(begin(2));
  unsigned count=0;
  auto edge=[&](uint8_t l,uint32_t duration,bool drain) {
    now+=duration; level=l;
    if(edgeHandler) edgeHandler();
    if(drain && readLexus(frame)) ++count;
  };
  auto send=[&](uint32_t raw,bool inverted=false) {
    auto e=[&](uint8_t l,uint32_t us){edge(inverted ? !l : l,us,true);};
    e(0,50000);e(1,8923);e(0,4463);
    for(unsigned i=0;i<32;++i){e(1,558);e(0,raw&(uint32_t(1)<<i)?1674:558);}
    e(1,558);
  };
  send(0x31CE4480u);
  assert(count==1 && frame.command==0xCE && !std::strcmp(buttonName(frame),"MENU"));
  send(0x31CE0480u); // Foreign address, must not map.
  send(0x30CE4480u); // Bad complement.
  send(0x00FF4480u); // Valid complement, unknown command.
  assert(count==1);
  // Don't drain; exceed AVR-sized ring and verify capture recovers cleanly.
  for(int i=0;i<80;++i) edge(!level,558,false);
  assert(!read(frame) && takeDropped()>0 && takeDropped()==0);
  if(!level) edge(1,558,true);
  send(0x30CF4480u);
  assert(count==2 && !std::strcmp(buttonName(frame),"MAP"));
  end(); assert(!edgeHandler && !read(frame));
  level=0; assert(begin(2,false));
  send(0x31CE4480u,true);
  assert(count==3 && !std::strcmp(buttonName(frame),"MENU"));
  end();
  std::puts("PASS: public library API, external interrupt input, Lexus filtering, overflow/recovery, inverted input, end()");
}
