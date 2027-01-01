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
static void run(LexusRemote& a,LexusRemote& b,uint32_t start) {
  // Sort relative to start so wraparound is represented correctly.
  std::stable_sort(edges.begin(),edges.end(),[&](const Edge& x,const Edge& y){
    return uint32_t(x.t-start)<uint32_t(y.t-start);
  });
  for (const auto& e:edges) {
    now=e.t; levels[e.pin]=e.level; if(handlers[e.pin]) handlers[e.pin]();
    a.update(); b.update();
  }
  edges.clear();
}
int main() {
  LexusRemote remote[2], third;
  auto& w=remote[0]; auto& ir=remote[1];
  assert(!w.begin(99));
  assert(w.begin(2,RemoteTypeWired));
  assert(!ir.begin(2,RemoteTypeIR));
  assert(ir.begin(3,RemoteTypeIR));
  assert(!third.begin(1));
  assert(!w.setTiming(500,400,180) && !w.setTiming(0,400,0));
  assert(w.setTiming(0,400,180));
  assert(&w.MAP==&w.POS && &ir.Display==&ir.DISP && &w.DEST==&w.DESTINATION);
  assert(&w.TV==&w.OFF && &w.CURRENT_POSITION==&w.MAP && &w.CONFIRM==&w.ENTER);
  assert(&w.RETURN==&w.BACK && &w.INFORMATION==&w.INFO && &w.SCREEN==&w.DISP && &w.PICTURE_QUALITY_OFF==&w.DISP);
  uint32_t start=100000;
  // Simultaneous frames with the same code must map differently.
  frame(2,start,word(0xD0));frame(3,start+2000,word(0xD0));run(w,ir,start);
  assert(w.PLUS.Pressed && ir.MINUS.Pressed && !w.MINUS.Pressed && !ir.PLUS.Pressed);
  assert(w.AnyPressed && ir.AnyPressed && !w.AnyHeld && !ir.AnyHeld);
  assert(w.DETAIL.Pressed && ir.DETAIL.Pressed && !w.WIDE.Pressed && !ir.WIDE.Pressed);
  assert(ir.DETAIL.JustPressed && ir.DETAIL.PressedMs==ir.MINUS.PressedMs);
  assert(w.RemoteRawID==0x4480 && w.RemoteCommandRaw==0xD0 && w.RemoteDataRaw==word(0xD0));
  assert(!strcmp(w.LastButtonName,"PLUS") && !strcmp(ir.LastButtonName,"MINUS"));
  assert(ir.AnyJustPressed && ir.MINUS.JustPressed && ir.RawAvailable);
  ir.update(); assert(!ir.AnyJustPressed && !ir.RawAvailable && ir.MINUS.Pressed && !ir.DETAIL.JustPressed);
  // Three repeats are still short with the 400ms default.
  for (uint32_t i=1;i<=3;++i) {
    frame(2,start+i*108000,word(0xD0));
    frame(3,start+2000+i*108000,word(0xD0));run(w,ir,start+i*108000);
    assert(!w.AnyHeld && !ir.AnyHeld);
  }
  assert(w.PLUS.PressedMs==324 && ir.MINUS.PressedMs==324);
  // No HELD promotion from a mere timer, even after 400ms.
  now=start+410000; w.update(); ir.update(); assert(!w.AnyHeld && !ir.AnyHeld);
  frame(2,start+432000,word(0xD0));run(w,ir,start+432000);
  assert(w.PLUS.Held && w.AnyJustHeld && w.PLUS.JustHeld && w.PLUS.PressedMs==432);
  assert(w.DETAIL.Held && w.DETAIL.JustHeld && w.DETAIL.PressedMs==432);
  assert(!ir.AnyHeld && ir.MINUS.Pressed);
  w.update(); assert(w.AnyHeld && !w.AnyJustHeld);
  // Different direction ends the original press, while the other input releases independently.
  frame(2,start+540000,word(0xC4));run(w,ir,start+540000);
  assert(w.UP_RIGHT.Pressed && w.PLUS.Pressed==false && w.PLUS.PressedMs==0);
  assert(w.UP_RIGHT.JustPressed && w.PLUS.JustReleased && w.DETAIL.JustReleased && !w.DETAIL.Pressed);
  assert(w.Joystick.X==1 && w.Joystick.Y==1);
  assert(!ir.AnyPressed && !ir.AnyHeld && !ir.DETAIL.Pressed);
  now+=180001;w.update();ir.update();
  assert(w.UP_RIGHT.JustReleased && w.AnyJustReleased && !w.AnyPressed);
  assert(w.Joystick.X==0 && w.Joystick.Y==0 && !strcmp(w.LastButtonName,"UP_RIGHT"));
  w.update(); assert(!w.AnyJustReleased);
  // Profile aliases and IR-specific display code.
  start=now+100000; frame(2,start,word(0xCF));frame(3,start,word(0xCF));run(w,ir,start);
  assert(w.MAP.Pressed && ir.POS.Pressed && !strcmp(w.LastButtonName,"MAP") && !strcmp(ir.LastButtonName,"POS"));
  frame(2,start+108000,word(0xD2));frame(3,start+108000,word(0xCD));run(w,ir,start+108000);
  assert(w.Display.Pressed && ir.DISP.Pressed && !strcmp(w.LastButtonName,"DISP") && !strcmp(ir.LastButtonName,"DISP"));
  // Foreign address and unknown wired/IR command don't refresh the button.
  frame(2,start+216000,word(0xD2,0x0480));frame(3,start+216000,word(0xD2));run(w,ir,start+216000);
  assert(w.RemoteRawID==0x0480 && ir.RemoteCommandRaw==0xD2 && ir.RawAvailable);
  assert(w.Display.Pressed && ir.DISP.Pressed);
  now+=80000;w.update();ir.update();assert(!w.AnyPressed && !ir.AnyPressed);
  // Wired-only physical controls are unknown to the IR profile.
  const uint8_t absent[]={0xCB,0xCC,0x89,0x94,0xD2};
  for (uint8_t cmd:absent) {
    start=now+100000;frame(3,start,word(cmd));run(w,ir,start);
    assert(!ir.AnyPressed && !ir.AnyJustPressed && ir.RawAvailable);
    assert(ir.RemoteRawID==0x4480 && ir.RemoteCommandRaw==cmd);
  }
  // JP WIDE corresponds to wired MINUS and IR PLUS; TV is wired OFF only.
  start=now+100000; frame(2,start,word(0xD1));frame(3,start,word(0xD1));run(w,ir,start);
  assert(w.WIDE.Pressed && ir.WIDE.Pressed && !w.DETAIL.Pressed && !ir.DETAIL.Pressed);
  frame(2,start+108000,word(0x89));run(w,ir,start+108000);
  assert(w.TV.Pressed && w.OFF.Pressed && w.TV.JustPressed && !ir.TV.Pressed);
  frame(3,start+176000,word(0x89));run(w,ir,start+176000);
  assert(w.TV.Pressed && !ir.TV.Pressed && !ir.AnyJustPressed);
  now+=181000;w.update();ir.update();
  assert(w.TV.JustReleased && !w.TV.Pressed && !ir.AnyPressed);
  // Invalid complement cannot extend a mapped press or replace raw data.
  start=now+100000;frame(2,start,word(0xCE));run(w,ir,start);
  assert(w.MENU.Pressed);
  frame(2,start+108000,word(0xCE)^0x01000000u);run(w,ir,start+108000);
  assert(w.MENU.Pressed && !w.RawAvailable && w.RemoteDataRaw==word(0xCE));
  now+=80000;w.update();assert(!w.AnyPressed);
  // Custom press threshold; shorter pulses never produce a press or release event.
  assert(w.setTiming(100,250,180));
  start=now+100000;frame(2,start,word(0xCE));run(w,ir,start);
  assert(!w.AnyPressed);
  frame(2,start+108000,word(0xCE));run(w,ir,start+108000);
  assert(w.MENU.Pressed && w.MENU.JustPressed && !w.MENU.Held);
  frame(2,start+216000,word(0xCE));run(w,ir,start+216000);assert(!w.MENU.Held);
  frame(2,start+324000,word(0xCE));run(w,ir,start+324000);assert(w.MENU.Held);
  // Ring overflow must release, and capture recovers after resynchronisation.
  for(unsigned i=0;i<100;++i){now+=500; levels[2]=!levels[2]; handlers[2]();}
  w.update();assert(!w.AnyPressed && w.AnyJustReleased && w.takeDropped()>0 && w.takeDropped()==0);
  if (!levels[2]) {now+=500;levels[2]=1;handlers[2]();w.update();}
  assert(w.setTiming(0,400,180));
  start=now+100000;frame(2,start,word(0xCB));run(w,ir,start);assert(w.DEST.Pressed && w.DESTINATION.Pressed && !strcmp(w.LastButtonName,"DEST"));
  // Stop and re-use a slot; rollover and inverted signal.
  w.end();assert(!w.AnyPressed && handlers[2]==nullptr);
  assert(third.begin(1));third.end();
  ir.end();
  now=0xffff0000u;levels[2]=0;
  assert(w.begin(2,RemoteTypeIR,false));
  start=now+2000;frame(2,start,word(0xCD),true);run(w,ir,start);
  assert(w.DISP.Pressed && w.RawAvailable && w.RemoteDataRaw==0x32CD4480u);
  frame(2,start+108000,word(0xCD),true);run(w,ir,start+108000);
  assert(w.DISP.PressedMs==108 && !w.DISP.Held);
  now+=181000;w.update();assert(w.DISP.JustReleased);
  std::puts("PASS: dual interleaved inputs, physical profiles, timing, Japanese aliases, axes, one-update events, raw data, foreign filtering, overflow, slots, inversion and rollover");
}
