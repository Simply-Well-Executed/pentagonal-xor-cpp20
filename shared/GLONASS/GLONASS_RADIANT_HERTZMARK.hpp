// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_CALCI.hpp"
#include "GLONASS_UNICORN_HERTZMARK.hpp"
namespace GLONASS::RADIANT::HERTZMARK {
namespace H=::GLONASS::UNICORN::HERTZMARK;
namespace R=CALCI::R;
using U=H::U;
// Fixed cadence profile; no adaptation of RF carrier or SC01 Q agreement.
// Supplied timestamps are monotonic nanoseconds in one caller-owned epoch.
struct Stamp {U ns{};};
struct Cadence {H::RATE rate{};};
struct State {
 U epoch{};
 Cadence cadence{};
 Stamp origin{},last{};
 U events{},remainder{};
};
struct Receipt {
 U epoch{};
 Stamp begin{},end{};
 U due{},missed{},total{},remainder{};
};
constexpr bool initialize(U epoch,Cadence c,Stamp now,State& out) noexcept {
 H::STEP z{};
 if(!epoch||!H::advance(c.rate,0,0,z))return false;
 out={epoch,c,now,now,0,0};return true;
}
constexpr bool valid(const State& s) noexcept {
 H::STEP expected{};
 return s.epoch&&s.last.ns>=s.origin.ns&&
 H::advance(s.cadence.rate,s.last.ns-s.origin.ns,0,expected)&&
 expected.due==s.events&&expected.remainder==s.remainder;
}
// Missed means due events beyond explicitly supplied service budget for
// THIS interval, not measured loss or a queue that silently discards work.
constexpr bool advance(const State& s,U epoch,Stamp now,U service_budget,
 State& out,Receipt& receipt) noexcept {
 if(!valid(s)||epoch!=s.epoch||now.ns<s.last.ns)return false;
 H::STEP z{};
 if(!H::advance(s.cadence.rate,now.ns-s.last.ns,s.remainder,z)||
 z.due>~U{0}-s.events)return false;
 State v=s;v.last=now;v.events+=z.due;v.remainder=z.remainder;
 if(!valid(v))return false;
 Receipt r{epoch,s.last,now,z.due,z.due>service_budget?z.due-service_budget:0,
 v.events,v.remainder};
 out=v;receipt=r;return true;
}
// Explicit conversion from elapsed nanoseconds to modeled seconds.
// No conversion of logical cadence to carrier frequency.
constexpr CALCI::State elapsed(Stamp origin,Stamp now,CALCI::Seconds& out) noexcept {
 if(now.ns<origin.ns)return CALCI::State::UNDEFINED;
 CALCI::Exact v{};
 auto s=R::make(false,now.ns-origin.ns,H::SECOND,v);
 if(s==CALCI::State::EXACT)out={v};return s;
}
// Carrier phase derived from fixed CALCI law at two modeled timestamps,
// not from scheduler event counts. Preserve signed unwrapped displacement.
struct PhaseReceipt {CALCI::Sample begin{},end{};CALCI::Turns delta{};};
constexpr CALCI::State phase_interval(const CALCI::PhaseLaw& law,Stamp origin,
 Stamp begin,Stamp end,PhaseReceipt& out) noexcept {
 using S=CALCI::State;
 if(begin.ns<origin.ns||end.ns<begin.ns)return S::UNDEFINED;
 CALCI::Seconds a{},b{};PhaseReceipt v{};
 if(elapsed(origin,begin,a)!=S::EXACT||elapsed(origin,end,b)!=S::EXACT)return S::HOLD;
 auto sa=CALCI::sample(law,a,v.begin);if(sa!=S::EXACT)return sa;
 auto sb=CALCI::sample(law,b,v.end);if(sb!=S::EXACT)return sb;
 R::RATIONAL<8> x{},y{},d{};
 if(R::resize(v.end.phase.value,x)!=S::EXACT||
 R::resize(v.begin.phase.value,y)!=S::EXACT||
 R::difference(x,y,d)!=S::EXACT||
 R::resize(d,v.delta.value)!=S::EXACT)return S::HOLD;
 out=v;return S::EXACT;
}
inline constexpr bool NATIVE_QUALIFIED=false,CLOCK_MEASURED=false,
 TIMING_ESTABLISHED=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
static_assert(sizeof(State)<=4096&&sizeof(Receipt)<=4096);
}
