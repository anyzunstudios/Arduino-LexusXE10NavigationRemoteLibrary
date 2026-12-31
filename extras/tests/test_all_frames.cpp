#include "../../src/NecDecoder.h"
#include "../../src/RemoteButtons.h"
#include <cassert>
#include <cstring>
#include <cstdio>

int main() {
  using namespace nec;
  Decoder decoder;
  Frame frame{};
  uint32_t t=0xFFFFF000u;
  unsigned count=0;
  auto pulse=[&](uint8_t l,uint32_t width) {
    t+=width;
    if (decoder.feed(l,width,t,frame)) ++count;
  };
  auto send=[&](uint32_t raw){
    pulse(0,8923); pulse(1,4463);
    for (unsigned i=0;i<32;++i) {
      // Quantized widths model the AVR micros() granularity as well.
      pulse(0,560); pulse(1,raw&(uint32_t(1)<<i)?1672:556);
    }
    pulse(0,556);
  };
  const uint8_t buttons[]={0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xCB,0xCC,0xCE,0xCF,0xD0,0xD1,0xD2,0x89,0x94};
  for (uint8_t cmd:buttons) {
    pulse(1,50000);
    uint32_t raw=0x4480u | (uint32_t(cmd)<<16) | (uint32_t(uint8_t(~cmd))<<24);
    send(raw);
    assert(frame.valid && frame.extended && frame.address==0x4480 && frame.command==cmd);
    assert(std::strcmp(buttonName(frame.address,frame.command,frame.extended,frame.valid),"UNKNOWN")!=0);
  }
  assert(count==18);
  pulse(1,100000); send(0x5AA5ED12u);
  assert(frame.valid && !frame.extended && frame.address==0x12 && frame.command==0xA5);
  std::puts("PASS: 18 quantized extended NEC frames, micros rollover, classic NEC frame");
}
