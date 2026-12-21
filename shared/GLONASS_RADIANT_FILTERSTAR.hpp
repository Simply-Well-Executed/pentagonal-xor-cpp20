// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_SPECTRUM.hpp"
namespace GLONASS::RADIANT::FILTERSTAR {
namespace Q=QUADRATURE;
namespace R=CALCI::R;
using Exact=CALCI::Exact;
using State=CALCI::State;
using Wide=R::RATIONAL<16>;
inline constexpr unsigned TAPS=4;
// Real dimensionless coefficients acting on complex normalized samples.
// Fixed causal FIR, zero initial history; no analog or IIR claim.
struct Kernel {Exact h[TAPS]{};};
struct History {Q::IQ delay[TAPS-1]{};};
constexpr bool valid(const Kernel& k) noexcept {
 for(const auto& h:k.h)if(!R::accounting(h))return false;
 return true;
}
constexpr State dot(const Kernel& k,const Q::IQ (&samples)[TAPS],Q::IQ& out) noexcept {
 if(!valid(k))return State::UNDEFINED;
 for(const auto& x:samples)if(!Q::valid(x))return State::UNDEFINED;
 Wide i{},q{};
 for(unsigned n=0;n<TAPS;++n){
  Wide h{},a{},b{},p{},v{};
  if(R::resize(k.h[n],h)!=State::EXACT||
     R::resize(samples[n].i.amplitude,a)!=State::EXACT||
     R::resize(samples[n].q.amplitude,b)!=State::EXACT||
     R::product(h,a,p)!=State::EXACT||R::product(h,b,v)!=State::EXACT||
     R::sum(i,p,i)!=State::EXACT||R::sum(q,v,q)!=State::EXACT)return State::HOLD;
 }
 Q::IQ v{};
 if(R::resize(i,v.i.amplitude)!=State::EXACT||
    R::resize(q,v.q.amplitude)!=State::EXACT)return State::HOLD;
 out=v;return State::EXACT;
}
// History newest first. On any failure both output and history unchanged.
// Caller must retain the same kernel for a time-invariant response.
constexpr State step(const Kernel& k,const Q::IQ& input,History& history,Q::IQ& out) noexcept {
 Q::IQ samples[TAPS]={input,history.delay[0],history.delay[1],history.delay[2]},v{};
 // Reject output aliasing history: two distinct output objects required.
 for(auto& x:history.delay)if(&out==&x)return State::UNDEFINED;
 auto s=dot(k,samples,v);if(s!=State::EXACT)return s;
 History next{{samples[0],samples[1],samples[2]}};
 history=next;out=v;return State::EXACT;
}
// Exact frequency response on the four DFT bins only.
constexpr State response(const Kernel& k,SPECTRUM::Block& out) noexcept {
 if(!valid(k))return State::UNDEFINED;
 SPECTRUM::Block x{};
 for(unsigned n=0;n<TAPS;++n)x.value[n].i.amplitude=k.h[n];
 return SPECTRUM::forward(x,out);
}
// BIBO upper bound for each component: |y| <= gain * sup |x|.
// This is the coefficient L1 norm, not measured RF gain.
constexpr State gain_bound(const Kernel& k,Exact& out) noexcept {
 if(!valid(k))return State::UNDEFINED;
 Wide sum{};
 for(auto h:k.h){
  h.negative=false;Wide a{};
  if(R::resize(h,a)!=State::EXACT||R::sum(sum,a,sum)!=State::EXACT)return State::HOLD;
 }
 Exact v{};if(R::resize(sum,v)!=State::EXACT)return State::HOLD;
 out=v;return State::EXACT;
}
static_assert(TAPS==SPECTRUM::N&&sizeof(History)<=4096);
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
