/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../CALANDER.hpp"
#include "BIOFIZZ_OMEGA_THETA_ALONZ_CYCLE_R02.hpp"
namespace SWE::BIOFIZZ::TEMPERATURE_REVORIE_CALANDER_R01 {
namespace A=::GLONASS::CALANDER;
namespace X=A::X;
namespace G=A::G;
namespace E=OMEGA_THETA_ALONZ_CYCLE_R02;
using W=long long;
using U=A::U;
static_assert(sizeof(W)==8&&sizeof(U)==8);
inline constexpr W MAX_MK=10000000LL;
inline constexpr U CAPACITY=8ULL,NOTE_BYTES=128ULL,MAX_CYCLE=1000000000ULL;
enum class Dial:W { kelvin=1LL,fahrenheit=2LL,celsius=3LL,revorie=4LL,calander=5LL };
constexpr Dial successor(Dial d) noexcept {
 switch(d){
 case Dial::kelvin:return Dial::fahrenheit;
 case Dial::fahrenheit:return Dial::celsius;
 case Dial::celsius:return Dial::revorie;
 case Dial::revorie:return Dial::kelvin;
 default:return Dial{};
 }
}
constexpr Dial predecessor(Dial d) noexcept {
 switch(d){
 case Dial::kelvin:return Dial::revorie;
 case Dial::fahrenheit:return Dial::kelvin;
 case Dial::celsius:return Dial::fahrenheit;
 case Dial::revorie:return Dial::celsius;
 default:return Dial{};
 }
}
struct Ratio { W n{},d{}; };
struct Temperance { Ratio kelvin{},celsius{},fahrenheit{}; };
constexpr bool convert(W mk,Temperance& out) noexcept {
 if(mk<0LL||mk>MAX_MK)return false;
 const W c=mk-273150LL;
 out={{mk,1000LL},{c,1000LL},{9LL*c+160000LL,5000LL}};
 return true;
}
struct Note { U length{}; unsigned char bytes[NOTE_BYTES]{}; };
constexpr bool valid(const Note& n) noexcept {
 if(n.length>NOTE_BYTES)return false;
 for(U i=n.length;i<NOTE_BYTES;++i)if(n.bytes[i])return false;
 return true;
}
// ARC is an externally supplied signed energy witness, not a temperature dial.
struct Arc { bool present{}; W microjoules{}; U source{}; };
constexpr bool valid(Arc a) noexcept {
 return a.present?a.source!=0ULL&&a.microjoules>=-1000000000000LL&&
  a.microjoules<=1000000000000LL:!a.source&&!a.microjoules;
}
struct Input {
 U cycle{}; W opening_mk{},closing_mk{};
 X::RECORD begin{},end{}; A::CONFIG config{}; G::EPOCH epoch{};
 Arc arc{}; Note note{};
};
struct Revorie {
 W delta_mk{}; bool available{};
 U from_cycle{},to_cycle{}; W next_opening_mk{};
};
struct Record {
 Input source{}; Temperance opening{},closing{};
 A::VIEW calendar{}; G::VIEW civil{};
 Revorie revorie{};
 bool valid{};
};
constexpr bool same_stamp(const X::RECORD& a,const X::RECORD& b) noexcept {
 return a.present&&b.present&&X::same(a.identity,b.identity)&&
  X::same(a.basis,b.basis)&&X::same(a.elapsed,b.elapsed);
}
constexpr bool same_config(A::CONFIG a,A::CONFIG b) noexcept {
 return a.source==b.source&&a.revision==b.revision&&a.protocol==b.protocol&&a.yurgul_span==b.yurgul_span;
}
constexpr bool make(const Input& in,Record& out) noexcept {
 if(in.cycle<1ULL||in.cycle>MAX_CYCLE||!valid(in.note)||!valid(in.arc)||
  in.begin.identity.role!=X::ROLE::OBSERVATION||in.end.identity.role!=X::ROLE::OBSERVATION||
  X::same(in.begin.identity,in.end.identity))return false;
 int order=0;
 if(X::compare(in.begin,in.end,order)!=A::STATUS::EXACT||order>=0)return false;
 Record r{};
 if(!convert(in.opening_mk,r.opening)||!convert(in.closing_mk,r.closing))return false;
 if(A::project(in.end,in.config,r.calendar)!=A::STATUS::EXACT||
  A::verify(in.end,in.config,r.calendar)!=A::STATUS::EXACT||
  G::project(in.end,in.epoch,r.civil)!=A::STATUS::EXACT||
  G::verify(in.end,in.epoch,r.civil)!=A::STATUS::EXACT)return false;
 r.source=in;r.revorie.delta_mk=in.closing_mk-in.opening_mk;
 if(in.cycle<MAX_CYCLE){
  r.revorie.available=true;r.revorie.from_cycle=in.cycle;
  r.revorie.to_cycle=in.cycle+1ULL;r.revorie.next_opening_mk=in.closing_mk;
 }
 r.valid=true;out=r;return true;
}
// Volatile bounded append only; no durable, concurrent or authenticated custody.
struct Journal { U count{}; Record records[CAPACITY]{}; };
constexpr bool append(Journal& j,const Input& in) noexcept {
 if(j.count>=CAPACITY)return false;
 Record r{};if(!make(in,r))return false;
 if(j.count){
  const auto& prev=j.records[j.count-1ULL];
  if(!prev.valid||!prev.revorie.available||prev.revorie.to_cycle!=in.cycle||
   prev.revorie.next_opening_mk!=in.opening_mk||
   !same_stamp(prev.source.end,in.begin)||!same_config(prev.source.config,in.config)||
   !G::same(prev.source.epoch,in.epoch))return false;
 }
 // Reject a reused closing observation identity within this journal.
 for(U i=0ULL;i<j.count;++i)
  if(X::same(j.records[i].source.end.identity,in.end.identity)||
   X::same(j.records[i].source.begin.identity,in.end.identity))return false;
 j.records[j.count]=r;++j.count;return true;
}
// Explicit optional link to the existing current candidate; no automatic feedback.
constexpr bool current_revorie(const Record& thermal,const E::Input& electrical,E::Carry& out) noexcept {
 if(!thermal.valid||!thermal.revorie.available||electrical.cycle<1LL||
  static_cast<U>(electrical.cycle)!=thermal.source.cycle)return false;
 E::Cycle e{};
 if(!E::evaluate(electrical,e)||!e.next.available||
  static_cast<U>(e.next.to_cycle)!=thermal.revorie.to_cycle)return false;
 out=e.next;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_QUALIFIED=false,
 DURABLE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
