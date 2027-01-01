// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_FILTERSTAR.hpp"
namespace GLONASS::RADIANT::MODULATION {
namespace Q=QUADRATURE;
namespace R=CALCI::R;
using Exact=CALCI::Exact;
using State=CALCI::State;
using Wide=R::RATIONAL<8>;
// Normalized complex envelope with explicit nonnegative AM gain.
constexpr State am(const Q::IQ& carrier,const Exact& gain,Q::IQ& out) noexcept {
 if(!Q::valid(carrier)||!CALCI::nonnegative(gain))return State::UNDEFINED;
 Wide g{},i{},q{},a{},b{};Q::IQ v{};
 if(R::resize(gain,g)!=State::EXACT||
 R::resize(carrier.i.amplitude,i)!=State::EXACT||
 R::resize(carrier.q.amplitude,q)!=State::EXACT||
 R::product(g,i,a)!=State::EXACT||R::product(g,q,b)!=State::EXACT||
 R::resize(a,v.i.amplitude)!=State::EXACT||
 R::resize(b,v.q.amplitude)!=State::EXACT)return State::HOLD;
 out=v;return State::EXACT;
}
// Coherent inverse only with known strictly positive gain.
constexpr State undo_am(const Q::IQ& signal,const Exact& gain,Q::IQ& out) noexcept {
 if(!Q::valid(signal)||!CALCI::positive(gain))return State::UNDEFINED;
 Wide g{},i{},q{},a{},b{};Q::IQ v{};
 if(R::resize(gain,g)!=State::EXACT||
 R::resize(signal.i.amplitude,i)!=State::EXACT||
 R::resize(signal.q.amplitude,q)!=State::EXACT||
 R::quotient(i,g,a)!=State::EXACT||R::quotient(q,g,b)!=State::EXACT||
 R::resize(a,v.i.amplitude)!=State::EXACT||
 R::resize(b,v.q.amplitude)!=State::EXACT)return State::HOLD;
 out=v;return State::EXACT;
}
// PM uses exact quarter-turn grid; no off-grid rounding.
constexpr State pm(const Q::IQ& base,CALCI::Turns phase,Q::IQ& out,bool inverse=false) noexcept {
 if(!Q::valid(base))return State::UNDEFINED;
 Q::Turn t{};auto s=Q::quarter(phase,t);if(s!=State::EXACT)return s;
 return (inverse?Q::inverse(base,t,out):Q::rotate(base,t,out))?State::EXACT:State::UNDEFINED;
}
// FM: piecewise constant signed modeled frequency during an explicitly
// supplied positive interval. Retain unwrapped phase, not only residue.
constexpr State fm_step(CALCI::Turns prior,CALCI::SignedCycleRate rate,
 CALCI::Seconds dt,CALCI::Turns& out) noexcept {
 if(!R::accounting(prior.value)||!R::accounting(rate.value)||!CALCI::positive(dt.value))
  return State::UNDEFINED;
 Wide p{},f{},t{},delta{},sum{};Exact v{};
 if(R::resize(prior.value,p)!=State::EXACT||R::resize(rate.value,f)!=State::EXACT||
 R::resize(dt.value,t)!=State::EXACT||R::product(f,t,delta)!=State::EXACT||
 R::sum(p,delta,sum)!=State::EXACT||R::resize(sum,v)!=State::EXACT)return State::HOLD;
 out={v};return State::EXACT;
}
// Recover average signed rate from known unwrapped endpoints, not from
// ambiguous wrapped samples or an unknown physical carrier.
constexpr State fm_rate(CALCI::Turns begin,CALCI::Turns end,CALCI::Seconds dt,
 CALCI::SignedCycleRate& out) noexcept {
 if(!R::accounting(begin.value)||!R::accounting(end.value)||!CALCI::positive(dt.value))
  return State::UNDEFINED;
 Wide a{},b{},t{},d{},f{};Exact v{};
 if(R::resize(begin.value,a)!=State::EXACT||R::resize(end.value,b)!=State::EXACT||
 R::resize(dt.value,t)!=State::EXACT||R::difference(b,a,d)!=State::EXACT||
 R::quotient(d,t,f)!=State::EXACT||R::resize(f,v)!=State::EXACT)return State::HOLD;
 out={v};return State::EXACT;
}
// Explicit baseband filter adapter; no implicit filtering of phase.
constexpr State filter(const FILTERSTAR::Kernel& k,const Q::IQ& input,
 FILTERSTAR::History& history,Q::IQ& out) noexcept {
 return FILTERSTAR::step(k,input,history,out);
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 LIVE_IO=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
