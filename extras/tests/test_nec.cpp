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
  // Reconstruct pulse widths from the reported IR DISP word and measured frame intervals.
  d.reset();
  auto disp=[&](){pulse(0,8923); pulse(1,4463); for(unsigned i=0;i<32;++i){pulse(0,558);pulse(1,(0x32CD4480u&(uint32_t(1)<<i))?1674:558);}pulse(0,558);};
  disp(); assert(frames==6 && f.raw==0x32CD4480u && f.valid && f.extended && f.kind==Kind::Full);
  const uint32_t intervals[]={107468,107486,107464,107468,107487,107468,107486,107464};
  for(uint32_t interval:intervals){
    pulse(1,f.start_us+interval-t);disp();
    assert(f.kind==Kind::FullRepeat && f.delta_us==interval && f.valid && f.command==0xCD && f.inverse==0x32);
  }
  assert(frames==14);
  // Second real IR DISP log (#189–196): one full + seven full repeats.
  d.reset(); pulse(1,50000); disp();
  assert(f.raw==0x32CD4480u && f.valid && f.kind==Kind::Full);
  const uint32_t intervals2[]={107494,107465,107463,107491,107465,107492,107465};
  for (uint32_t interval:intervals2) {
    pulse(1,f.start_us+interval-t);disp();
    assert(f.kind==Kind::FullRepeat && f.delta_us==interval && f.valid && f.raw==0x32CD4480u);
  }
  assert(frames==22);
  std::puts("PASS: measured MENU, NEC2 full repeat, NEC short repeat, orphan repeat, invalid command complement, 17 IR DISP frames across two captures");
}
