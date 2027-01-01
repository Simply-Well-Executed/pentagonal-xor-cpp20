/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_QUASTAR_ARCTANGENTAL_COREAO_R03.hpp"
namespace SWE::BIOFIZZ::QUASTAR_TONAR_HEXIBITE_R01 {
namespace C=QUASTAR_ARCTANGENTAL_COREAO_R03;
namespace R=C::R;namespace A=C::A;namespace P=C::P;
using W=C::W;using U=C::U;using Ratio=C::Ratio;
static_assert(sizeof(W)==8&&sizeof(U)==8);
enum class Wireless:U { n=1ULL,g=2ULL,b=3ULL,a=4ULL,ac=5ULL };
inline constexpr Ratio ACCELERATED{4444LL,25LL};
constexpr bool coefficient(Wireless w,Ratio& out) noexcept {
 switch(w){
 case Wireless::n:out=C::HISTORICAL_COEFFICIENT;return true;
 case Wireless::g:out=C::SWEETSPOT;return true;
 case Wireless::b:out=ACCELERATED;return true;
 default:return false;
 }
}
struct PhaseRoute {Wireless from{},to{},derived{};bool numeric_defined{};};
constexpr bool keysvinline(Wireless from,Wireless to,PhaseRoute& out) noexcept {
 if(from!=Wireless::n||(to!=Wireless::g&&to!=Wireless::b))return false;
 out={from,to,to==Wireless::g?Wireless::a:Wireless::ac,false};return true;
}
struct PowerToken {U base{},exponent{};};
struct Tandem {U operand{},sum{},product{},xor_value{};PowerToken mathematical_power{};};
constexpr Tandem tandem() noexcept {
 constexpr U n=4444ULL;
 return {n,n+n,n*n,n^n,{n,n}};
}
inline constexpr char TONAR_SHAPE[]="PAPERCLIP";
inline constexpr char TONAR_OPERATOR[]="Arcing Tangent + Cosine";
inline constexpr char PHASE_OPERATOR[]="PHASE-SHIFT-KEYSVINLINE";
inline constexpr U RIBOSOME_HISTORICAL_DIMENSIONS=99ULL; // source reference, not RF gain
// CREST diameter is a separate magnitude from conventional radius/amplitude.
constexpr bool crest(W radius,W& diameter) noexcept {
 if(radius<0LL||radius>4611686018427387903LL)return false;
 diameter=2LL*radius;return true;
}
// Provisional HEXABET: one abstract hexadecimal symbol per HEXIBITE token.
// No bit width, byte packing, RF keying or arbitrary string conversion.
inline constexpr U CAPACITY=32ULL;
struct Code {U length{},pattern{};}; // MSB-first, dot=0, dash=1, length retained
inline constexpr Code HEXABET[16]={{5ULL,31ULL},{5ULL,15ULL},{5ULL,7ULL},{5ULL,3ULL},{5ULL,1ULL},{5ULL,0ULL},{5ULL,16ULL},{5ULL,24ULL},{5ULL,28ULL},{5ULL,30ULL},{2ULL,1ULL},{4ULL,8ULL},{4ULL,10ULL},{3ULL,4ULL},{1ULL,0ULL},{4ULL,2ULL}};
struct Payload {U source{},cycle{},count{};U symbols[CAPACITY]{};};
struct Word {U count{};U duration[5]{};};
struct Frame {U source{},cycle{},count{},total_units{};Word words[CAPACITY]{};};
constexpr bool valid(const Payload& p) noexcept {
 if(!p.source||!p.cycle||!p.count||p.count>CAPACITY)return false;
 for(U i=0ULL;i<CAPACITY;++i)
  if(i<p.count?p.symbols[i]>15ULL:p.symbols[i]!=0ULL)return false;
 return true;
}
constexpr Word word(U s) noexcept {
 Word w{};if(s>15ULL)return w;
 const auto c=HEXABET[s];w.count=c.length;
 for(U i=0ULL;i<c.length;++i)
  w.duration[i]=((c.pattern>>(c.length-1ULL-i))&1ULL)?3ULL:1ULL;
 return w;
}
constexpr bool same(const Word& a,const Word& b) noexcept {
 if(a.count!=b.count)return false;
 for(U i=0ULL;i<5ULL;++i)if(a.duration[i]!=b.duration[i])return false;
 return true;
}
constexpr bool encode(const Payload& p,Frame& out) noexcept {
 if(!valid(p))return false;
 Frame f{};f.source=p.source;f.cycle=p.cycle;f.count=p.count;
 // Gap within symbol 1 unit; between symbols 3; no trailing silence.
 for(U i=0ULL;i<p.count;++i){
  auto& w=f.words[i];w=word(p.symbols[i]);
  if(i)f.total_units+=3ULL;
  f.total_units+=w.count-1ULL;
  for(U k=0ULL;k<w.count;++k)f.total_units+=w.duration[k];
 }
 out=f;return true;
}
constexpr bool decode(const Frame& f,Payload& out) noexcept {
 if(!f.source||!f.cycle||!f.count||f.count>CAPACITY)return false;
 Payload p{};p.source=f.source;p.cycle=f.cycle;p.count=f.count;
 for(U i=0ULL;i<CAPACITY;++i){
  if(i>=f.count){if(!same(f.words[i],Word{}))return false;continue;}
  bool found=false;
  for(U s=0ULL;s<16ULL;++s)if(same(f.words[i],word(s))){p.symbols[i]=s;found=true;break;}
  if(!found)return false;
 }
 Frame check{};
 if(!encode(p,check)||check.total_units!=f.total_units)return false;
 out=p;return true;
}
// MgO is a candidate material label, not a measured truth-table device.
enum class Logic:U { unknown=0ULL,zero=1ULL,one=2ULL };
struct LogicPair {U cycle{},input_source{},output_source{};Logic input{},output{};};
enum class LogicResult:U { unknown=0ULL,matching=1ULL,different=2ULL };
constexpr bool bridge(const LogicPair& p,LogicResult& out) noexcept {
 if(!p.cycle||!p.input_source||!p.output_source||p.input_source==p.output_source||
  U(p.input)>2ULL||U(p.output)>2ULL)return false;
 out=p.input==Logic::unknown||p.output==Logic::unknown?LogicResult::unknown:
  p.input==p.output?LogicResult::matching:LogicResult::different;
 return true;
}
// Separate RF energy ledger, never feed powered output into passive R01.
enum class Mode:U { passive=1ULL,powered=2ULL };
enum class Supply:U { none=1ULL,battery_dc=2ULL,arcing_delta_ac=3ULL,battery_converted_ac=4ULL };
enum class Ground:U { unknown=0ULL,bonding_reported=1ULL,isolation_reported=2ULL };
enum class ESD:U { unknown=0ULL,none_reported=1ULL,event_reported=2ULL };
enum class Disposition:U { review=1ULL,hold=2ULL,stop=3ULL };
struct RFInput {
 U cycle{},protocol{},ground_source{},esd_source{};Mode mode{};Supply supply{};
 Ground ground{};ESD esd{};
 R::Energy incident{},auxiliary{},output{},other_outgoing{},heat{},stored_increase{};
};
struct RFReport {
 RFInput source{};W total_input_uj{},unaccounted_uj{};
 Ratio output_over_signal{};bool ratio_available{},balances{},ac_declared{};
 Disposition disposition{Disposition::hold};
};
constexpr bool rf(const RFInput& in,RFReport& out) noexcept {
 if(!in.cycle||!in.protocol||U(in.ground)>2ULL||U(in.esd)>2ULL||
  (in.ground==Ground::unknown?in.ground_source!=0ULL:!in.ground_source)||
  (in.esd==ESD::unknown?in.esd_source!=0ULL:!in.esd_source))return false;
 const R::Energy terms[6]={in.incident,in.auxiliary,in.output,in.other_outgoing,in.heat,in.stored_increase};
 for(U i=0ULL;i<6ULL;++i){
  if(!R::valid(terms[i]))return false;
  for(U j=0ULL;j<i;++j)if(terms[i].source==terms[j].source)return false;
  if(terms[i].source==in.ground_source||terms[i].source==in.esd_source)return false;
 }
 if(in.ground_source&&in.ground_source==in.esd_source)return false;
 if(in.mode==Mode::passive){
  if(in.supply!=Supply::none||in.auxiliary.microjoules!=0LL)return false;
 }else if(in.mode==Mode::powered){
  if(U(in.supply)<2ULL||U(in.supply)>4ULL||in.auxiliary.microjoules<=0LL)return false;
 }else return false;
 RFReport r{};r.source=in;r.total_input_uj=in.incident.microjoules+in.auxiliary.microjoules;
 if(!r.total_input_uj)return false;
 r.unaccounted_uj=r.total_input_uj-in.output.microjoules-in.other_outgoing.microjoules-
  in.heat.microjoules-in.stored_increase.microjoules;
 r.balances=r.unaccounted_uj==0LL;
 if(in.incident.microjoules){r.ratio_available=true;r.output_over_signal={in.output.microjoules,in.incident.microjoules};}
 r.ac_declared=in.supply==Supply::arcing_delta_ac||in.supply==Supply::battery_converted_ac;
 r.disposition=in.esd==ESD::event_reported?Disposition::stop:
  !r.balances||in.ground!=Ground::bonding_reported||in.esd==ESD::unknown?Disposition::hold:Disposition::review;
 out=r;return true;
}
struct Request {
 Payload payload{};Wireless from{},to{};LogicPair logic{};RFInput energy{};
};
struct Witness {Request source{};Frame morse{};PhaseRoute route{};Tandem arithmetic{};LogicResult logic{};RFReport energy{};};
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 Witness w{};
 if(in.payload.cycle!=in.logic.cycle||in.payload.cycle!=in.energy.cycle||
  !encode(in.payload,w.morse)||!keysvinline(in.from,in.to,w.route)||
  !bridge(in.logic,w.logic)||!rf(in.energy,w.energy))return false;
 w.arithmetic=tandem();w.source=in;out=w;return true;
}
struct Assembly {C::Assembly prior{};Witness tonar{};};
constexpr bool bind(const A::Journal& journal,const R::E::Request& req,const P::Window& window,
 const R::ObjectInput& material,C::Grade grade,C::Scale scale,const Request& in,Assembly& out) noexcept {
 Assembly a{};
 if(in.payload.cycle!=material.cycle||!C::bind(journal,req,window,material,grade,scale,a.prior)||
  !evaluate(in,a.tonar))return false;
 // Independent ledgers on same declared cycle, never sum them or clear prior STOP/HOLD.
 out=a;return true;
}
inline constexpr bool HEXIBITE_WIDTH_DEFINED=false,KEYSVINLINE_NUMERIC_DEFINED=false,
 TONAR_NUMERIC_DEFINED=false,MGO_PHYSICALLY_VERIFIED=false,RIBOSOME_RF_GAIN_VERIFIED=false,
 RF_RANGE_QUALIFIED=false,NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
