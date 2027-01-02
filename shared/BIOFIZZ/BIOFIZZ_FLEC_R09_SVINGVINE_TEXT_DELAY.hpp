/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_MILDRID.hpp"
// New narrow candidate, not recovered HYPERNIA or VectorLonga.
namespace GLONASS::BIOFIZZ::FLEC_R09::SVINGVINE_TEXT {
namespace M=FLEC_R09::MILDRID;namespace A=M::A;namespace H=A::H;
using A::U;
inline constexpr unsigned MAX_TEXT=62;
struct IDS {U lane{},from{},to{};};
// Exact ASCII decimal lane:source:destination; no leading zeros, no whitespace.
// Caller supplies accessible extent; no terminator scan or allocation.
constexpr bool parse(const char* s,unsigned length,IDS& out) noexcept {
 if(!s||length<5||length>MAX_TEXT)return false;
 U v[3]{};unsigned field=0,digits=0;
 for(unsigned i=0;i<length;++i){
  const char c=s[i];
  if(c==':'){if(!digits||field>=2)return false;++field;digits=0;continue;}
  if(c<'0'||c>'9'||(!digits&&c=='0')||digits>=20)return false;
  const U d=U(c-'0');if(v[field]>(H::MAX-d)/10)return false;
  v[field]=v[field]*10+d;++digits;
 }
 if(field!=2||!digits)return false;
 out={v[0],v[1],v[2]};return true;
}
constexpr bool match(const A::MODEL& m,unsigned i,const char* s,unsigned length) noexcept {
 IDS id{};return i<A::COUNT&&A::valid(m)&&parse(s,length,id)&&
 id.lane==m.lane[i].identity&&id.from==m.lane[i].from&&id.to==m.lane[i].to;
}
constexpr bool fixture() noexcept {
 const auto m=A::fixture_model();IDS id{};
 return match(m,0,"201:100:101",11)&&!match(m,1,"201:100:101",11)&&
 !parse("01:2:3",6,id)&&!parse("1:2:3:",6,id)&&!parse("1:2:0",5,id)&&
 !parse("18446744073709551616:2:3",24,id)&&
 parse("18446744073709551615:2:3",24,id)&&id.lane==H::MAX;
}
static_assert(fixture());
}
namespace GLONASS::BIOFIZZ::FLEC_R09::FRACTIONAL_DELAY_CANDIDATE {
namespace M=FLEC_R09::MILDRID;namespace A=M::A;namespace E=A::E;
using A::L;using A::U;
inline constexpr L DEN=1000000000LL;
struct SAMPLE {U index{};L pcm{};};
struct WITNESS {U output_index{},fraction{};SAMPLE current{},previous{};L numerator{},rounded{};};
constexpr bool pcm(L x) noexcept {return x>=-32768&&x<=32767;}
// Signed nearest integer, ties to odd. Domain bounded by PCM16 * DEN.
constexpr L quantize(L n) noexcept {
 const L q=n/DEN,r=n%DEN,a=r<0?-r:r;
 return a>DEN/2||(a==DEN/2&&q%2==0)?q+(n<0?-1:1):q;
}
// y[n]=(1-f)*x[n-k]+f*x[n-k-1]. Not ideal bandlimited delay or target phase correction.
constexpr bool sample(const A::MODEL& model,unsigned head,unsigned rate,SAMPLE current,SAMPLE previous,WITNESS& out) noexcept {
 if(head>=A::COUNT||!A::valid(model)||!M::E::confirmed(model.fusion)||
 !current.index||previous.index!=current.index-1||!pcm(current.pcm)||!pcm(previous.pcm))return false;
 E::CLOCK c{};if(!E::clock(static_cast<E::STYLE>(head),rate,current.index,c))return false;
 const L f=static_cast<L>(c.fraction),n=(DEN-f)*current.pcm+f*previous.pcm;
 const L rounded=quantize(n);if(!pcm(rounded))return false;
 out={c.scheduled_floor,c.fraction,current,previous,n,rounded};return true;
}
constexpr bool fixture() noexcept {
 A::MODEL m{};WITNESS w{};
 if(!M::select(A::fixture_model(),m)||!sample(m,0,96000,{48000,19616},{47999,0},w)||
 w.output_index!=49218||w.fraction!=432000000||w.numerator!=11141888000000LL||w.rounded!=11142)return false;
 if(!sample(m,0,96000,{48000,19616},{47999,19616},w)||w.rounded!=19616)return false;
 return quantize(DEN/2)==1&&quantize(-DEN/2)==-1&&quantize(3*DEN/2)==1&&
 !sample(m,0,96000,{48000,0},{47998,0},w)&&
 !sample(A::fixture_model(),0,96000,{48000,0},{47999,0},w);
}
static_assert(fixture());
static_assert(sizeof(WITNESS)<4096);
} // Separate bounded candidate. Native NOT_TESTED; RELEASE HOLD inherited.
