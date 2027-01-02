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
using U=M::U;using W=M::W;using R=M::Reference;using I=M::Integrity;
static_assert(sizeof(U)==8&&sizeof(W)==8);
static_assert(U(R::unknown)==0ULL&&U(R::ground)==1ULL&&U(R::spike)==2ULL&&
 U(R::stumping)==3ULL&&U(R::jamming_reported)==4ULL);
static_assert(U(I::unknown)==0ULL&&U(I::invalid)==1ULL&&U(I::declared_valid)==2ULL);
static_assert(U(M::Pole::west)==4ULL&&U(T::Ground::bonding_reported)==1ULL&&
 U(T::Ground::isolation_reported)==2ULL);
constexpr U MAX=~0ULL;
constexpr U refs[10]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,0x100000001ULL,0x100000002ULL,1ULL<<63ULL,MAX};
constexpr U integrity[6]={0ULL,1ULL,2ULL,3ULL,0x100000002ULL,MAX};
constexpr U ids[5]={0ULL,34ULL,35ULL,36ULL,MAX};
constexpr U sources[3]={0ULL,34ULL,MAX};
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
 r.reference=R::ground;r.integrity=I::declared_valid;r.tolerance=2LL;
 r.levels={2ULL,37ULL,38ULL,39ULL,{60LL,40ULL},{30LL,41ULL},{10LL,42ULL},{5LL,43ULL},true,{5LL,1LL}};
 // Literal E, one dot, one unit, all unused fields zero.
 r.frame={44ULL,2ULL,1ULL,1ULL,{{1ULL,{1ULL}}}};
 return r;
}
constexpr M::Admission expected(const M::Reception& r,bool eligible) noexcept {
 M::Admission a{};a.original=r;a.target=M::Target::bullseye;
 a.prominence={r.levels,{90LL,15LL},true,true};
 a.decoded={44ULL,2ULL,1ULL,{14ULL}};
 a.decoded_valid=true;a.payload_eligible=eligible;return a;
}
constexpr M::Admission seed(U index) noexcept {
 if(index==0ULL)return {};
 auto a=expected(reception(),true);
 if(index==2ULL){
  a.original.source=0ULL;a.original.reference=static_cast<R>(MAX);
  a.original.frame.words[31].duration[4]=MAX;a.target=static_cast<M::Target>(MAX);
  a.prominence.ratio={-7LL,0LL};a.prominence.above=false;
  a.decoded.symbols[31]=MAX;a.decoded_valid=false;
 }
 return a;
}
// Independent index-based reference relation. IDs use indices 0..4;
// index 0 is absence; among nonzero source positions no duplicates.
constexpr bool allowed(U r,U i,U s,U a,U b) noexcept {
 if(r>=5ULL||i>=3ULL||!s)return false;
 if((r==0ULL)!=(a==0ULL)||(i==0ULL)!=(b==0ULL))return false;
 const U bits[5]={0ULL,1ULL,2ULL,4ULL,8ULL};
 // Disjoint singleton sets for nonzero IDs; zero denotes absence.
 return !(bits[s]&bits[a])&&!(bits[s]&bits[b])&&!(bits[a]&bits[b]);
}
bool matrix(U index) noexcept {
 const auto prior=seed(index);
 U yes_count=0ULL,no_count=0ULL,eligible_count=0ULL;
 constexpr U main_indices[3]={0ULL,1ULL,4ULL};
 for(U r=0ULL;r<10ULL;++r)for(U i=0ULL;i<6ULL;++i)
 for(U s=0ULL;s<3ULL;++s)for(U a=0ULL;a<5ULL;++a)for(U b=0ULL;b<5ULL;++b){
  auto in=reception();in.reference=static_cast<R>(refs[r]);in.integrity=static_cast<I>(integrity[i]);
  in.source=sources[s];in.reference_source=ids[a];in.integrity_source=ids[b];
  const auto original=in;auto out=prior;
  const bool yes=allowed(r,i,main_indices[s],a,b);
  const bool eligible=yes&&r==1ULL&&i==2ULL;
  if(M::admit(in,out)!=yes||!equal_fields(in,original))return false;
  if(!equal_fields(out,yes?expected(in,eligible):prior))return false;
  if(yes)++yes_count;else ++no_count;
  if(eligible)++eligible_count;
 }
 return yes_count==134ULL&&no_count==4366ULL&&eligible_count==12ULL;
}
constexpr M::Request fixture(U r,U g,U e,U route,bool powered) noexcept {
 M::Request in{};in.operation=route==0ULL?M::Operation::passive_k:M::Operation::beacon_ka;
 if(route){in.from=M::Wireless::n;in.to=route==1ULL?M::Wireless::g:M::Wireless::b;}
 in.prime_magnitude=23LL;in.poles[0]=M::Pole::north;in.poles[1]=M::Pole::south;in.poles[2]=M::Pole::east;
 in.hop={2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 in.reception=reception();in.reception.reference=static_cast<R>(r);
 in.reception.reference_source=r?35ULL:0ULL;
 in.energy={2ULL,3ULL,g?4ULL:0ULL,e?5ULL:0ULL,
  powered?T::Mode::powered:T::Mode::passive,powered?T::Supply::battery_dc:T::Supply::none,
  static_cast<T::Ground>(g),static_cast<T::ESD>(e),{1000LL,10ULL},{powered?300LL:0LL,11ULL},
  {powered?1100LL:800LL,12ULL},{50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
 return in;
}
constexpr bool gate(U r,U g,U e,U route,bool powered) noexcept {
 const auto in=fixture(r,g,e,route,powered);M::Witness w{};w.payload_eligible=true;w.modeled_cast=true;
 const auto disposition=e==2ULL?T::Disposition::stop:g==1ULL&&e==1ULL?T::Disposition::review:T::Disposition::hold;
 const bool eligible=r==1ULL&&g==1ULL&&e==1ULL;
 return M::evaluate(in,w)&&w.topology.ground==M::Pole::west&&w.topology.crosshair_aligned&&
 w.topology.x==24LL&&w.topology.y==32LL&&w.topology.h==40LL&&
 w.topology.poles[0]==M::Pole::north&&w.topology.poles[1]==M::Pole::south&&w.topology.poles[2]==M::Pole::east&&
 equal_fields(w.admission,expected(in.reception,r==1ULL))&&
 w.energy.source.ground==in.energy.ground&&w.energy.source.ground_source==in.energy.ground_source&&
 w.energy.source.esd==in.energy.esd&&w.energy.source.esd_source==in.energy.esd_source&&
 w.energy.balances&&w.energy.unaccounted_uj==0LL&&w.energy.disposition==disposition&&
 w.route.mode==in.operation&&w.route.intentional_tx_model==(route!=0ULL)&&
 w.payload_eligible==eligible&&w.modeled_cast==(eligible&&route!=0ULL)&&
 w.aperture.airgraps==1ULL&&!w.aperture.physical_timing_known;
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&T::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!T::NATIVE_QUALIFIED&&
 !M::INDEPENDENT_PENCE&&!T::INDEPENDENT_PENCE&&!M::PHYSICAL_RF_VERIFIED&&!M::PHYSICAL_TIMING_DEFINED&&
 !M::SIXNDY_NUMERIC_DEFINED&&!M::NINE_DIMENSIONS_DEFINED&&!M::ETHERNET_FCS_IMPLEMENTED&&
 !T::HEXIBITE_WIDTH_DEFINED;
}
static_assert(flags());
static_assert(gate(1ULL,1ULL,1ULL,0ULL,true));
static_assert(gate(2ULL,1ULL,1ULL,2ULL,true));
static_assert(gate(1ULL,2ULL,1ULL,2ULL,false));
static_assert(gate(1ULL,1ULL,2ULL,2ULL,true));
}
int main(){
 if(!flags())return 1;
 volatile U start=0ULL;const U first=start%3ULL;
 for(U i=0ULL;i<3ULL;++i)if(!matrix((first+i)%3ULL))return 2;
 for(U r=0ULL;r<5ULL;++r)for(U g=0ULL;g<3ULL;++g)for(U e=0ULL;e<3ULL;++e)
 for(U route=0ULL;route<3ULL;++route)for(U p=0ULL;p<2ULL;++p)
  if(!gate(r,g,e,route,p!=0ULL))return 3;
 return flags()?0:4;
}
