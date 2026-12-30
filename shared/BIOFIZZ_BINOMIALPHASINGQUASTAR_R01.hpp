/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TERSILE_PLANQS_R03.hpp"
namespace SWE::BIOFIZZ::BINOMIALPHASINGQUASTAR_R01 {
namespace P=TERSILE_PLANQS_R03;
namespace A=P::A;
using W=P::W;using U=P::U;
enum class Face:W { planqs=1LL,tersile_distance=2LL,biofizz_calander=3LL,characteristic=4LL,physics=5LL };
inline constexpr Face founders[4]={Face::planqs,Face::tersile_distance,Face::biofizz_calander,Face::characteristic};
inline constexpr Face apex=Face::physics;
enum class Order:W { less=-1LL,equal=0LL,greater=1LL };
enum class Lip:W { none=0LL,strict_flip=1LL,depart_tie=2LL,arrive_tie=3LL };
enum class Lead:W { none=0LL,first=1LL,second=2LL,ambiguous=3LL };
enum class Phase:W { none=0LL,tarnishing=1LL,farting=2LL,unresolved=3LL };
inline constexpr char CURSING[]="CosineCosine2ndCosine";
inline constexpr char TARNISHING[]="TangentTangent2ndSine";
inline constexpr char FARTING[]="ArcSineCoSine2ndTangent";
// Symbolic research labels, no numeric trigonometric mapping or pi identity inferred.
struct Event {
 Order before{},after{}; Lip lip{}; Lead lead{}; Phase phase{};
 bool cursing{};
 W delta_first_mw{},delta_second_mw{},delta_first_ms{},delta_second_ms{},delta_energy_uj{};
 A::Integral opening{},closing{};
};
constexpr Order order(W first,W second) noexcept {
 return first<second?Order::less:first>second?Order::greater:Order::equal;
}
constexpr bool emulate(const A::Trace& before,const A::Trace& after,Event& out) noexcept {
 Event e{};
 if(before.count!=2ULL||after.count!=2ULL||
  !A::integrate(before,e.opening)||!A::integrate(after,e.closing))return false;
 const auto& a=before.segments[0];const auto& b=before.segments[1];
 const auto& c=after.segments[0];const auto& d=after.segments[1];
 e.before=order(a.milliwatts,b.milliwatts);e.after=order(c.milliwatts,d.milliwatts);
 e.delta_first_mw=c.milliwatts-a.milliwatts;e.delta_second_mw=d.milliwatts-b.milliwatts;
 e.delta_first_ms=c.milliseconds-a.milliseconds;e.delta_second_ms=d.milliseconds-b.milliseconds;
 e.delta_energy_uj=e.closing.microjoules-e.opening.microjoules;
 e.cursing=e.delta_first_ms>0LL;
 if(e.before!=e.after){
  e.lip=e.before==Order::equal?Lip::depart_tie:e.after==Order::equal?Lip::arrive_tie:Lip::strict_flip;
 }
 const bool first=e.delta_first_mw!=0LL,second=e.delta_second_mw!=0LL;
 e.lead=first?(second?Lead::ambiguous:Lead::first):(second?Lead::second:Lead::none);
 if(e.lip==Lip::strict_flip||e.lip==Lip::depart_tie){
  e.phase=e.lead==Lead::first?Phase::tarnishing:e.lead==Lead::second?Phase::farting:Phase::unresolved;
 }
 out=e;return true;
}
// HYPERNOVA-style four-founder assembly, not an astrophysical event.
// Both canonical trace records and both independent PLANQS inputs retained.
struct Assembly {
 U before_slot{},after_slot{};
 A::Trace before_trace{},after_trace{};
 P::Witness before_distance{},after_distance{};
 Event event{};
};
constexpr bool hypernova(const A::Journal& j,U before_slot,U after_slot,
 const P::Input& before,const P::Input& after,Assembly& out) noexcept {
 if(!A::verify(j)||before_slot>=j.thermal.count||after_slot>=j.thermal.count||
    after_slot!=before_slot+1ULL)return false;
 Assembly a{};a.before_slot=before_slot;a.after_slot=after_slot;
 if(!P::bind(j,before_slot,before,a.before_distance)||!P::bind(j,after_slot,after,a.after_distance)||
    !emulate(j.traces[before_slot],j.traces[after_slot],a.event))return false;
 a.before_trace=j.traces[before_slot];a.after_trace=j.traces[after_slot];
 out=a;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_QUALIFIED=false,
 HISTORICAL_FART_EQUIVALENCE=false,TRIGONOMETRIC_MAPPING_QUALIFIED=false,
 INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
