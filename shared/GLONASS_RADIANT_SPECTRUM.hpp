// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_QUADRATURE.hpp"
namespace GLONASS::RADIANT::SPECTRUM {
namespace Q=QUADRATURE;
namespace R=CALCI::R;
using State=CALCI::State;
using Wide=R::RATIONAL<16>;
inline constexpr unsigned N=4;
struct Block {Q::IQ value[N]{};};
struct SampleRate {CALCI::Hertz value{};};
// Forward DFT unnormalized; inverse divided by four. Exact rational
// roots of unity only. Wide accumulation avoids premature narrowing.
constexpr State transform(const Block& in,bool inverse,Block& out) noexcept {
 for(unsigned n=0;n<N;++n)if(!Q::valid(in.value[n]))return State::UNDEFINED;
 Block v{};Wide four{};
 if(R::make(false,4,1,four)!=State::EXACT)return State::HOLD;
 for(unsigned k=0;k<N;++k){
  Wide real{},imag{};
  for(unsigned n=0;n<N;++n){
   unsigned phase=(k*n)%N;
   if(!inverse)phase=(N-phase)%N;
   Q::IQ rotated{};Wide a{},b{};
   if(!Q::rotate(in.value[n],static_cast<Q::Turn>(phase),rotated)||
      R::resize(rotated.i.amplitude,a)!=State::EXACT||
      R::resize(rotated.q.amplitude,b)!=State::EXACT||
      R::sum(real,a,real)!=State::EXACT||
      R::sum(imag,b,imag)!=State::EXACT)return State::HOLD;
  }
  if(inverse&&(R::quotient(real,four,real)!=State::EXACT||
               R::quotient(imag,four,imag)!=State::EXACT))return State::HOLD;
  if(R::resize(real,v.value[k].i.amplitude)!=State::EXACT||
     R::resize(imag,v.value[k].q.amplitude)!=State::EXACT)return State::HOLD;
 }
 out=v;return State::EXACT;
}
constexpr State forward(const Block& in,Block& out) noexcept {return transform(in,false,out);}
constexpr State inverse(const Block& in,Block& out) noexcept {return transform(in,true,out);}
// Complex signed bin convention [-fs/2,fs/2): k=2 is -Nyquist.
constexpr State bin_frequency(SampleRate rate,unsigned k,CALCI::SignedCycleRate& out) noexcept {
 if(k>=N||!CALCI::positive(rate.value.value))return State::UNDEFINED;
 Wide f{},ratio{},v{};CALCI::Exact narrow{};
 unsigned magnitude=k<=2?k:4-k;
 if(R::resize(rate.value.value,f)!=State::EXACT||
 R::make(k>=2,magnitude,4,ratio)!=State::EXACT||
 R::product(f,ratio,v)!=State::EXACT||
 R::resize(v,narrow)!=State::EXACT)return State::HOLD;
 out={narrow};return State::EXACT;
}
// Alias equivalence for complex uniform sampling: (f1-f2)/fs integer.
// This does not reconstruct analog input or identify an unknown carrier.
constexpr State aliases(SampleRate rate,CALCI::SignedCycleRate a,
 CALCI::SignedCycleRate b,bool& out) noexcept {
 if(!CALCI::positive(rate.value.value)||!R::accounting(a.value)||!R::accounting(b.value))
  return State::UNDEFINED;
 Wide x{},y{},f{},d{},ratio{};
 if(R::resize(a.value,x)!=State::EXACT||R::resize(b.value,y)!=State::EXACT||
 R::resize(rate.value.value,f)!=State::EXACT||R::difference(x,y,d)!=State::EXACT||
 R::quotient(d,f,ratio)!=State::EXACT)return State::HOLD;
 R::NAT<16> q{},rem{};
 if(!R::divmod(ratio.numerator,ratio.denominator,q,rem))return State::HOLD;
 out=R::zero(rem);return State::EXACT;
}
static_assert(sizeof(Block)<=4096);
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
