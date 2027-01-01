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
#include "../shared/BIOFIZZ/BIOFIZZ_PRECISE_R13.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
namespace T=M::T;
namespace H=GLONASS::BIOFIZZ::PRECISE_R13;
using U=M::U;using W=M::W;using Q=M::Target;
static_assert(sizeof(U)==8&&sizeof(W)==8&&sizeof(unsigned)==4);
static_assert(U(Q::bullseye)==1ULL&&U(Q::bullhorn)==2ULL&&U(Q::miss)==3ULL);
constexpr W L=1000000000LL,MINW=-9223372036854775807LL-1LL,MAXW=9223372036854775807LL;
constexpr W residuals[15]={MINW,-L-1LL,-L,-L+1LL,-1000001LL,-1000000LL,-1LL,0LL,1LL,
 1000000LL,1000001LL,L-1LL,L,L+1LL,MAXW};
constexpr W tolerances[11]={MINW,-1LL,0LL,1LL,999999LL,1000000LL,1000001LL,L-1LL,L,L+1LL,MAXW};
constexpr Q seeds[4]={Q::bullseye,Q::bullhorn,Q::miss,static_cast<Q>(~0ULL)};
// Signed interval oracle: never negate the residual, including MINW.
// Tag 0 denotes out-of-domain, not a production verdict.
constexpr U expected_tag(W r,W t) noexcept {
 if(r< -L||r>L||t<0LL||t>L)return 0ULL;
 return r==0LL?1ULL:r>=-t&&r<=t?2ULL:3ULL;
}
constexpr bool compare_case(W r,W t,U (&counts)[4],U& common) noexcept {
 const U tag=expected_tag(r,t);++counts[tag];
 for(Q seed:seeds){
  auto out=seed;
  if(M::classify(r,t,out)!=(tag!=0ULL)||out!=(tag?static_cast<Q>(tag):seed))return false;
 }
 // The historical R13 refinement has a distinct wider numerator domain
 // and a narrower tolerance domain. Compare only their common d=1 subset.
 if(tag&&t<=1000000LL){
  H::Verdict out{};
  const auto want=tag==1ULL?H::Verdict::BULLSEYE:tag==2ULL?H::Verdict::BULLHORN:H::Verdict::MISS;
  if(!H::classify(r,1LL,static_cast<unsigned>(t),out)||out!=want||
   H::hit(out)!=(tag==1ULL||tag==2ULL))return false;
  ++common;
 }
 return true;
}
bool classifiers() noexcept {
 U small[4]{},boundary[4]{},common=0ULL;
 for(W r=-128LL;r<=128LL;++r)for(W t=0LL;t<=128LL;++t)
  if(!compare_case(r,t,small,common))return false;
 if(small[0]||small[1]!=129ULL||small[2]!=16512ULL||small[3]!=16512ULL||common!=33153ULL)return false;
 for(W r:residuals)for(W t:tolerances)if(!compare_case(r,t,boundary,common))return false;
 return boundary[0]==88ULL&&boundary[1]==7ULL&&boundary[2]==32ULL&&boundary[3]==38ULL&&common==33197ULL;
}
constexpr bool equal_fields(const T::Frame& a,const T::Frame& b) noexcept {
 if(a.source!=b.source||a.cycle!=b.cycle||a.count!=b.count||a.total_units!=b.total_units)return false;
 for(U i=0ULL;i<T::CAPACITY;++i){
  if(a.words[i].count!=b.words[i].count)return false;
  for(U k=0ULL;k<5ULL;++k)if(a.words[i].duration[k]!=b.words[i].duration[k])return false;
 }
 return true;
}
constexpr bool equal_fields(const T::Payload& a,const T::Payload& b) noexcept {
 if(a.source!=b.source||a.cycle!=b.cycle||a.count!=b.count)return false;
 for(U i=0ULL;i<T::CAPACITY;++i)if(a.symbols[i]!=b.symbols[i])return false;
 return true;
}
constexpr bool equal_fields(M::Power a,M::Power b) noexcept {
 return a.pw==b.pw&&a.source==b.source;
}
constexpr bool equal_fields(const M::PromibarbInput& a,const M::PromibarbInput& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.plane==b.plane&&a.band==b.band&&
 equal_fields(a.signal,b.signal)&&equal_fields(a.carrier,b.carrier)&&
 equal_fields(a.noise,b.noise)&&equal_fields(a.interference,b.interference)&&
 a.disjoint_signal_carrier==b.disjoint_signal_carrier&&
 a.threshold.n==b.threshold.n&&a.threshold.d==b.threshold.d;
}
constexpr bool equal_fields(const M::Reception& a,const M::Reception& b) noexcept {
 return a.cycle==b.cycle&&a.source==b.source&&a.reference_source==b.reference_source&&
 a.integrity_source==b.integrity_source&&a.reference==b.reference&&a.integrity==b.integrity&&
 a.residual==b.residual&&a.tolerance==b.tolerance&&equal_fields(a.levels,b.levels)&&
 equal_fields(a.frame,b.frame);
}
constexpr bool equal_fields(const M::Admission& a,const M::Admission& b) noexcept {
 return equal_fields(a.original,b.original)&&a.target==b.target&&
 equal_fields(a.prominence.source,b.prominence.source)&&
 a.prominence.ratio.n==b.prominence.ratio.n&&a.prominence.ratio.d==b.prominence.ratio.d&&
 a.prominence.ratio_available==b.prominence.ratio_available&&a.prominence.above==b.prominence.above&&
 equal_fields(a.decoded,b.decoded)&&a.decoded_valid==b.decoded_valid&&
 a.payload_eligible==b.payload_eligible;
}

constexpr M::Reception reception() noexcept {
 M::Reception r{};r.cycle=2ULL;r.source=34ULL;r.reference_source=35ULL;r.integrity_source=36ULL;
 r.reference=M::Reference::ground;r.integrity=M::Integrity::declared_valid;r.tolerance=2LL;
 r.levels={2ULL,37ULL,38ULL,39ULL,{60LL,40ULL},{30LL,41ULL},{10LL,42ULL},{5LL,43ULL},true,{5LL,1LL}};
 r.frame={44ULL,2ULL,1ULL,1ULL,{{1ULL,{1ULL}}}}; // canonical E
 return r;
}
constexpr M::Admission expected(const M::Reception& r,U tag,U metric,bool malformed,bool eligible) noexcept {
 M::Admission a{};a.original=r;a.target=static_cast<Q>(tag);
 a.prominence.source=r.levels;
 if(metric<3ULL){
  a.prominence.ratio={90LL,15LL};a.prominence.ratio_available=true;a.prominence.above=metric==0ULL;
 }
 if(!malformed){a.decoded={44ULL,2ULL,1ULL,{14ULL}};a.decoded_valid=true;}
 a.payload_eligible=eligible;return a;
}
constexpr M::Admission seed(U i) noexcept {
 if(i==0ULL)return {};
 auto a=expected(reception(),1ULL,0ULL,false,true);
 if(i==2ULL){
  a.original.residual=MINW;a.original.frame.words[31].duration[4]=~0ULL;
  a.target=static_cast<Q>(~0ULL);a.prominence.ratio={MAXW,0LL};
  a.decoded.symbols[31]=~0ULL;a.decoded_valid=false;
 }
 return a;
}
bool retention() noexcept {
 U accepted=0ULL,rejected=0ULL,eligible=0ULL;
 for(U i=0ULL;i<3ULL;++i)for(W r:residuals)for(W t:tolerances){
  auto in=reception();in.residual=r;in.tolerance=t;
  const auto original=in;const auto prior=seed(i);
  auto out=prior;const U tag=expected_tag(r,t);
  if(M::admit(in,out)!=(tag!=0ULL)||!equal_fields(in,original))return false;
  if(!equal_fields(out,tag?expected(in,tag,0ULL,false,tag==1ULL):prior))return false;
  if(tag)++accepted;else ++rejected;
  if(tag==1ULL)++eligible;
 }
 return accepted==231ULL&&rejected==264ULL&&eligible==21ULL;
}
constexpr M::Request fixture(W r,U metric,bool malformed,U integrity,U ref,U energy,U route,bool powered) noexcept {
 M::Request in{};in.operation=route==0ULL?M::Operation::passive_k:M::Operation::beacon_ka;
 if(route){in.from=M::Wireless::n;in.to=route==1ULL?M::Wireless::g:M::Wireless::b;}
 in.prime_magnitude=23LL;in.poles[0]=M::Pole::north;in.poles[1]=M::Pole::south;in.poles[2]=M::Pole::east;
 in.hop={2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 in.reception=reception();auto& rx=in.reception;rx.residual=r;
 rx.reference=static_cast<M::Reference>(ref);rx.reference_source=ref?35ULL:0ULL;
 rx.integrity=static_cast<M::Integrity>(integrity);rx.integrity_source=integrity?36ULL:0ULL;
 if(metric==1ULL)rx.levels.threshold={6LL,1LL};
 if(metric==2ULL)rx.levels.threshold={7LL,1LL};
 if(metric==3ULL)rx.levels.disjoint_signal_carrier=false;
 if(metric==4ULL){rx.levels.noise.pw=0LL;rx.levels.interference.pw=0LL;}
 if(malformed)rx.frame.total_units=2ULL;
 in.energy={2ULL,3ULL,4ULL,5ULL,powered?T::Mode::powered:T::Mode::passive,
 powered?T::Supply::battery_dc:T::Supply::none,
 energy==1ULL?T::Ground::isolation_reported:T::Ground::bonding_reported,
 energy==2ULL?T::ESD::event_reported:T::ESD::none_reported,
 {1000LL,10ULL},{powered?300LL:0LL,11ULL},{powered?1100LL:800LL,12ULL},
 {50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
 return in;
}
constexpr bool gate(W r,U metric,bool malformed,U integrity,U ref,U energy,U route,bool powered) noexcept {
 const auto in=fixture(r,metric,malformed,integrity,ref,energy,route,powered);
 M::Witness out{};out.payload_eligible=true;out.modeled_cast=true;
 const U tag=expected_tag(r,2LL);
 const bool local=tag==1ULL&&metric==0ULL&&!malformed&&integrity==2ULL&&ref==1ULL;
 const bool final=local&&energy==0ULL;
 const auto disposition=energy==0ULL?T::Disposition::review:energy==1ULL?T::Disposition::hold:T::Disposition::stop;
 return M::evaluate(in,out)&&equal_fields(out.source.reception,in.reception)&&
 equal_fields(out.admission,expected(in.reception,tag,metric,malformed,local))&&
 out.energy.disposition==disposition&&out.energy.balances&&out.energy.unaccounted_uj==0LL&&
 out.route.mode==in.operation&&out.route.intentional_tx_model==(route!=0ULL)&&
 out.topology.ground==M::Pole::west&&out.topology.crosshair_aligned&&
 out.aperture.airgraps==1ULL&&!out.aperture.physical_timing_known&&
 out.payload_eligible==final&&out.modeled_cast==(final&&route!=0ULL);
}
bool gates() noexcept {
 U count=0ULL,local=0ULL,final=0ULL,casts=0ULL,passive=0ULL;
 for(W r=-3LL;r<=3LL;++r)for(U m=0ULL;m<5ULL;++m)for(U f=0ULL;f<2ULL;++f)
 for(U i=0ULL;i<3ULL;++i)for(U ref=0ULL;ref<5ULL;++ref)for(U e=0ULL;e<3ULL;++e)
 for(U route=0ULL;route<3ULL;++route)for(U p=0ULL;p<2ULL;++p){
  if(!gate(r,m,f!=0ULL,i,ref,e,route,p!=0ULL))return false;
  ++count;if(route==0ULL)++passive;
  if(r==0LL&&m==0ULL&&f==0ULL&&i==2ULL&&ref==1ULL){
   ++local;if(e==0ULL){++final;if(route)++casts;}
  }
 }
 return count==18900ULL&&local==18ULL&&final==6ULL&&casts==4ULL&&passive==6300ULL;
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&T::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!T::NATIVE_QUALIFIED&&
 !M::INDEPENDENT_PENCE&&!T::INDEPENDENT_PENCE&&!M::PHYSICAL_RF_VERIFIED&&!M::PHYSICAL_TIMING_DEFINED&&
 !M::SIXNDY_NUMERIC_DEFINED&&!M::NINE_DIMENSIONS_DEFINED&&!M::ETHERNET_FCS_IMPLEMENTED&&
 !T::HEXIBITE_WIDTH_DEFINED;
}
static_assert(flags());
static_assert(gate(0LL,0ULL,false,2ULL,1ULL,0ULL,2ULL,true));
static_assert(gate(-2LL,0ULL,false,2ULL,1ULL,0ULL,2ULL,true));
static_assert(gate(2LL,0ULL,false,2ULL,1ULL,0ULL,2ULL,true));
static_assert(gate(3LL,0ULL,false,2ULL,1ULL,0ULL,2ULL,true));
static_assert(gate(0LL,1ULL,false,2ULL,1ULL,0ULL,2ULL,true));
}
int main(){
 if(!flags())return 1;
 if(!classifiers())return 2;
 if(!retention())return 3;
 if(!gates())return 4;
 return flags()?0:5;
}
