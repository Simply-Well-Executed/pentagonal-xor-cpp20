/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_BINOMIALPHASINGQUASTAR_R01.hpp"
namespace SWE::BIOFIZZ::QUASTAR_PHASE_LOOPBACK_R01 {
namespace Q=BINOMIALPHASINGQUASTAR_R01;namespace A=Q::A;
namespace B=A::B;namespace X=A::X;
using U=Q::U;using W=Q::W;
static_assert(sizeof(U)==8&&sizeof(W)==8);
inline constexpr U CAPACITY=32ULL,WHIPPING_THRESHOLD=9ULL;
enum class Pole:U { unknown=0ULL,north=1ULL,east=2ULL,south=3ULL,west=4ULL };
enum class Direction:U { unknown=0ULL,up=1ULL,down=2ULL };
enum class Transition:U { unresolved=0ULL,tarnishing_order=1ULL,half_boundary=2ULL,
 farting_order=3ULL,revorie_order=4ULL,loopbacking=5ULL };
enum class Fault:U { not_reported=0ULL,none_reported=1ULL,thermal=2ULL,electrical=3ULL };
enum class Disposition:U { model_ordered=1ULL,review=2ULL,hold=3ULL,stop=4ULL };
constexpr bool known(Pole p) noexcept {return U(p)>=1ULL&&U(p)<=4ULL;}
constexpr Direction direction(Pole p) noexcept {
 return p==Pole::north||p==Pole::south?Direction::up:
 p==Pole::east||p==Pole::west?Direction::down:Direction::unknown;
}
constexpr Transition classify(Pole a,Pole b) noexcept {
 if(!known(a)||!known(b))return Transition::unresolved;
 const U x=U(a)-1ULL,y=U(b)-1ULL;
 if(y==(x+3ULL)%4ULL)return Transition::loopbacking;
 if(y!=(x+1ULL)%4ULL)return Transition::unresolved;
 switch(a){
 case Pole::north:return Transition::tarnishing_order;
 case Pole::east:return Transition::half_boundary;
 case Pole::south:return Transition::farting_order;
 case Pole::west:return Transition::revorie_order;
 default:return Transition::unresolved;
 }
}
// Phase and fault are supplied observations, not inferred from power crossing.
// The time stamp is a logical CALANDER observation, not a sensor acquisition.
struct Observation {
 U sequence{},source{}; X::RECORD stamp{}; Pole pole{};
 Fault fault{}; U fault_source{};
};
struct Window {U source{},cycle{},count{}; Observation samples[CAPACITY]{};};
struct Step {
 Transition transition{}; U consecutive_reverse{};
 bool whipping_latched{},unresolved_latched{},review_latched{},stop_latched{};
 Disposition disposition{Disposition::hold};
};
struct Report {
 Window source{}; U slot{}; Step steps[CAPACITY]{};
 U tarnishing{},farting{},loopbacks{},unresolved{},revorie{};
 bool whipping_latched{},fault_stop{},incomplete{};
 Disposition disposition{Disposition::hold};
};
constexpr bool in_window(const Observation& o,const B::Input& r) noexcept {
 if(!o.sequence||!o.source||U(o.pole)>4ULL||U(o.fault)>3ULL||
    o.stamp.identity.role!=X::ROLE::OBSERVATION||
    (o.fault==Fault::not_reported?o.fault_source!=0ULL:
      !o.fault_source||o.fault_source==o.source))return false;
 int lo=0,hi=0;
 return X::compare(r.begin,o.stamp,lo)==X::STATUS::EXACT&&lo<=0&&
  X::compare(o.stamp,r.end,hi)==X::STATUS::EXACT&&hi<=0;
}
// Bounded replay over one existing CALANDER cycle. No actuator, recovery,
// automatic clear or assertion of physical safety. Report can retain STOP.
constexpr bool evaluate(const A::Journal& journal,U slot,const Window& in,Report& out) noexcept {
 if(!A::verify(journal)||slot>=journal.thermal.count||!in.source||
    in.count<1ULL||in.count>CAPACITY)return false;
 const auto& r=journal.thermal.records[slot].source;
 if(in.cycle!=r.cycle)return false;
 Report result{};result.source=in;result.slot=slot;
 U streak=0ULL;bool whip=false,unresolved=false,review=false,stop=false;
 for(U i=0ULL;i<in.count;++i){
  const auto& o=in.samples[i];
  if(!in_window(o,r))return false;
  for(U k=0ULL;k<i;++k){
   const auto& prev=in.samples[k];
   if(prev.source==o.source||X::same(prev.stamp.identity,o.stamp.identity))return false;
  }
  Transition tr=Transition::unresolved;
  if(i){
   const auto& prev=in.samples[i-1ULL];int order=0;
   if(X::compare(prev.stamp,o.stamp,order)!=X::STATUS::EXACT||order>=0||
      o.sequence<=prev.sequence)return false;
   if(o.sequence-prev.sequence==1ULL)tr=classify(prev.pole,o.pole);
   if(tr==Transition::loopbacking){
    ++result.loopbacks;++streak;review=true;
    if(streak>=WHIPPING_THRESHOLD)whip=true;
   }else{
    streak=0ULL;
    if(tr==Transition::unresolved){++result.unresolved;unresolved=true;}
    if(tr==Transition::tarnishing_order)++result.tarnishing;
    if(tr==Transition::farting_order)++result.farting;
    if(tr==Transition::revorie_order)++result.revorie;
   }
  }else if(!known(o.pole)){unresolved=true;}
  if(o.fault==Fault::thermal||o.fault==Fault::electrical)stop=true;
  if(o.fault==Fault::not_reported)review=true;
  const auto d=stop?Disposition::stop:whip||unresolved||!i?Disposition::hold:
    review?Disposition::review:Disposition::model_ordered;
  result.steps[i]={tr,streak,whip,unresolved,review,stop,d};
 }
 result.whipping_latched=whip;result.fault_stop=stop;
 result.incomplete=unresolved||in.count<2ULL;
 result.disposition=result.steps[in.count-1ULL].disposition;
 out=result;return true;
}
// Retain the original numerical crossing separately from phase-order evidence.
struct Integrated {Q::Assembly power_crossing{};Report chronology{};};
constexpr bool bind(const A::Journal& journal,U before_slot,U after_slot,
 const Q::P::Input& before,const Q::P::Input& after,const Window& in,Integrated& out) noexcept {
 Integrated r{};
 if(!Q::hypernova(journal,before_slot,after_slot,before,after,r.power_crossing)||
    !evaluate(journal,after_slot,in,r.chronology))return false;
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_FAULT_DETECTOR=false,
 HARDWARE_PROTECTION=false,DURABLE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
