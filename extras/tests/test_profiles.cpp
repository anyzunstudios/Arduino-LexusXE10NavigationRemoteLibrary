#include "../../src/LexusXE10NavigationRemote.h"
#include <cassert>
#include <cstring>
#include <cstdio>
#include <vector>
#include <algorithm>

static uint32_t now=0;
static uint8_t levels[4]={1,1,1,1};
static void (*handlers[4])()={nullptr,nullptr,nullptr,nullptr};
int digitalPinToInterrupt(uint8_t pin) { return pin<4 ? pin : NOT_AN_INTERRUPT; }
int digitalRead(uint8_t p) { return levels[p]; }
uint32_t micros() { return now; }
void pinMode(uint8_t,int) {}
void attachInterrupt(int irq,void (*f)(),int) { handlers[irq]=f; }
void detachInterrupt(int irq) { handlers[irq]=nullptr; }
void noInterrupts() {}
void interrupts() {}

struct Edge { uint32_t t; uint8_t pin,level; };
static std::vector<Edge> edges;
static void frame(uint8_t pin,uint32_t start,uint32_t raw,bool inverted=false) {
  uint32_t t=start;
  auto e=[&](uint8_t l,uint32_t width){ t+=width; edges.push_back({t,pin,uint8_t(inverted ? !l:l)}); };
  e(0,0);e(1,8923);e(0,4463);
  for(unsigned i=0;i<32;++i){e(1,558);e(0,raw&(uint32_t(1)<<i)?1674:558);}
  e(1,558);
}
static uint32_t word(uint8_t cmd,uint16_t addr=0x4480) {
  return uint32_t(addr)|(uint32_t(cmd)<<16)|(uint32_t(uint8_t(~cmd))<<24);
}
template<class A, class B>
static void run(A& a,B& b,uint32_t start) {
  // Sort relative to start so wraparound is represented correctly.
  std::stable_sort(edges.begin(),edges.end(),[&](const Edge& x,const Edge& y){
    return uint32_t(x.t-start)<uint32_t(y.t-start);
  });
  for (const auto& e:edges) {
    now=e.t; levels[e.pin]=e.level; if(handlers[e.pin]) handlers[e.pin]();
    if (e.pin==2) a.update(); else b.update();
  }
  edges.clear();
}
int main() {
  static_assert(sizeof(RemoteButton)==1,"Compact button ID");
  static_assert(sizeof(LexusRemoteLite)<sizeof(LexusRemote),"Lite must use less RAM");
  LexusRemote complete;
  LexusRemoteLite lite, third;
  assert(complete.begin(2,RemoteTypeWired));
  assert(lite.begin(3,RemoteTypeIR));
  assert(!third.begin(1));
  assert(complete.getPressed()==RemoteButton::NONE && lite.getHeld()==lite.NONE);
  assert(!complete.Button("invalid").Pressed && !complete.Button(nullptr).Held);
  assert(!lite.isPressed(RemoteButton(255)));
  uint32_t start=100000;
  frame(2,start,word(0xD0));frame(3,start+2000,word(0xD0));run(complete,lite,start);
  assert(complete.isPressed(complete.PLUS) && complete.isPressed("PLUS"));
  assert(complete.isPressed(RemoteButton::PLUS) && complete.isPressed("DETAIL"));
  assert(complete.Button("PLUS").JustPressed && complete.Button(complete.PLUS).Pressed);
  assert(complete.getPressed()==RemoteButton::PLUS && complete.getJustPressed()==RemoteButton::PLUS);
  assert(complete.LastButton==RemoteButton::PLUS && lite.LastButton==lite.MINUS);
  assert(lite.isPressed(lite.MINUS) && lite.isPressed(lite.DETAIL));
  assert(!lite.isPressed(lite.PLUS) && lite.Button(lite.MINUS).JustPressed);
  const RemoteButton& constant=lite.MINUS; // C++11 ODR-use.
  assert(constant==RemoteButton::MINUS);
  switch (lite.getPressed()) {
    case lite.MINUS: break;
    default: assert(false);
  }
  assert(lite.RemoteRawID==0x4480 && lite.RemoteCommandRaw==0xD0 && lite.RawAvailable);
  for(uint32_t n=1;n<=4;++n) {
    frame(2,start+n*108000,word(0xD0));
    frame(3,start+2000+n*108000,word(0xD0));run(complete,lite,start+n*108000);
  }
  assert(complete.isHeld("PLUS") && complete.isHeld(complete.PLUS) && complete.isHeld(RemoteButton::PLUS));
  assert(lite.getHeld()==lite.MINUS && lite.getJustHeld()==lite.MINUS);
  assert(lite.Button(lite.MINUS).PressedMs==432 && lite.isJustHeld(lite.DETAIL));
  switch (lite.getHeld()) {
    case lite.MINUS: break;
    case lite.PLUS: assert(false); break;
    default: assert(false);
  }
  // Foreign/invalid frames must not renew state; new command releases previous.
  frame(2,start+540000,word(0xCF));frame(3,start+542000,word(0xCD));run(complete,lite,start+540000);
  assert(complete.isReleased(complete.PLUS) && complete.isReleased("DETAIL"));
  assert(complete.getReleased()==RemoteButton::PLUS && complete.getPressed()==RemoteButton::MAP);
  assert(lite.getReleased()==lite.MINUS && lite.getPressed()==lite.DISP);
  assert(lite.isReleased(lite.DETAIL) && lite.isJustPressed(lite.DISP));
  assert(lite.getHeld()==lite.NONE && lite.Button(lite.DISP).PressedMs==0);
  now+=180001;complete.update();lite.update();
  assert(complete.isReleased("POS") && complete.getReleased()==RemoteButton::MAP);
  assert(lite.isReleased(lite.SCREEN) && lite.getReleased()==lite.DISP);
  assert(lite.getPressed()==lite.NONE && lite.LastButton==lite.DISP);
  complete.update();lite.update();
  assert(!complete.isReleased("MAP") && lite.getReleased()==lite.NONE);
  assert(lite.getJustPressed()==lite.NONE && lite.getJustHeld()==lite.NONE);
  complete.end();lite.end();assert(third.begin(1));third.end();
  // Same compact implementation supports two simultaneous Lite remotes.
  LexusRemoteLite doubleLite[2];
  assert(doubleLite[0].begin(2,RemoteTypeWired) && doubleLite[1].begin(3,RemoteTypeIR));
  start=now+100000;frame(2,start,word(0xCE));frame(3,start,word(0xCF));
  run(doubleLite[0],doubleLite[1],start);
  assert(doubleLite[0].getPressed()==doubleLite[0].MENU);
  assert(doubleLite[1].getPressed()==doubleLite[1].POS);
  std::printf("PASS: mixed and dual Lite, typed/text queries, direct switch constants, aliases, RAW, events. Object sizes complete=%zu lite=%zu\n",sizeof(LexusRemote),sizeof(LexusRemoteLite));
}
