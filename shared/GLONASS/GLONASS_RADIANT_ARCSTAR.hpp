// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_SOLIDSTAR.hpp"
namespace GLONASS::RADIANT::ARCSTAR {
namespace R=CALCI::R;
using State=CALCI::State;
using Exact=CALCI::Exact;
using Wide=R::RATIONAL<8>;
inline constexpr unsigned ARCS=SOLIDSTAR::TRANSITIONS;
enum class Direction:unsigned {STILL,POSITIVE,NEGATIVE};
struct Arc {CALCI::Turns delta{},wrapped{};Direction direction{};};
struct Report {
 CROWN::Identity id{};
 CALCI::Turns initial{},terminal{},total{};
 Arc arcs[ARCS]{};
};
constexpr State wrap(CALCI::Turns phase,CALCI::Turns& out) noexcept {
 // Euclidean fractional part in [0,1), including negative phases.
 const auto& x=phase.value;
 if(!R::accounting(x))return State::UNDEFINED;
 R::NAT<2> q{},rem{};
 if(!R::divmod(x.numerator,x.denominator,q,rem))return State::HOLD;
 if(x.negative&&!R::zero(rem)&&!R::sub(x.denominator,rem,rem))return State::HOLD;
 Exact v{};v.numerator=rem;v.denominator=x.denominator;
 auto s=R::normalize(v);
 if(s==State::EXACT)out={v};return s;
}
constexpr State difference(CALCI::Turns end,CALCI::Turns begin,CALCI::Turns& out) noexcept {
 if(!R::accounting(end.value)||!R::accounting(begin.value))return State::UNDEFINED;
 Wide a{},b{},d{};Exact v{};
 if(R::resize(end.value,a)!=State::EXACT||R::resize(begin.value,b)!=State::EXACT||
 R::difference(a,b,d)!=State::EXACT||R::resize(d,v)!=State::EXACT)return State::HOLD;
 out={v};return State::EXACT;
}
constexpr Direction direction(const Exact& x) noexcept {
 return R::zero(x.numerator)?Direction::STILL:x.negative?Direction::NEGATIVE:Direction::POSITIVE;
}
constexpr State derive(const SOLIDSTAR::Trace& trace,Report& out) noexcept {
 if(!SOLIDSTAR::closed_candidate(trace))return State::UNDEFINED;
 Report v{};v.id=trace.id;CALCI::Sample initial{};
 if(CALCI::sample(trace.law,{},initial)!=State::EXACT)return State::HOLD;
 v.initial=initial.phase;auto previous=v.initial;
 Wide sum{};
 for(unsigned i=0;i<ARCS;++i){
  const auto now=trace.history[i].sample.phase;
  auto& arc=v.arcs[i];
  if(difference(now,previous,arc.delta)!=State::EXACT||
     wrap(arc.delta,arc.wrapped)!=State::EXACT)return State::HOLD;
  arc.direction=direction(arc.delta.value);
  Wide d{};
  if(R::resize(arc.delta.value,d)!=State::EXACT||R::sum(sum,d,sum)!=State::EXACT)return State::HOLD;
  previous=now;
 }
 v.terminal=previous;
 if(difference(v.terminal,v.initial,v.total)!=State::EXACT)return State::HOLD;
 Exact combined{};
 if(R::resize(sum,combined)!=State::EXACT||
 !SOLIDSTAR::equal_exact(combined,v.total.value))return State::HOLD;
 out=v;return State::EXACT;
}
// Wrapped displacement is NOT endpoint subtraction, shortest arc,
// instantaneous direction, physical path length or recovered cycle count.
// No interpolation, publication, hardware or timing concurrence authority.
static_assert(ARCS==3);
static_assert(sizeof(Report)<=4096);
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
