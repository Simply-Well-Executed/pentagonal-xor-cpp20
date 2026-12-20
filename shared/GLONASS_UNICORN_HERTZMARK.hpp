// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::HERTZMARK {
using U=unsigned long long;
inline constexpr U SECOND=1000000000ULL;
inline constexpr unsigned LANES=4,MAX_HZ=10000;
enum class LANE:unsigned {INPUT,SIMULATION,PRESENTATION,NETWORK};
struct RATE {unsigned hz{};};
struct STEP {U due{},remainder{};};
// Exact integer phase accumulation, remainder in billionths of an event.
// No per-tick rounding drift. Reject overflow before mutation.
constexpr bool advance(RATE rate,U elapsed,U remainder,STEP& out) noexcept {
 if(!rate.hz||rate.hz>MAX_HZ||remainder>=SECOND)return false;
 U whole=elapsed/SECOND,part=elapsed%SECOND;
 U fractional=part*rate.hz+remainder;
 U extra=fractional/SECOND;
 if(whole>(~U{0}-extra)/rate.hz)return false;
 out={whole*rate.hz+extra,fractional%SECOND};return true;
}
struct CONFIG {RATE lane[LANES]{};};
struct BATCH {U due[LANES]{};};
class CLOCK {
 CONFIG config_{};U phase_[LANES]{},last_{};bool ready_{};
public:
 constexpr bool initialize(CONFIG c,U now) noexcept {
  if(ready_)return false;
  for(auto r:c.lane)if(!r.hz||r.hz>MAX_HZ)return false;
  config_=c;last_=now;ready_=true;return true;
 }
 constexpr bool tick(U now,BATCH& out) noexcept {
  if(!ready_||now<last_)return false;
  STEP s[LANES]{};BATCH b{};
  for(unsigned i=0;i<LANES;++i){
   if(!advance(config_.lane[i],now-last_,phase_[i],s[i]))return false;
   b.due[i]=s[i].due;
  }
  for(unsigned i=0;i<LANES;++i)phase_[i]=s[i].remainder;
  last_=now;out=b;return true;
 }
 constexpr unsigned rate(LANE l) const noexcept {
  unsigned i=static_cast<unsigned>(l);return i<LANES?config_.lane[i].hz:0;
 }
 // Adapt only at the last processed timestamp; retain normalized event phase.
 // Evidence is caller-provided measured completion and backlog for this lane.
 // No claim of autonomous scheduling or measured performance.
 constexpr bool adapt(LANE l,U at,U expected,U completed,U backlog,
 unsigned minimum,unsigned maximum,U window_ns) noexcept {
  unsigned i=static_cast<unsigned>(l);
  if(!ready_||i>=LANES||at!=last_||window_ns<SECOND||window_ns>at||
     !expected||completed>expected||!minimum||minimum>maximum||maximum>MAX_HZ)return false;
  unsigned h=config_.lane[i].hz;
  if(h<minimum||h>maximum)return false;
  // Only accept a count consistent with the configured frequency over the
  // measurement interval to within one phase-boundary event.
  STEP s{};if(!advance({h},window_ns,0,s))return false;
  if(expected!=s.due&&(s.due==~U{0}||expected!=s.due+1))return false;
  if(completed<expected||backlog){if(h>minimum)--h;}
  else if(h<maximum)++h;
  config_.lane[i].hz=h;return true;
 }
};
constexpr bool regression() noexcept {
 CLOCK c;BATCH b{};CONFIG cfg{{{120},{60},{144},{30}}};
 if(c.tick(0,b)||!c.initialize(cfg,0)||c.initialize(cfg,0))return false;
 if(!c.tick(500000000,b)||b.due[0]!=60||b.due[1]!=30||b.due[2]!=72||b.due[3]!=15)return false;
 if(!c.tick(SECOND,b)||b.due[0]!=60||b.due[1]!=30||b.due[2]!=72||b.due[3]!=15)return false;
 if(c.tick(SECOND-1,b)||b.due[2]!=72)return false;
 if(c.adapt(LANE::NETWORK,SECOND,1,1,0,10,60,SECOND))return false;
 if(!c.adapt(LANE::NETWORK,SECOND,30,29,1,10,60,SECOND)||
 c.rate(LANE::NETWORK)!=29||c.rate(LANE::INPUT)!=120||
 c.rate(LANE::SIMULATION)!=60||c.rate(LANE::PRESENTATION)!=144)return false;
 if(!c.tick(2*SECOND,b)||b.due[3]!=29)return false;
 if(!c.adapt(LANE::NETWORK,2*SECOND,29,29,0,10,60,SECOND)||
 c.rate(LANE::NETWORK)!=30)return false;
 STEP a{},z{};
 if(!advance({60},16666666,0,a)||a.due!=0||
 !advance({60},1,a.remainder,z)||z.due!=1||z.remainder!=20)return false;
 return !advance({0},1,0,z)&&!advance({MAX_HZ+1},1,0,z)&&
 !advance({1},1,SECOND,z)&&advance({MAX_HZ},~U{0},0,z);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,RELEASE_HOLD=true;
}
