#include "../../src/NecDecoder.h"
#include <cassert>
#include <cstdio>
using namespace nec;
int main() {
  Decoder d; Frame f{}; uint32_t t=0; unsigned frames=0;
  auto pulse=[&](uint8_t l,uint32_t n){t+=n;if(d.feed(l,n,t,f))++frames;};
  // Measured exact MENU durations, first frame from the user's raw capture.
  const uint32_t spaces[]={553,558,558,558,558,558,558,1670,558,558,1674,558,553,558,1674,558,558,1674,1674,1669,558,558,1674,1674,1674,558,558,554,1674,1674,554,562};
  const uint32_t marks[]={558,558,558,558,558,558,558,559,558,558,559,558,558,558,559,558,558,555,559,559,558,558,559,555,559,558,558,557,559,559,558,557};
  auto menu=[&](){pulse(0,8923);pulse(1,4463);for(int i=0;i<32;++i){pulse(0,marks[i]);pulse(1,spaces[i]);}pulse(0,556);};
  menu();assert(frames==1 && f.kind==Kind::Full && f.extended && f.valid && f.raw==0x31CE4480u && f.address==0x4480 && f.command==0xCE);
  pulse(1,107645-t);menu();assert(frames==2 && f.kind==Kind::FullRepeat && f.delta_us==107645);
  pulse(1,215290-t);pulse(0,9000);pulse(1,2250);pulse(0,560);assert(frames==3 && f.kind==Kind::ShortRepeat && f.valid && f.command==0xCE);
  d.reset(); pulse(1,50000);pulse(0,9000);pulse(1,2250);pulse(0,560);assert(frames==4 && f.kind==Kind::OrphanRepeat && !f.valid);
  d.reset(); pulse(1,50000);pulse(0,9000);pulse(1,4500); for(int i=0;i<32;++i){pulse(0,560);pulse(1,560);}pulse(0,560);assert(frames==5 && !f.valid);
  std::puts("PASS: measured MENU, NEC2 full repeat, NEC short repeat, orphan repeat, invalid command complement");
}
