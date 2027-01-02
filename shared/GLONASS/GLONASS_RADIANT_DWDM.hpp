// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_SIDECHANNEL.hpp"
namespace GLONASS::RADIANT::DWDM {
using U=CALCI::U;
using I=long long;
using State=CALCI::State;
inline constexpr unsigned EDITION=202010, CAPACITY=16;
inline constexpr I ANCHOR=193100000000000LL, STEP=6250000000LL;
// Local bounded profile, not normative limits on ITU-T equipment.
inline constexpr I MAX_INDEX=4096;
struct Grid {I n{};unsigned m{};};
struct Bounds {U lower{},center{},upper{},width{};};
constexpr bool bounds(Grid g,Bounds& out) noexcept {
 if(g.n < -MAX_INDEX||g.n > MAX_INDEX||!g.m||g.m>4096)return false;
 const I c=ANCHOR+g.n*STEP,half=I(g.m)*STEP;
 if(c<=half)return false;
 out={U(c-half),U(c),U(c+half),U(2*half)};return true;
}
// Half-open accounting intervals: touching permitted, no guard-band claim.
constexpr bool overlap(Bounds a,Bounds b) noexcept {
 return a.lower<b.upper&&b.lower<a.upper;
}
struct Allocation {
 U fiber{},direction{},channel{},source{},record{};
 Grid grid{};
};
struct Plan {unsigned edition{EDITION};U epoch{};unsigned count{};Allocation slot[CAPACITY]{};};
constexpr bool valid(const Plan& p) noexcept {
 if(p.edition!=EDITION||!p.epoch||p.count>CAPACITY)return false;
 for(unsigned i=0;i<p.count;++i){
  const auto& a=p.slot[i];Bounds x{};
  if(!a.fiber||(a.direction!=1&&a.direction!=2)||!a.channel||!a.source||!a.record||
     !bounds(a.grid,x))return false;
  for(unsigned j=0;j<i;++j){
   const auto& b=p.slot[j];Bounds y{};
   if(!bounds(b.grid,y)||a.channel==b.channel||
      (a.source==b.source&&a.record==b.record))return false;
   if(a.fiber==b.fiber&&a.direction==b.direction&&overlap(x,y))return false;
  }
 }
 return true;
}
// Pure proposed plan extension. No device control or persistent reservation.
constexpr bool append(const Plan& p,Allocation a,Plan& out) noexcept {
 if(!valid(p)||p.count>=CAPACITY)return false;
 Plan v=p;v.slot[v.count++]=a;
 if(!valid(v))return false;
 out=v;return true;
}
// Exact vacuum wavelength; fiber wavelength requires medium phase velocity.
constexpr State vacuum_wavelength(Grid g,CALCI::Metres& out) noexcept {
 Bounds b{};if(!bounds(g,b))return State::UNDEFINED;
 CALCI::MetresPerSecond c{};CALCI::Hertz f{};
 if(CALCI::R::make(false,CALCI::vacuum_c,1,c.value)!=State::EXACT||
 CALCI::R::make(false,b.center,1,f.value)!=State::EXACT)return State::HOLD;
 return CALCI::wavelength(c,f,out);
}
static_assert(sizeof(Plan)<=4096);
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 LIVE_IO=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
