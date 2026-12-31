#pragma once
#include <stdint.h>

namespace nec {
enum class Kind { Full, FullRepeat, ShortRepeat, OrphanRepeat };
struct Frame {
  Kind kind;
  uint32_t start_us, delta_us, raw;
  uint16_t address;
  uint8_t command, inverse;
  bool extended, valid;
};
class Decoder {
  enum Phase { Seek, HeaderSpace, Mark, Space, Stop, ShortStop } phase = Seek;
  uint32_t start = 0, raw = 0, lastStart = 0, lastRaw = 0;
  uint8_t bits = 0;
  bool haveLast = false;
  static bool between(uint32_t x, uint32_t lo, uint32_t hi) { return x >= lo && x <= hi; }
  static bool mark(uint32_t us) { return between(us,350,800); }
  void seek(uint8_t level,uint32_t us,uint32_t end) {
    phase = Seek;
    if (!level && between(us,7500,10500)) { start=end-us; raw=0; bits=0; phase=HeaderSpace; }
  }
  static Frame make(Kind kind,uint32_t when,uint32_t delta,uint32_t data) {
    uint8_t a=data, b=data>>8, c=data>>16, d=data>>24;
    bool extended=(uint8_t(a^b)!=0xFF);
    return {kind,when,delta,data,uint16_t(extended ? (uint16_t(b)<<8)|a : a),c,d,extended,uint8_t(c^d)==0xFF};
  }
public:
  void reset() { phase=Seek; haveLast=false; raw=0; bits=0; }
  bool feed(uint8_t level,uint32_t us,uint32_t end,Frame& out) {
    switch (phase) {
      case Seek: seek(level,us,end); break;
      case HeaderSpace:
        if (level && between(us,3500,5500)) phase=Mark;
        else if (level && between(us,1750,2800)) phase=ShortStop;
        else seek(level,us,end);
        break;
      case Mark:
        if (!level && mark(us)) phase=Space; else seek(level,us,end); break;
      case Space:
        if (!level || (!between(us,350,850) && !between(us,1250,2100))) { seek(level,us,end); break; }
        if (us>=1250) raw|=uint32_t(1)<<bits;
        phase = (++bits==32) ? Stop : Mark;
        break;
      case Stop:
        if (!level && mark(us)) {
          uint32_t delta=haveLast ? start-lastStart : 0;
          bool repeat=haveLast && raw==lastRaw && between(delta,70000,150000);
          out=make(repeat?Kind::FullRepeat:Kind::Full,start,delta,raw);
          if (out.valid) { lastRaw=raw; lastStart=start; haveLast=true; }
          else haveLast=false;
          phase=Seek; return true;
        }
        seek(level,us,end); break;
      case ShortStop:
        if (!level && mark(us)) {
          uint32_t delta=haveLast ? start-lastStart : 0;
          if (haveLast && between(delta,40000,150000)) { out=make(Kind::ShortRepeat,start,delta,lastRaw); lastStart=start; }
          else { out={Kind::OrphanRepeat,start,delta,0,0,0,0,false,false}; haveLast=false; }
          phase=Seek; return true;
        }
        seek(level,us,end); break;
    }
    return false;
  }
};
}
