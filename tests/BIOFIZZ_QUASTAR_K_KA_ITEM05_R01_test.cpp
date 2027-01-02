/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
namespace T=M::T;
using U=M::U;using W=M::W;using O=M::Operation;using F=M::Wireless;
static_assert(sizeof(U)==8&&sizeof(W)==8);
static_assert(U(O::passive_k)==1ULL&&U(O::beacon_ka)==2ULL);
static_assert(U(F::n)==1ULL&&U(F::g)==2ULL&&U(F::b)==3ULL&&
 U(F::a)==4ULL&&U(F::ac)==5ULL);
constexpr U HI=1ULL<<63ULL,MAX=~0ULL;
constexpr U modes[6]={0ULL,1ULL,2ULL,3ULL,HI,MAX};
constexpr U tokens[9]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,HI,MAX};
struct Row {O mode;F from,to;M::Route expected;};
constexpr Row rows[3]={
 {O::passive_k,F{},F{},{O::passive_k,{},false,false}},
 {O::beacon_ka,F::n,F::g,{O::beacon_ka,{F::n,F::g,F::a,false},true,true}},
 {O::beacon_ka,F::n,F::b,{O::beacon_ka,{F::n,F::b,F::ac,false},true,true}}
};
constexpr M::Route seeds[4]={
 {},rows[0].expected,rows[2].expected,
 {static_cast<O>(MAX),{static_cast<F>(HI),F::a,F::b,true},false,true}
};
constexpr bool same(const M::Route& a,const M::Route& b) noexcept {
 return a.mode==b.mode&&a.phase.from==b.phase.from&&a.phase.to==b.phase.to&&
 a.phase.derived==b.phase.derived&&a.phase.numeric_defined==b.phase.numeric_defined&&
 a.has_phase==b.has_phase&&a.intentional_tx_model==b.intentional_tx_model;
}
constexpr U expected_row(O mode,F from,F to) noexcept {
 for(U i=0ULL;i<3ULL;++i)
  if(rows[i].mode==mode&&rows[i].from==from&&rows[i].to==to)return i;
 return 3ULL;
}
constexpr bool route_matrix(U m) noexcept {
 if(m>=6ULL)return false;
 for(U f:tokens)for(U t:tokens)for(const auto& seed:seeds){
  const O mode=static_cast<O>(modes[m]);
  const F from=static_cast<F>(f),to=static_cast<F>(t);
  const U i=expected_row(mode,from,to);
  auto out=seed;
  if(M::route(mode,from,to,out)!=(i<3ULL))return false;
  if(!same(out,i<3ULL?rows[i].expected:seed))return false;
 }
 return true;
}
// The synthetic fixture retains the established R02 hop and frame domain.
// Power mode and operation mode are independent axes in this LAB.
constexpr M::Request fixture(const Row& r,bool powered) noexcept {
 M::Request in{};
 in.operation=r.mode;in.from=r.from;in.to=r.to;in.prime_magnitude=23LL;
 in.poles[0]=M::Pole::north;in.poles[1]=M::Pole::east;in.poles[2]=M::Pole::south;
 in.hop={2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 auto& rx=in.reception;
 rx.cycle=2ULL;rx.source=34ULL;rx.reference_source=35ULL;rx.integrity_source=36ULL;
 rx.reference=M::Reference::ground;rx.integrity=M::Integrity::declared_valid;
 rx.tolerance=2LL;
 rx.levels={2ULL,37ULL,38ULL,39ULL,{60LL,40ULL},{30LL,41ULL},
  {10LL,42ULL},{5LL,43ULL},true,{5LL,1LL}};
 // Literal A,F Morse words: dot dash; dot dot dash dot. Total 17 units.
 rx.frame.source=44ULL;rx.frame.cycle=2ULL;rx.frame.count=2ULL;rx.frame.total_units=17ULL;
 rx.frame.words[0]={2ULL,{1ULL,3ULL}};
 rx.frame.words[1]={4ULL,{1ULL,1ULL,3ULL,1ULL}};
 in.energy={2ULL,3ULL,4ULL,5ULL,powered?T::Mode::powered:T::Mode::passive,
  powered?T::Supply::battery_dc:T::Supply::none,T::Ground::bonding_reported,
  T::ESD::none_reported,{1000LL,10ULL},{powered?300LL:0LL,11ULL},
  {powered?1100LL:800LL,12ULL},{50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
 return in;
}
constexpr void rx_case(M::Request& in,U c) noexcept {
 switch(c){
 case 1ULL:in.reception.residual=-1LL;break;
 case 2ULL:in.reception.residual=3LL;break;
 case 3ULL:in.reception.levels.threshold={6LL,1LL};break;
 case 4ULL:in.reception.reference=M::Reference::stumping;break;
 case 5ULL:in.reception.integrity=M::Integrity::invalid;break;
 case 6ULL:in.reception.frame.total_units+=1ULL;break;
 default:break;
 }
}
constexpr bool evaluation_matrix(U i) noexcept {
 if(i>=3ULL)return false;
 for(U p=0ULL;p<2ULL;++p)for(U e=0ULL;e<3ULL;++e)for(U c=0ULL;c<7ULL;++c){
  auto in=fixture(rows[i],p!=0ULL);
  if(e==1ULL)in.energy.output.microjoules+=1LL;
  if(e==2ULL)in.energy.esd=T::ESD::event_reported;
  rx_case(in,c);
  M::Witness w{};w.modeled_cast=true;w.payload_eligible=true;
  const bool eligible=e==0ULL&&c==0ULL;
  const auto energy=e==0ULL?T::Disposition::review:
   e==1ULL?T::Disposition::hold:T::Disposition::stop;
  const auto target=c==1ULL?M::Target::bullhorn:c==2ULL?M::Target::miss:M::Target::bullseye;
  if(!M::evaluate(in,w)||!same(w.route,rows[i].expected)||
   w.source.operation!=in.operation||w.source.from!=in.from||w.source.to!=in.to||
   w.energy.disposition!=energy||w.energy.unaccounted_uj!=(e==1ULL?-1LL:0LL)||
   w.energy.source.mode!=in.energy.mode||w.admission.target!=target||
   w.admission.decoded_valid!=(c!=6ULL)||w.admission.payload_eligible!=(c==0ULL)||
   w.payload_eligible!=eligible||w.modeled_cast!=(eligible&&i!=0ULL))return false;
 }
 return true;
}
// All unauthorized mode/operand triples must fail at evaluate as well.
// Retention assertions sample route, cast, payload and source/energy identifiers;
// the frozen source's final assignment is the broader no-write proof.
constexpr bool eval_route_domain(U m) noexcept {
 if(m>=6ULL)return false;
 const auto baseline=fixture(rows[2],true);
 M::Witness prior{};
 if(!M::evaluate(baseline,prior)||!prior.modeled_cast||!prior.payload_eligible)return false;
 for(U f:tokens)for(U t:tokens){
  auto in=baseline;
  in.operation=static_cast<O>(modes[m]);in.from=static_cast<F>(f);in.to=static_cast<F>(t);
  const U i=expected_row(in.operation,in.from,in.to);
  auto out=prior;
  if(M::evaluate(in,out)!=(i<3ULL))return false;
  if(i<3ULL){
   if(!same(out.route,rows[i].expected)||!out.payload_eligible||out.modeled_cast!=(i!=0ULL))return false;
  }else if(!same(out.route,prior.route)||out.modeled_cast!=prior.modeled_cast||
   out.payload_eligible!=prior.payload_eligible||out.source.operation!=prior.source.operation||
   out.source.from!=prior.source.from||out.source.to!=prior.source.to||
   out.source.reception.source!=prior.source.reception.source||
   out.energy.disposition!=prior.energy.disposition||
   out.energy.unaccounted_uj!=prior.energy.unaccounted_uj)return false;
 }
 return true;
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED&&!T::KEYSVINLINE_NUMERIC_DEFINED;
}
static_assert(flags());
static_assert(route_matrix(0ULL)&&route_matrix(1ULL)&&route_matrix(2ULL));
static_assert(route_matrix(3ULL)&&route_matrix(4ULL)&&route_matrix(5ULL));
static_assert(evaluation_matrix(0ULL));
static_assert(evaluation_matrix(1ULL));
static_assert(evaluation_matrix(2ULL));
}
int main(){
 if(!flags())return 1;
 volatile U start=0ULL;
 const U first=start%6ULL;
 for(U i=0ULL;i<6ULL;++i){
  const U m=(first+i)%6ULL;
  if(!route_matrix(m))return 2;
  if(!eval_route_domain(m))return 3;
 }
 for(U i=0ULL;i<3ULL;++i)if(!evaluation_matrix(i))return 4;
 return 0;
}
