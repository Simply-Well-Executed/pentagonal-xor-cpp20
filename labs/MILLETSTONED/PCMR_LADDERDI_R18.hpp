#pragma once
// SPDX-License-Identifier: 0BSD
#include "TRANSCONDUCTIVE_R17.hpp"
namespace milletstoned::lot29 {
namespace K=lot28;using U=K::U;using Ratio=K::Ratio;
inline constexpr unsigned MAX_ZONES=128;
struct Ladder {unsigned zones{};U station_mm[MAX_ZONES+1]{};};
constexpr bool build(U extent,U pitch,Ladder& out){
 if(!extent||!pitch||extent>1000000)return false;
 Ladder z{};
 while(z.station_mm[z.zones]<extent){
 if(z.zones==MAX_ZONES)return false;
 const U left=extent-z.station_mm[z.zones];
 z.station_mm[z.zones+1]=z.station_mm[z.zones]+(left<pitch?left:pitch);++z.zones;
 }out=z;return true;
}
constexpr bool witness(const Ladder& l,U extent,U pitch){
 if(!extent||!pitch||!l.zones||l.zones>MAX_ZONES||l.station_mm[0]||l.station_mm[l.zones]!=extent)return false;
 U total=0;
 for(unsigned i=0;i<l.zones;++i){
 if(l.station_mm[i+1]<=l.station_mm[i])return false;
 const U d=l.station_mm[i+1]-l.station_mm[i];
 if(d>pitch||(i+1<l.zones&&d!=pitch)||d>extent-total)return false;
 total+=d;
 }return total==extent;
}
struct Sample {U temperature_mk{},tick{};bool analog_valid{},digital_ready{};};
struct Phase {U target_mk{},tolerance_mk{},dwell_ticks{};};
struct Temporal {U last{},since{};bool seen{},in_band{},complete{};};
constexpr bool observe(const Phase& p,const Sample& s,Temporal& state){
 if(!p.target_mk||p.target_mk>1000000||!p.dwell_ticks||!s.temperature_mk||s.temperature_mk>1000000||(state.seen&&s.tick<=state.last))return false;
 Temporal z=state;z.last=s.tick;z.seen=true;
 const U delta=s.temperature_mk>p.target_mk?s.temperature_mk-p.target_mk:p.target_mk-s.temperature_mk;
 if(!s.analog_valid||!s.digital_ready||delta>p.tolerance_mk){z.in_band=false;z.complete=false;z.since=s.tick;}
 else {if(!z.in_band)z.since=s.tick;z.in_band=true;z.complete=s.tick-z.since>=p.dwell_ticks;}
 state=z;return true;
}
// Sampled dwell only; no inference of continuous conditions between samples.
struct Flux {bool reverse{};Ratio watts{};};
constexpr bool flux(const K::Layer& layer,const Sample& a,const Sample& b,Flux& out){
 if(!a.analog_valid||!b.analog_valid||!a.digital_ready||!b.digital_ready||a.tick!=b.tick||
 !a.temperature_mk||!b.temperature_mk||a.temperature_mk>1000000||b.temperature_mk>1000000)return false;
 K::Result r{};Flux z{};z.reverse=a.temperature_mk<b.temperature_mk;
 const U d=z.reverse?b.temperature_mk-a.temperature_mk:a.temperature_mk-b.temperature_mk;
 if(!K::calculate(layer,r)||!K::multiply(r.conductance,{d,1000},z.watts))return false;
 out=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
// 97 mm and 30 mm are exploratory bulk geometry, not standard wafer dimensions.
// PCMR is abstract instrumentation, not a biochemical protocol.
}
