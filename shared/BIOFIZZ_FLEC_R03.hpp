/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R02.hpp"
// Typed single ordered PPQN timeline, not a MIDI file parser or synthesizer.
namespace GLONASS::BIOFIZZ::FLEC_R03 {
namespace B=FLEC_R01;
using B::U;using B::CUSTODY;using B::MODE;
inline constexpr unsigned CAP=32,MAX_TICK=1000000,MAX_TEMPO=16777215,DEFAULT_TEMPO=500000;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,CRE_QUALIFIED=false;
static_assert(U(MAX_TICK)*MAX_TEMPO*FLEC_R02::MAX_RATE < (U(1)<<62));
enum class KIND:unsigned {EMPTY,TEMPO,NOTE_ON,NOTE_OFF,PROGRAM,CONTROL};
struct EVENT {unsigned tick{};KIND kind{};unsigned channel{},a{},b{};};
constexpr bool same(EVENT a,EVENT b) noexcept {
 return a.tick==b.tick&&a.kind==b.kind&&a.channel==b.channel&&a.a==b.a&&a.b==b.b;
}
constexpr bool valid(EVENT e) noexcept {
 if(e.tick>MAX_TICK||e.channel>15)return false;
 switch(e.kind){
 case KIND::TEMPO:return e.channel==0&&e.a>=1&&e.a<=MAX_TEMPO&&e.b==0;
 case KIND::NOTE_ON:return e.a<=127&&e.b>=1&&e.b<=127;
 case KIND::NOTE_OFF:case KIND::CONTROL:return e.a<=127&&e.b<=127;
 case KIND::PROGRAM:return e.a<=127&&e.b==0;
 default:return false;
 }
}
// Separate identity for raw source, event stream, bank, rendering profile and clock.
// IDs are caller claims, not authenticated hashes or actual sample content.
struct PROFILE {CUSTODY A{};U raw_id{},bank_id{},bank_revision{},render_profile{},clock_id{},first_sample{};unsigned ppqn{},rate{};};
constexpr bool valid(PROFILE p) noexcept {
 return B::valid(p.A)&&p.raw_id&&p.raw_id!=p.A.source&&p.bank_id&&p.bank_revision&&p.render_profile&&p.clock_id&&
 p.ppqn>=1&&p.ppqn<=32767&&p.rate>=1&&p.rate<=FLEC_R02::MAX_RATE;
}
constexpr bool same(PROFILE a,PROFILE b) noexcept {
 return B::same(a.A,b.A)&&a.raw_id==b.raw_id&&a.bank_id==b.bank_id&&a.bank_revision==b.bank_revision&&
 a.render_profile==b.render_profile&&a.clock_id==b.clock_id&&a.first_sample==b.first_sample&&a.ppqn==b.ppqn&&a.rate==b.rate;
}
struct SOURCE {PROFILE profile{};unsigned count{};EVENT event[CAP]{};};
constexpr bool valid(const SOURCE& s) noexcept {
 if(!valid(s.profile)||!s.count||s.count>CAP)return false;
 for(unsigned i=0;i<CAP;++i){
  if(i>=s.count){if(!same(s.event[i],EVENT{}))return false;continue;}
  if(!valid(s.event[i])||(i&&s.event[i].tick<s.event[i-1].tick))return false;
 }
 return true;
}
enum class ROUND:unsigned {EXACT,DOWN,UP,TIE_DOWN_ODD,TIE_UP_ODD};
struct TIME {U numerator{},denominator{},sample{},remainder{};ROUND branch{};};
constexpr bool same(TIME a,TIME b) noexcept {
 return a.numerator==b.numerator&&a.denominator==b.denominator&&a.sample==b.sample&&a.remainder==b.remainder&&a.branch==b.branch;
}
// Nearest integer, ties to odd. Remainder is relative to floor, not rounded sample.
// Absolute origin added after relative rounding; parity refers to relative sample.
constexpr bool quantize(U n,U d,U origin,TIME& out) noexcept {
 if(!d)return false;
 U q=n/d;const U r=n%d;
 ROUND branch=ROUND::EXACT;
 if(r){
  if(r<d-r)branch=ROUND::DOWN;
  else if(r>d-r)branch=ROUND::UP;
  else branch=(q&1u)?ROUND::TIE_DOWN_ODD:ROUND::TIE_UP_ODD;
  if(branch==ROUND::UP||branch==ROUND::TIE_UP_ODD){if(q==~U(0))return false;++q;}
 }
 if(origin>~U(0)-q)return false;
 out={n,d,origin+q,r,branch};return true;
}
struct CELL {EVENT event{};TIME time{};unsigned tempo_before{},tempo_after{};};
struct LEDGER {PROFILE profile{};unsigned count{};CELL cell[CAP]{};};
constexpr bool same(const LEDGER& a,const LEDGER& b) noexcept {
 if(!same(a.profile,b.profile)||a.count!=b.count||a.count>CAP)return false;
 for(unsigned i=0;i<CAP;++i){
  const CELL& x=a.cell[i];const CELL& y=b.cell[i];
  if(!same(x.event,y.event)||!same(x.time,y.time)||x.tempo_before!=y.tempo_before||x.tempo_after!=y.tempo_after)return false;
 }
 return true;
}
constexpr bool analyze(MODE mode,const SOURCE& s,LEDGER& out) noexcept {
 if(!valid(s)||unsigned(mode)>1)return false;
 LEDGER t{};t.profile=s.profile;t.count=s.count;
 U weighted=0;unsigned prev=0,tempo=DEFAULT_TEMPO;
 const U den=U(s.profile.ppqn)*1000000;
 for(unsigned i=0;i<s.count;++i){
  const EVENT e=s.event[i];
  if(mode==MODE::VAMPIRE){
   weighted+=U(e.tick-prev)*tempo;
  }else{
   // Independent per-event prefix sum over tempo boundaries only.
   // Parallel-eligible; no threads are started by this lab.
   weighted=0;prev=0;tempo=DEFAULT_TEMPO;
   for(unsigned j=0;j<i;++j)if(s.event[j].kind==KIND::TEMPO){
    const EVENT p=s.event[j];weighted+=U(p.tick-prev)*tempo;prev=p.tick;tempo=p.a;
   }
   weighted+=U(e.tick-prev)*tempo;
  }
  CELL& c=t.cell[i];c.event=e;c.tempo_before=tempo;
  if(!quantize(weighted*s.profile.rate,den,s.profile.first_sample,c.time))return false;
  if(e.kind==KIND::TEMPO)tempo=e.a;
  c.tempo_after=tempo;prev=e.tick;
 }
 out=t;return true;
}
constexpr bool pipi(const SOURCE& expected,const LEDGER& observed) noexcept {
 LEDGER g{},v{};
 return analyze(MODE::GOLDEN,expected,g)&&analyze(MODE::VAMPIRE,expected,v)&&same(g,v)&&same(g,observed);
}
// This is a model parameter, not a conversion of the historical 220 km witness.
struct RC {U resistance_ohm{},capacitance_pF{};};
constexpr bool tau_ps(RC a,U& out) noexcept {
 if(!a.resistance_ohm||!a.capacitance_pF||a.resistance_ohm>1000000000||a.capacitance_pF>1000000000)return false;
 out=a.resistance_ohm*a.capacitance_pF;return true;
}
constexpr bool fixture() noexcept {
 SOURCE s{};s.profile={{1,2,3,4,5},6,7,8,9,10,0,480,48000};s.count=5;
 s.event[0]={0,KIND::NOTE_ON,0,60,90};
 s.event[1]={480,KIND::TEMPO,0,250000,0};
 s.event[2]={480,KIND::CONTROL,0,7,100};
 s.event[3]={960,KIND::NOTE_OFF,0,60,0};
 s.event[4]={1440,KIND::PROGRAM,0,4,0};
 LEDGER t{};TIME x{};U tau=0;
 return analyze(MODE::GOLDEN,s,t)&&pipi(s,t)&&t.cell[1].time.sample==24000&&
 t.cell[2].time.sample==24000&&t.cell[2].tempo_before==250000&&
 t.cell[3].time.sample==36000&&t.cell[4].time.sample==48000&&
 quantize(1,2,0,x)&&x.sample==1&&x.branch==ROUND::TIE_UP_ODD&&
 quantize(3,2,0,x)&&x.sample==1&&x.branch==ROUND::TIE_DOWN_ODD&&
 tau_ps({220000,1000},tau)&&tau==220000000;
}
static_assert(fixture());
static_assert(sizeof(SOURCE)<4096&&sizeof(LEDGER)<4096);
} // GLONASS::BIOFIZZ::FLEC_R03
