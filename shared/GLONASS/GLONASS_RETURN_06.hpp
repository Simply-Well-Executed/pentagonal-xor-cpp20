// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_05.hpp"
namespace GLONASS::RETURN_06 {
using I=long long;
using U=unsigned long long;
enum class STATE { INVALID, ZERO_DASH, REJECTED, ACCEPTED };
enum class ROUTE { YIN, YANG };
struct DATUM { U id; I harmonic; bool nice,kind; };
struct FRACTION { I numerator,denominator; };
struct WITNESS {
 DATUM source;
 STATE state;
 ROUTE route;
 I magnitude;
 FRACTION wavelength;
 FRACTION inverse_square;
};
// NICE and KIND are explicit caller-supplied predicates, not inferred physics.
// Preserve rejected records and sign. Zero is not a valid harmonic divisor.
// Positive harmonics route YIN, negative harmonics YANG: declared convention.
constexpr WITNESS BUNTUNTING(DATUM d,I velocity,I fundamental) noexcept {
 WITNESS w{d,STATE::INVALID,ROUTE::YIN,0,{},{}};
 if(!d.id||d.harmonic<-1000000||d.harmonic>1000000||
 velocity<1||velocity>1000000||fundamental<1||fundamental>1000000)return w;
 if(!d.harmonic){w.state=STATE::ZERO_DASH;return w;}
 w.route=d.harmonic<0?ROUTE::YANG:ROUTE::YIN;
 w.magnitude=d.harmonic<0?-d.harmonic:d.harmonic;
 if(d.nice==d.kind){w.state=STATE::REJECTED;return w;}
 w.state=STATE::ACCEPTED;
 w.wavelength={velocity,w.magnitude*fundamental};
 w.inverse_square={1,w.magnitude*w.magnitude};
 return w;
}
// Preserve three independent cycle values; zero only the derived output
// when all three measurements satisfy an explicit absolute threshold.
struct CYCLE { U id; I residual; };
struct FILTER { CYCLE source[3]; I output[3]; bool suppressed,valid; };
constexpr FILTER THREE_CYCLE(const CYCLE (&c)[3],I threshold) noexcept {
 FILTER f{};
 for(unsigned j=0;j<3;++j)f.source[j]=c[j];
 if(threshold<0||threshold>1000000)return f;
 for(unsigned j=0;j<3;++j){
  if(!c[j].id||c[j].residual<-1000000||c[j].residual>1000000)return f;
  for(unsigned k=0;k<j;++k)if(c[j].id==c[k].id)return f;
 }
 f.suppressed=true;
 for(unsigned j=0;j<3;++j)
  if(c[j].residual<-threshold||c[j].residual>threshold)f.suppressed=false;
 for(unsigned j=0;j<3;++j)f.output[j]=f.suppressed?0:c[j].residual;
 f.valid=true;return f;
}
// FIRE is a symbolic excitation label. NORTHSTAR tilt is metadata.
struct NORTHSTAR_HANDOFF {
 WITNESS harmonic;
 FILTER cycles;
 unsigned tilt_degrees;
 bool fire_label,valid;
};
constexpr NORTHSTAR_HANDOFF HANDOFF(WITNESS w,FILTER f,bool fire) noexcept {
 return {w,f,26,fire,w.state==STATE::ACCEPTED&&f.valid};
}
constexpr bool fixtures() noexcept {
 auto a=BUNTUNTING({1,2,true,false},300,5);
 auto b=BUNTUNTING({2,-2,false,true},300,5);
 if(a.state!=STATE::ACCEPTED||b.state!=STATE::ACCEPTED||
 a.route!=ROUTE::YIN||b.route!=ROUTE::YANG||b.source.harmonic!=-2)return false;
 if(a.wavelength.numerator!=300||a.wavelength.denominator!=10||
 a.inverse_square.denominator!=4)return false;
 if(BUNTUNTING({3,0,true,false},300,5).state!=STATE::ZERO_DASH||
 BUNTUNTING({4,3,true,true},300,5).state!=STATE::REJECTED||
 BUNTUNTING({5,3,false,false},300,5).state!=STATE::REJECTED||
 BUNTUNTING({6,3,true,false},300,0).state!=STATE::INVALID)return false;
 constexpr CYCLE c[]{{1,-1},{2,0},{3,1}};
 auto f=THREE_CYCLE(c,1);
 if(!f.valid||!f.suppressed||f.output[0]!=0||f.source[0].residual!=-1)return false;
 auto g=THREE_CYCLE(c,0);
 if(!g.valid||g.suppressed||g.output[0]!=-1)return false;
 constexpr CYCLE dup[]{{1,0},{1,0},{3,0}};
 return !THREE_CYCLE(dup,1).valid&&HANDOFF(a,f,true).valid&&
 HANDOFF(a,f,true).tilt_degrees==26;
}
static_assert(fixtures());
}
// Synthetic routing/filter contract, not an empirical noise or fire model.
