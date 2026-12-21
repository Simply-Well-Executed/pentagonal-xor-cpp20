// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_BOOLEANSTAR.hpp"
#include "GLONASS_RADIANT_HERTZMARK.hpp"
namespace GLONASS::RADIANT::QUADRATURE {
namespace R=CALCI::R;
using Exact=CALCI::Exact;
using State=CALCI::State;
using Wide=R::RATIONAL<8>;
using Turn=COMPASS::Turn;
// Dimensionless normalized-reference amplitude, not calibrated voltage.
// Reuse RF08 Q_RF type; do not conflate with Q_TIMING or Q_YIN.
struct I_RF {Exact amplitude{};};
using Q_RF=BOOLEANSTAR::Q_RF;
struct IQ {I_RF i{};Q_RF q{};};
constexpr bool valid(const IQ& z) noexcept {
 return R::accounting(z.i.amplitude)&&R::accounting(z.q.amplitude);
}
// z=I+jQ; active rotation by exp(j*angle).
constexpr bool rotate(const IQ& z,Turn t,IQ& out) noexcept {
 if(!valid(z))return false;
 const auto i=z.i.amplitude,q=z.q.amplitude;
 IQ v{};
 switch(t){
 case Turn::ZERO:v={{i},{q}};break;
 case Turn::LEFT:v={{R::negate(q)},{i}};break;
 case Turn::HALF:v={{R::negate(i)},{R::negate(q)}};break;
 case Turn::RIGHT:v={{q},{R::negate(i)}};break;
 default:return false;
 }
 out=v;return true;
}
constexpr bool inverse(const IQ& z,Turn t,IQ& out) noexcept {
 Turn inv{};return COMPASS::inverse(t,inv)&&rotate(z,inv,out);
}
// Squared envelope magnitude, not watts or physical power.
constexpr State norm2(const IQ& z,Exact& out) noexcept {
 if(!valid(z))return State::UNDEFINED;
 Wide i{},q{},a{},b{},sum{};Exact v{};
 if(R::resize(z.i.amplitude,i)!=State::EXACT||
 R::resize(z.q.amplitude,q)!=State::EXACT||
 R::product(i,i,a)!=State::EXACT||R::product(q,q,b)!=State::EXACT||
 R::sum(a,b,sum)!=State::EXACT||R::resize(sum,v)!=State::EXACT)return State::HOLD;
 out=v;return State::EXACT;
}
// Real projection I*cos(theta)-Q*sin(theta), exact quarter turns only.
constexpr bool project(const IQ& z,Turn t,Exact& out) noexcept {
 IQ v{};if(!rotate(z,t,v))return false;out=v.i.amplitude;return true;
}
// Accept exact quarter-turn phase only. No rounding to nearest angle.
constexpr State quarter(CALCI::Turns phase,Turn& out) noexcept {
 CALCI::Turns w{};auto s=ARCSTAR::wrap(phase,w);if(s!=State::EXACT)return s;
 for(unsigned k=0;k<4;++k){
  Exact target{};if(R::make(false,k,4,target)!=State::EXACT)return State::HOLD;
  if(SOLIDSTAR::equal_exact(w.value,target)){out=static_cast<Turn>(k);return State::EXACT;}
 }
 return State::HOLD;
}
constexpr State modeled_projection(const IQ& z,const CALCI::PhaseLaw& law,
 HERTZMARK::Stamp origin,HERTZMARK::Stamp now,Exact& out) noexcept {
 if(!valid(z))return State::UNDEFINED;
 CALCI::Seconds elapsed{};CALCI::Sample sample{};Turn t{};
 auto s=HERTZMARK::elapsed(origin,now,elapsed);if(s!=State::EXACT)return s;
 s=CALCI::sample(law,elapsed,sample);if(s!=State::EXACT)return s;
 s=quarter(sample.phase,t);if(s!=State::EXACT)return s;
 return project(z,t,out)?State::EXACT:State::UNDEFINED;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
static_assert(sizeof(IQ)<=4096);
}
