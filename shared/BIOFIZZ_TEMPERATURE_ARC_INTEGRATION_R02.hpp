/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TEMPERATURE_REVORIE_CALANDER_R01.hpp"
namespace SWE::BIOFIZZ::TEMPERATURE_ARC_INTEGRATION_R02 {
namespace B=TEMPERATURE_REVORIE_CALANDER_R01;
namespace X=B::X;
using W=B::W;using U=B::U;
inline constexpr U MAX_SEGMENTS=16ULL;
inline constexpr W MAX_MS=1000000LL,MAX_MW=10000000LL,MAX_UJ=1000000000000LL;
inline constexpr W FS_PER_MS=1000000000000LL;
// Explicit piecewise-constant power model. Each segment is ordered and retained.
struct Segment { W milliwatts{},milliseconds{}; U source{}; };
struct Trace { U source{},count{}; Segment segments[MAX_SEGMENTS]{}; };
struct Integral { W milliseconds{},microjoules{}; };
constexpr bool duration(const X::RECORD& a,const X::RECORD& b,W& out) noexcept {
 int order=0;
 if(X::compare(a,b,order)!=B::A::STATUS::EXACT||order>=0)return false;
 const U seconds=b.elapsed.seconds-a.elapsed.seconds;
 if(seconds>1001ULL)return false;
 const W frac=static_cast<W>(b.elapsed.femtoseconds)-static_cast<W>(a.elapsed.femtoseconds);
 if(frac%FS_PER_MS!=0LL)return false;
 const W ms=static_cast<W>(seconds)*1000LL+frac/FS_PER_MS;
 if(ms<1LL||ms>MAX_MS)return false;
 out=ms;return true;
}
constexpr bool integrate(const Trace& t,Integral& out) noexcept {
 if(!t.source||!t.count||t.count>MAX_SEGMENTS)return false;
 Integral r{};
 for(U i=0ULL;i<MAX_SEGMENTS;++i){
  const auto& s=t.segments[i];
  if(i>=t.count){if(s.milliwatts||s.milliseconds||s.source)return false;continue;}
  if(!s.source||s.milliwatts<-MAX_MW||s.milliwatts>MAX_MW||
     s.milliseconds<1LL||s.milliseconds>MAX_MS)return false;
  if(s.milliseconds>MAX_MS-r.milliseconds)return false;
  r.milliseconds+=s.milliseconds;
  // Bounds: sum |energy| <= 10^7 * 10^6 = 10^13 uJ.
  r.microjoules+=s.milliwatts*s.milliseconds;
 }
 if(r.microjoules<-MAX_UJ||r.microjoules>MAX_UJ)return false;
 out=r;return true;
}
constexpr bool same(B::Ratio a,B::Ratio b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(const B::Temperance& a,const B::Temperance& b) noexcept {
 return same(a.kelvin,b.kelvin)&&same(a.celsius,b.celsius)&&same(a.fahrenheit,b.fahrenheit);
}
constexpr bool same(B::Revorie a,B::Revorie b) noexcept {
 return a.delta_mk==b.delta_mk&&a.available==b.available&&a.from_cycle==b.from_cycle&&
  a.to_cycle==b.to_cycle&&a.next_opening_mk==b.next_opening_mk;
}
// Source-bound consistency, not authentication: coherent edits to all inputs
// cannot be detected without independently retained originals.
constexpr bool verify_record(const B::Record& r) noexcept {
 B::Record check{};
 return r.valid&&B::make(r.source,check)&&same(r.opening,check.opening)&&
  same(r.closing,check.closing)&&same(r.revorie,check.revorie)&&
  B::A::verify(r.source.end,r.source.config,r.calendar)==B::A::STATUS::EXACT&&
  B::G::verify(r.source.end,r.source.epoch,r.civil)==B::A::STATUS::EXACT;
}
constexpr bool prepare(const B::Input& in,const Trace& t,B::Input& out) noexcept {
 Integral q{};W elapsed=0LL;
 if(!B::valid(in.arc)||!duration(in.begin,in.end,elapsed)||
  !integrate(t,q)||q.milliseconds!=elapsed)return false;
 if(in.arc.present&&(in.arc.microjoules!=q.microjoules||in.arc.source!=t.source))return false;
 B::Input candidate=in;candidate.arc={true,q.microjoules,t.source};
 B::Record r{};if(!B::make(candidate,r))return false;
 out=candidate;return true;
}
struct Journal { B::Journal thermal{}; Trace traces[B::CAPACITY]{}; };
constexpr bool verify(const Journal& j) noexcept {
 if(j.thermal.count>B::CAPACITY)return false;
 B::Journal replay{};
 for(U i=0ULL;i<j.thermal.count;++i){
  const auto& r=j.thermal.records[i];B::Input candidate{};
  if(!r.source.arc.present||!verify_record(r)||!prepare(r.source,j.traces[i],candidate)||
    !B::append(replay,candidate))return false;
 }
 return true;
}
constexpr bool append(Journal& j,const B::Input& in,const Trace& t) noexcept {
 if(j.thermal.count>=B::CAPACITY||!verify(j))return false;
 B::Input candidate{};
 if(!prepare(in,t,candidate))return false;
 const U slot=j.thermal.count;
 if(!B::append(j.thermal,candidate))return false;
 j.traces[slot]=t;return true;
}
// THETA is canonical signed rational mA, even when the display is in A.
enum class CurrentUnit:W { milliamp=1LL,amp=2LL };
struct CurrentView { B::E::Observation source{}; B::E::Ratio displayed{}; CurrentUnit unit{}; };
constexpr bool theta_view(const B::E::Observation& o,CurrentView& out) noexcept {
 if(!o.present||o.cycle<1LL||o.cycle>B::E::MAX_CYCLE||
    !B::E::observation_valid(o,o.cycle))return false;
 const W n=o.milliamp.n,d=o.milliamp.d;
 const bool amps=n>4000LL*d||n<-4000LL*d;
 out={o,{n,amps?1000LL*d:d},amps?CurrentUnit::amp:CurrentUnit::milliamp};
 return true;
}
// TERSILE DISTANCE design-target rounding only; never an advertised rating.
struct Tersile { W actual_mw{},target_mw{},residual_mw{}; };
constexpr bool tersile(W mw,Tersile& out) noexcept {
 if(mw<0LL||mw>MAX_MW)return false;
 constexpr W quantum=100000LL;
 const W target=(mw/quantum+(mw%quantum!=0LL?1LL:0LL))*quantum;
 out={mw,target,target-mw};return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_QUALIFIED=false,
 DURABLE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
