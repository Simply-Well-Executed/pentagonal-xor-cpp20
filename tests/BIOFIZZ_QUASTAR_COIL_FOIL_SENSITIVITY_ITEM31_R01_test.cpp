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
using W=M::W;using U=M::U;
constexpr W HI=9223372036854775807LL,LO=-HI-1LL,B=3037000499LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(B<=HI/B&&(B+1LL)>HI/(B+1LL));
enum class Units:U { unknown=0ULL,compatible=1ULL,incompatible=2ULL };
enum class State:U { absent=0ULL,available=1ULL,unknown_radius=2ULL,
 unknown_units=3ULL,incompatible_units=4ULL,range_hold=5ULL };
// Exact symbolic multiple of pi: n/d is its coefficient, never pi itself.
struct Rat {W n{},d{};};
struct Symbolic {Rat coefficient{};State state{};};
struct Report {U cycle{},protocol{},radius_source{},model_source{};Rat c{};Units units{};};
struct Witness {
 Report original{};Symbolic area{},sensitivity{};
 bool elastic_verified{},sensory_verified{},physical_verified{};
};
constexpr bool eq31(Rat a,Rat b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool eq31(const Symbolic& a,const Symbolic& b) noexcept {
 return eq31(a.coefficient,b.coefficient)&&a.state==b.state;
}
constexpr bool eq31(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.radius_source==b.radius_source&&
 a.model_source==b.model_source&&eq31(a.c,b.c)&&a.units==b.units;
}
constexpr bool eq31(const Witness& a,const Witness& b) noexcept {
 return eq31(a.original,b.original)&&eq31(a.area,b.area)&&eq31(a.sensitivity,b.sensitivity)&&
 a.elastic_verified==b.elastic_verified&&a.sensory_verified==b.sensory_verified&&
 a.physical_verified==b.physical_verified;
}
// Test-local geometry only: c is a radius in a declared compatible abstract unit.
// area = pi*c*c; derivative with respect to c = 2*pi*c, not physical response.
constexpr bool project31(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.radius_source||!r.model_source||
 r.radius_source==r.model_source||static_cast<U>(r.units)>2ULL||
 r.c.n<0LL||r.c.d<0LL||(!r.c.d&&r.c.n))return false;
 Witness w{};w.original=r;
 if(!r.c.d)w.area.state=w.sensitivity.state=State::unknown_radius;
 else if(r.units==Units::unknown)w.area.state=w.sensitivity.state=State::unknown_units;
 else if(r.units==Units::incompatible)w.area.state=w.sensitivity.state=State::incompatible_units;
 else {
  if(r.c.n>B||r.c.d>B)w.area.state=State::range_hold;
  else w.area={{r.c.n*r.c.n,r.c.d*r.c.d},State::available};
  if(r.c.n>HI/2LL)w.sensitivity.state=State::range_hold;
  else w.sensitivity={{2LL*r.c.n,r.c.d},State::available};
 }
 out=w;return true;
}
struct Case {Rat c,area,sensitivity;bool area_fits,sensitivity_fits;};
// Independently generated arbitrary-precision raw coefficient table.
constexpr Case cases[]={
 {{0LL,1LL},{0LL,1LL},{0LL,1LL},true,true},
 {{0LL,2LL},{0LL,4LL},{0LL,2LL},true,true},
 {{0LL,3LL},{0LL,9LL},{0LL,3LL},true,true},
 {{0LL,3037000498LL},{0LL,9223372024852248004LL},{0LL,3037000498LL},true,true},
 {{0LL,3037000499LL},{0LL,9223372030926249001LL},{0LL,3037000499LL},true,true},
 {{0LL,3037000500LL},{0LL,0LL},{0LL,3037000500LL},false,true},
 {{0LL,HI},{0LL,0LL},{0LL,HI},false,true},
 {{1LL,1LL},{1LL,1LL},{2LL,1LL},true,true},
 {{1LL,2LL},{1LL,4LL},{2LL,2LL},true,true},
 {{1LL,3LL},{1LL,9LL},{2LL,3LL},true,true},
 {{1LL,3037000498LL},{1LL,9223372024852248004LL},{2LL,3037000498LL},true,true},
 {{1LL,3037000499LL},{1LL,9223372030926249001LL},{2LL,3037000499LL},true,true},
 {{1LL,3037000500LL},{0LL,0LL},{2LL,3037000500LL},false,true},
 {{1LL,HI},{0LL,0LL},{2LL,HI},false,true},
 {{2LL,1LL},{4LL,1LL},{4LL,1LL},true,true},
 {{2LL,2LL},{4LL,4LL},{4LL,2LL},true,true},
 {{2LL,3LL},{4LL,9LL},{4LL,3LL},true,true},
 {{2LL,3037000498LL},{4LL,9223372024852248004LL},{4LL,3037000498LL},true,true},
 {{2LL,3037000499LL},{4LL,9223372030926249001LL},{4LL,3037000499LL},true,true},
 {{2LL,3037000500LL},{0LL,0LL},{4LL,3037000500LL},false,true},
 {{2LL,HI},{0LL,0LL},{4LL,HI},false,true},
 {{3LL,1LL},{9LL,1LL},{6LL,1LL},true,true},
 {{3LL,2LL},{9LL,4LL},{6LL,2LL},true,true},
 {{3LL,3LL},{9LL,9LL},{6LL,3LL},true,true},
 {{3LL,3037000498LL},{9LL,9223372024852248004LL},{6LL,3037000498LL},true,true},
 {{3LL,3037000499LL},{9LL,9223372030926249001LL},{6LL,3037000499LL},true,true},
 {{3LL,3037000500LL},{0LL,0LL},{6LL,3037000500LL},false,true},
 {{3LL,HI},{0LL,0LL},{6LL,HI},false,true},
 {{16LL,1LL},{256LL,1LL},{32LL,1LL},true,true},
 {{16LL,2LL},{256LL,4LL},{32LL,2LL},true,true},
 {{16LL,3LL},{256LL,9LL},{32LL,3LL},true,true},
 {{16LL,3037000498LL},{256LL,9223372024852248004LL},{32LL,3037000498LL},true,true},
 {{16LL,3037000499LL},{256LL,9223372030926249001LL},{32LL,3037000499LL},true,true},
 {{16LL,3037000500LL},{0LL,0LL},{32LL,3037000500LL},false,true},
 {{16LL,HI},{0LL,0LL},{32LL,HI},false,true},
 {{32LL,1LL},{1024LL,1LL},{64LL,1LL},true,true},
 {{32LL,2LL},{1024LL,4LL},{64LL,2LL},true,true},
 {{32LL,3LL},{1024LL,9LL},{64LL,3LL},true,true},
 {{32LL,3037000498LL},{1024LL,9223372024852248004LL},{64LL,3037000498LL},true,true},
 {{32LL,3037000499LL},{1024LL,9223372030926249001LL},{64LL,3037000499LL},true,true},
 {{32LL,3037000500LL},{0LL,0LL},{64LL,3037000500LL},false,true},
 {{32LL,HI},{0LL,0LL},{64LL,HI},false,true},
 {{64LL,1LL},{4096LL,1LL},{128LL,1LL},true,true},
 {{64LL,2LL},{4096LL,4LL},{128LL,2LL},true,true},
 {{64LL,3LL},{4096LL,9LL},{128LL,3LL},true,true},
 {{64LL,3037000498LL},{4096LL,9223372024852248004LL},{128LL,3037000498LL},true,true},
 {{64LL,3037000499LL},{4096LL,9223372030926249001LL},{128LL,3037000499LL},true,true},
 {{64LL,3037000500LL},{0LL,0LL},{128LL,3037000500LL},false,true},
 {{64LL,HI},{0LL,0LL},{128LL,HI},false,true},
 {{3037000498LL,1LL},{9223372024852248004LL,1LL},{6074000996LL,1LL},true,true},
 {{3037000498LL,2LL},{9223372024852248004LL,4LL},{6074000996LL,2LL},true,true},
 {{3037000498LL,3LL},{9223372024852248004LL,9LL},{6074000996LL,3LL},true,true},
 {{3037000498LL,3037000498LL},{9223372024852248004LL,9223372024852248004LL},{6074000996LL,3037000498LL},true,true},
 {{3037000498LL,3037000499LL},{9223372024852248004LL,9223372030926249001LL},{6074000996LL,3037000499LL},true,true},
 {{3037000498LL,3037000500LL},{0LL,0LL},{6074000996LL,3037000500LL},false,true},
 {{3037000498LL,HI},{0LL,0LL},{6074000996LL,HI},false,true},
 {{3037000499LL,1LL},{9223372030926249001LL,1LL},{6074000998LL,1LL},true,true},
 {{3037000499LL,2LL},{9223372030926249001LL,4LL},{6074000998LL,2LL},true,true},
 {{3037000499LL,3LL},{9223372030926249001LL,9LL},{6074000998LL,3LL},true,true},
 {{3037000499LL,3037000498LL},{9223372030926249001LL,9223372024852248004LL},{6074000998LL,3037000498LL},true,true},
 {{3037000499LL,3037000499LL},{9223372030926249001LL,9223372030926249001LL},{6074000998LL,3037000499LL},true,true},
 {{3037000499LL,3037000500LL},{0LL,0LL},{6074000998LL,3037000500LL},false,true},
 {{3037000499LL,HI},{0LL,0LL},{6074000998LL,HI},false,true},
 {{3037000500LL,1LL},{0LL,0LL},{6074001000LL,1LL},false,true},
 {{3037000500LL,2LL},{0LL,0LL},{6074001000LL,2LL},false,true},
 {{3037000500LL,3LL},{0LL,0LL},{6074001000LL,3LL},false,true},
 {{3037000500LL,3037000498LL},{0LL,0LL},{6074001000LL,3037000498LL},false,true},
 {{3037000500LL,3037000499LL},{0LL,0LL},{6074001000LL,3037000499LL},false,true},
 {{3037000500LL,3037000500LL},{0LL,0LL},{6074001000LL,3037000500LL},false,true},
 {{3037000500LL,HI},{0LL,0LL},{6074001000LL,HI},false,true},
 {{4611686018427387903LL,1LL},{0LL,0LL},{9223372036854775806LL,1LL},false,true},
 {{4611686018427387903LL,2LL},{0LL,0LL},{9223372036854775806LL,2LL},false,true},
 {{4611686018427387903LL,3LL},{0LL,0LL},{9223372036854775806LL,3LL},false,true},
 {{4611686018427387903LL,3037000498LL},{0LL,0LL},{9223372036854775806LL,3037000498LL},false,true},
 {{4611686018427387903LL,3037000499LL},{0LL,0LL},{9223372036854775806LL,3037000499LL},false,true},
 {{4611686018427387903LL,3037000500LL},{0LL,0LL},{9223372036854775806LL,3037000500LL},false,true},
 {{4611686018427387903LL,HI},{0LL,0LL},{9223372036854775806LL,HI},false,true},
 {{4611686018427387904LL,1LL},{0LL,0LL},{0LL,0LL},false,false},
 {{4611686018427387904LL,2LL},{0LL,0LL},{0LL,0LL},false,false},
 {{4611686018427387904LL,3LL},{0LL,0LL},{0LL,0LL},false,false},
 {{4611686018427387904LL,3037000498LL},{0LL,0LL},{0LL,0LL},false,false},
 {{4611686018427387904LL,3037000499LL},{0LL,0LL},{0LL,0LL},false,false},
 {{4611686018427387904LL,3037000500LL},{0LL,0LL},{0LL,0LL},false,false},
 {{4611686018427387904LL,HI},{0LL,0LL},{0LL,0LL},false,false},
 {{HI,1LL},{0LL,0LL},{0LL,0LL},false,false},
 {{HI,2LL},{0LL,0LL},{0LL,0LL},false,false},
 {{HI,3LL},{0LL,0LL},{0LL,0LL},false,false},
 {{HI,3037000498LL},{0LL,0LL},{0LL,0LL},false,false},
 {{HI,3037000499LL},{0LL,0LL},{0LL,0LL},false,false},
 {{HI,3037000500LL},{0LL,0LL},{0LL,0LL},false,false},
 {{HI,HI},{0LL,0LL},{0LL,0LL},false,false},
};
constexpr Report base31(Rat c,U unit,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,c,static_cast<Units>(unit)};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.radius_source=MAX-2ULL;r.model_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.radius_source;r.protocol=r.model_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.radius_source=0ULL;
 else if(p==6ULL)r.model_source=0ULL;
 else if(p==7ULL)r.model_source=r.radius_source;
 return r;
}
constexpr Witness want31(const Report& r,const Case& c) noexcept {
 Witness w{};w.original=r;
 if(r.units==Units::unknown)w.area.state=w.sensitivity.state=State::unknown_units;
 else if(r.units==Units::incompatible)w.area.state=w.sensitivity.state=State::incompatible_units;
 else {
  w.area={c.area,c.area_fits?State::available:State::range_hold};
  w.sensitivity={c.sensitivity,c.sensitivity_fits?State::available:State::range_hold};
 }
 return w;
}
constexpr Witness seed31(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base31({3LL,2LL},1ULL,0ULL),{{9LL,4LL},State::available},
 {{6LL,2LL},State::available},false,false,false};
 return {base31({LO,LO},MAX,5ULL),{{HI,LO},State::available},
 {{LO,HI},State::available},true,true,true};
}
constexpr bool challenge31(const Report& r,const Witness& expected,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed31(k);auto out=prior;
 if(project31(r,out)!=ok||!eq31(r,original))return false;
 return eq31(out,ok?expected:prior);
}
constexpr bool flags31() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags31());
static_assert(challenge31(base31({0LL,1LL},1ULL,0ULL),
 want31(base31({0LL,1LL},1ULL,0ULL),cases[0]),2ULL,true));
static_assert(challenge31(base31({LO,1LL},1ULL,0ULL),{},2ULL,false));
bool matrix31() noexcept {
 constexpr U units[]={0ULL,1ULL,2ULL,3ULL,MAX};
 U calls=0ULL,yes=0ULL,compatible[4]{};
 for(const auto& c:cases)for(U u:units)for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto r=base31(c.c,u,p);const bool ok=p<3ULL&&u<3ULL;
  if(!challenge31(r,want31(r,c),k,ok))return false;++calls;
  if(ok){++yes;if(u==1ULL)++compatible[(c.area_fits?2ULL:0ULL)+(c.sensitivity_fits?1ULL:0ULL)];}
 }
 return calls==10920ULL&&yes==2457ULL&&compatible[0]==126ULL&&
 compatible[1]==288ULL&&
 compatible[2]==0ULL&&
 compatible[3]==405ULL;
}
bool invalid31() noexcept {
 constexpr Rat vals[]={{0LL,0LL},{1LL,0LL},{HI,0LL},{-1LL,1LL},{LO,1LL},
 {0LL,-1LL},{1LL,LO},{LO,LO}};
 constexpr U units[]={0ULL,1ULL,2ULL,3ULL,MAX};
 U calls=0ULL,yes=0ULL;
 for(const auto c:vals)for(U u:units)for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto r=base31(c,u,p);const bool ok=!c.n&&!c.d&&u<3ULL&&p<3ULL;
  Witness w{};w.original=r;w.area.state=w.sensitivity.state=State::unknown_radius;
  if(!challenge31(r,w,k,ok))return false;++calls;if(ok)++yes;
 }
 return calls==960ULL&&yes==27ULL;
}
// Synthetic factors only. Neither COIL label assignment nor ITEM27 c is adopted.
bool scaling31() noexcept {
 constexpr W ns[]={0LL,1LL,3LL,16LL,17LL},ds[]={1LL,2LL,3LL},fs[]={1LL,2LL,4LL};
 U calls=0ULL;
 for(W n:ns)for(W d:ds)for(W f:fs)for(U p=0ULL;p<3ULL;++p){
  const auto r=base31({n,d},1ULL,p),s=base31({f*n,d},1ULL,p);
  Witness x=seed31(2ULL),y=seed31(2ULL);
  if(!project31(r,x)||!project31(s,y))return false;calls+=2ULL;
  if(!eq31(x.original,r)||!eq31(y.original,s)||
   x.area.state!=State::available||x.sensitivity.state!=State::available||
   y.area.state!=State::available||y.sensitivity.state!=State::available||
   !eq31(x.area.coefficient,{n*n,d*d})||!eq31(x.sensitivity.coefficient,{2LL*n,d})||
   y.area.coefficient.n!=x.area.coefficient.n*f*f||y.area.coefficient.d!=d*d||
   y.sensitivity.coefficient.n!=x.sensitivity.coefficient.n*f||y.sensitivity.coefficient.d!=d||
   x.elastic_verified||x.sensory_verified||x.physical_verified||
   y.elastic_verified||y.sensory_verified||y.physical_verified)return false;
 }
 return calls==270ULL;
}
bool transitions31() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed31(k);const auto r=base31({3LL,2LL},1ULL,p);
  const Witness first{r,{{9LL,4LL},State::available},{{6LL,2LL},State::available},false,false,false};
  if(!project31(r,w)||!eq31(w,first))return false;++calls;
  auto bad=r;bad.c.d=0LL;
  if(project31(bad,w)||!eq31(w,first))return false;++calls;
  auto unknown=r;unknown.c={};
  const Witness u{unknown,{{},State::unknown_radius},{{},State::unknown_radius},false,false,false};
  if(!project31(unknown,w)||!eq31(w,u))return false;++calls;
  auto held=r;held.c={0LL,HI};
  const Witness h{held,{{},State::range_hold},{{0LL,HI},State::available},false,false,false};
  if(!project31(held,w)||!eq31(w,h))return false;++calls;
  auto max=r;max.c={HI,1LL};
  const Witness m{max,{{},State::range_hold},{{},State::range_hold},false,false,false};
  if(!project31(max,w)||!eq31(w,m))return false;++calls;
  auto zero=r;zero.c={0LL,2LL};
  const Witness z{zero,{{0LL,4LL},State::available},{{0LL,2LL},State::available},false,false,false};
  if(!project31(zero,w)||!eq31(w,z))return false;++calls;
  if(!project31(r,w)||!eq31(w,first))return false;++calls;
 }
 return calls==63ULL;
}
}
int main(){
 if(!flags31())return 1;
 if(!matrix31())return 2;
 if(!invalid31())return 3;
 if(!scaling31())return 4;
 if(!transitions31())return 5;
 return flags31()?0:6;
}
