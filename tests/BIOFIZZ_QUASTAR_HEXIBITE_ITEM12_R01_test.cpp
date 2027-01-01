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
using U=M::U;using W=M::W;using F=M::Wireless;
static_assert(sizeof(U)==8&&sizeof(W)==8&&T::CAPACITY==32ULL);
constexpr U MAX=~0ULL;
// Literal duration oracle, not derived from production HEXABET bit patterns.
constexpr T::Word words[16]={
 {5ULL,{3ULL,3ULL,3ULL,3ULL,3ULL}}, {5ULL,{1ULL,3ULL,3ULL,3ULL,3ULL}},
 {5ULL,{1ULL,1ULL,3ULL,3ULL,3ULL}}, {5ULL,{1ULL,1ULL,1ULL,3ULL,3ULL}},
 {5ULL,{1ULL,1ULL,1ULL,1ULL,3ULL}}, {5ULL,{1ULL,1ULL,1ULL,1ULL,1ULL}},
 {5ULL,{3ULL,1ULL,1ULL,1ULL,1ULL}}, {5ULL,{3ULL,3ULL,1ULL,1ULL,1ULL}},
 {5ULL,{3ULL,3ULL,3ULL,1ULL,1ULL}}, {5ULL,{3ULL,3ULL,3ULL,3ULL,1ULL}},
 {2ULL,{1ULL,3ULL}}, {4ULL,{3ULL,1ULL,1ULL,1ULL}},
 {4ULL,{3ULL,1ULL,3ULL,1ULL}}, {3ULL,{3ULL,1ULL,1ULL}},
 {1ULL,{1ULL}}, {4ULL,{1ULL,1ULL,3ULL,1ULL}}
};
constexpr U units[16]={19ULL,17ULL,15ULL,13ULL,11ULL,9ULL,11ULL,13ULL,15ULL,17ULL,5ULL,9ULL,11ULL,7ULL,1ULL,9ULL};
constexpr bool equal_fields(const T::Word& a,const T::Word& b) noexcept {
 if(a.count!=b.count)return false;
 for(U i=0ULL;i<5ULL;++i)if(a.duration[i]!=b.duration[i])return false;
 return true;
}
constexpr bool equal_fields(const T::Payload& a,const T::Payload& b) noexcept {
 if(a.source!=b.source||a.cycle!=b.cycle||a.count!=b.count)return false;
 for(U i=0ULL;i<32ULL;++i)if(a.symbols[i]!=b.symbols[i])return false;
 return true;
}
constexpr bool equal_fields(const T::Frame& a,const T::Frame& b) noexcept {
 if(a.source!=b.source||a.cycle!=b.cycle||a.count!=b.count||a.total_units!=b.total_units)return false;
 for(U i=0ULL;i<32ULL;++i)if(!equal_fields(a.words[i],b.words[i]))return false;
 return true;
}
constexpr T::Frame dirty_frame{MAX,0ULL,MAX,MAX,{{MAX,{MAX,2ULL,0ULL,1ULL,3ULL}}}};
constexpr T::Payload dirty_payload{MAX,0ULL,MAX,{MAX,17ULL}};
constexpr T::Payload repeated(U n,U s) noexcept {
 T::Payload p{44ULL,2ULL,n,{}};
 for(U i=0ULL;i<n;++i)p.symbols[i]=s;
 return p;
}
// Reference called exclusively with validated literal corpus, 1..32 symbols 0..15.
constexpr T::Frame reference(const T::Payload& p) noexcept {
 T::Frame f{p.source,p.cycle,p.count,3ULL*(p.count-1ULL),{}};
 for(U i=0ULL;i<p.count;++i){
  f.words[i]=words[p.symbols[i]];f.total_units+=units[p.symbols[i]];
 }
 return f;
}
constexpr bool roundtrip(const T::Payload& p) noexcept {
 const auto want=reference(p);
 auto f=dirty_frame;auto q=dirty_payload;auto back=dirty_frame;
 return T::encode(p,f)&&equal_fields(f,want)&&T::decode(want,q)&&equal_fields(q,p)&&
 T::encode(q,back)&&equal_fields(back,want);
}
constexpr bool reject(const T::Frame& f) noexcept {
 auto q=dirty_payload;
 return !T::decode(f,q)&&equal_fields(q,dirty_payload);
}
constexpr bool reject(const T::Payload& p) noexcept {
 auto f=dirty_frame;
 return !T::encode(p,f)&&equal_fields(f,dirty_frame);
}
constexpr bool symbols() noexcept {
 for(U s=0ULL;s<16ULL;++s)if(!equal_fields(T::word(s),words[s]))return false;
 constexpr U bad[4]={16ULL,17ULL,0x100000000ULL,MAX};
 for(U s:bad)if(!equal_fields(T::word(s),T::Word{}))return false;
 return true;
}
constexpr bool corpus() noexcept {
 for(U n=1ULL;n<=32ULL;++n)for(U s=0ULL;s<16ULL;++s)
  if(!roundtrip(repeated(n,s)))return false;
 for(U a=0ULL;a<16ULL;++a)for(U b=0ULL;b<16ULL;++b){
  T::Payload p{44ULL,2ULL,2ULL,{a,b}};
  if(!roundtrip(p))return false;
 }
 return true;
}
constexpr U counts[8]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,MAX};
constexpr U marks[5]={0ULL,1ULL,2ULL,3ULL,MAX};
constexpr U lookup(const T::Word& w) noexcept {
 for(U s=0ULL;s<16ULL;++s)if(equal_fields(w,words[s]))return s;
 return 16ULL;
}
bool word_matrix() noexcept {
 U yes_count=0ULL,no_count=0ULL;
 for(U n:counts)for(U a:marks)for(U b:marks)for(U c:marks)for(U d:marks)for(U e:marks){
  T::Word w{n,{a,b,c,d,e}};
  const U s=lookup(w);
  T::Frame f{44ULL,2ULL,1ULL,s<16ULL?units[s]:0ULL,{w}};
  auto q=dirty_payload;
  const bool yes=s<16ULL;
  if(T::decode(f,q)!=yes)return false;
  if(yes){if(!equal_fields(q,repeated(1ULL,s)))return false;++yes_count;}
  else{if(!equal_fields(q,dirty_payload))return false;++no_count;}
 }
 return yes_count==16ULL&&no_count==24984ULL;
}
constexpr bool bad_frames(U n) noexcept {
 const auto p=repeated(n,10ULL);const auto f=reference(p);
 for(U k=0ULL;k<12ULL;++k){
  auto x=f;
  switch(k){
   case 0ULL:x.source=0ULL;break;
   case 1ULL:x.cycle=0ULL;break;
   case 2ULL:x.count=0ULL;break;
   case 3ULL:x.count=33ULL;break;
   case 4ULL:x.count=MAX;break;
   case 5ULL:x.total_units-=1ULL;break;
   case 6ULL:x.total_units+=1ULL;break;
   case 7ULL:x.words[0].count=0ULL;break;
   case 8ULL:x.words[0].count=6ULL;break;
   case 9ULL:x.words[0].count=MAX;break;
   case 10ULL:x.words[0].duration[0]=2ULL;break;
   default:x.words[0].duration[4]=1ULL;break;
  }
  if(!reject(x))return false;
 }
 if(n<32ULL){
  auto x=f;x.words[n].count=1ULL;if(!reject(x))return false;
  x=f;x.words[n].duration[4]=1ULL;if(!reject(x))return false;
 }
 return true;
}
constexpr bool bad_payloads(U n) noexcept {
 const auto p=repeated(n,10ULL);
 for(U k=0ULL;k<7ULL;++k){
  auto x=p;
  switch(k){
   case 0ULL:x.source=0ULL;break;
   case 1ULL:x.cycle=0ULL;break;
   case 2ULL:x.count=0ULL;break;
   case 3ULL:x.count=33ULL;break;
   case 4ULL:x.count=MAX;break;
   case 5ULL:x.symbols[0]=16ULL;break;
   default:x.symbols[0]=MAX;break;
  }
  if(!reject(x))return false;
 }
 if(n<32ULL){auto x=p;x.symbols[n]=1ULL;if(!reject(x))return false;}
 return true;
}
constexpr M::Request fixture(U route,bool powered,U form,bool invalid,bool stop) noexcept {
 M::Request i{};
 i.operation=route?M::Operation::beacon_ka:M::Operation::passive_k;
 i.from=route?F::n:F{};i.to=route==1ULL?F::g:route==2ULL?F::b:F{};
 i.prime_magnitude=23LL;
 i.poles[0]=M::Pole::north;i.poles[1]=M::Pole::east;i.poles[2]=M::Pole::south;
 i.hop={2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 auto& rx=i.reception;
 rx.cycle=2ULL;rx.source=34ULL;rx.reference_source=35ULL;rx.integrity_source=36ULL;
 rx.reference=M::Reference::ground;rx.integrity=invalid?M::Integrity::invalid:M::Integrity::declared_valid;
 rx.tolerance=2LL;
 rx.levels={2ULL,37ULL,38ULL,39ULL,{60LL,40ULL},{30LL,41ULL},{10LL,42ULL},{5LL,43ULL},true,{5LL,1LL}};
 rx.frame=reference({44ULL,2ULL,2ULL,{10ULL,15ULL}});
 if(form==1ULL)++rx.frame.total_units;
 if(form==2ULL)rx.frame.words[2].duration[4]=1ULL;
 i.energy={2ULL,3ULL,4ULL,5ULL,powered?T::Mode::powered:T::Mode::passive,
  powered?T::Supply::battery_dc:T::Supply::none,T::Ground::bonding_reported,
  stop?T::ESD::event_reported:T::ESD::none_reported,{1000LL,10ULL},
  {powered?300LL:0LL,11ULL},{powered?1100LL:800LL,12ULL},{50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
 return i;
}
constexpr bool gate(U route,bool powered,U form,bool invalid,bool stop) noexcept {
 const auto i=fixture(route,powered,form,invalid,stop);
 M::Witness w{};w.modeled_cast=true;w.payload_eligible=true;
 const bool decode_ok=form==0ULL,admit_ok=decode_ok&&!invalid,eligible=admit_ok&&!stop;
 const T::Payload p{44ULL,2ULL,2ULL,{10ULL,15ULL}};
 return M::evaluate(i,w)&&w.route.mode==i.operation&&w.route.intentional_tx_model==(route!=0ULL)&&
  w.admission.target==M::Target::bullseye&&w.admission.decoded_valid==decode_ok&&
  equal_fields(w.admission.original.frame,i.reception.frame)&&
  equal_fields(w.admission.decoded,decode_ok?p:T::Payload{})&&
  w.admission.payload_eligible==admit_ok&&w.energy.balances&&
  w.energy.disposition==(stop?T::Disposition::stop:T::Disposition::review)&&
  w.payload_eligible==eligible&&w.modeled_cast==(eligible&&route!=0ULL);
}
bool gates() noexcept {
 for(U r=0ULL;r<3ULL;++r)for(U p=0ULL;p<2ULL;++p)for(U f=0ULL;f<3ULL;++f)
 for(U i=0ULL;i<2ULL;++i)for(U s=0ULL;s<2ULL;++s)
  if(!gate(r,p!=0ULL,f,i!=0ULL,s!=0ULL))return false;
 return true;
}
constexpr bool flags() noexcept {
 return !T::HEXIBITE_WIDTH_DEFINED&&!M::ETHERNET_FCS_IMPLEMENTED&&
 !M::PHYSICAL_RF_VERIFIED&&!M::PHYSICAL_TIMING_DEFINED&&
 T::RELEASE_HOLD&&M::RELEASE_HOLD&&!T::NATIVE_QUALIFIED&&!M::NATIVE_QUALIFIED&&
 !T::INDEPENDENT_PENCE&&!M::INDEPENDENT_PENCE;
}
static_assert(flags());
static_assert(reference(repeated(32ULL,0ULL)).total_units==701ULL);
static_assert(reference(repeated(32ULL,14ULL)).total_units==125ULL);
static_assert(reference({44ULL,2ULL,3ULL,{10ULL,0ULL,15ULL}}).total_units==39ULL);
static_assert(symbols());
static_assert(roundtrip({44ULL,2ULL,3ULL,{10ULL,0ULL,15ULL}}));
static_assert(bad_frames(1ULL)&&bad_payloads(32ULL));
static_assert(gate(0ULL,true,0ULL,false,false));
static_assert(gate(2ULL,true,1ULL,false,false));
}
int main(){
 if(!flags())return 1;
 if(!symbols()||!corpus())return 2;
 if(!word_matrix())return 3;
 volatile U start=0ULL;const U first=start%32ULL;
 for(U i=0ULL;i<32ULL;++i){
  const U n=(first+i)%32ULL+1ULL;
  if(!bad_frames(n)||!bad_payloads(n))return 4;
 }
 if(!gates())return 5;
 return flags()?0:6;
}
