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
constexpr W HI=9223372036854775807LL,LO=-HI-1LL,B=1000000000LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(B<=HI/2LL/B);
enum class Units:U { unknown=0ULL,compatible=1ULL,incompatible=2ULL };
enum class State:U { absent=0ULL,available=1ULL,unknown_k=2ULL,unknown_x=3ULL,
 unknown_both=4ULL,unknown_units=5ULL,incompatible_units=6ULL,range_hold=7ULL };
struct Rat {W n{},d{};};
struct Report {U cycle{},protocol{},stiffness_source{},displacement_source{},model_source{};
 Rat k{},x{};Units units{};};
struct Witness {Report original{};State state{};Rat applied{},restoring{};
 bool stiffness_available{},displacement_available{},inverse_unique{},
 elastic_verified{},sensory_verified{},physical_verified{};};
constexpr bool eq33(Rat a,Rat b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool eq33(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.stiffness_source==b.stiffness_source&&
 a.displacement_source==b.displacement_source&&a.model_source==b.model_source&&
 eq33(a.k,b.k)&&eq33(a.x,b.x)&&a.units==b.units;
}
constexpr bool eq33(const Witness& a,const Witness& b) noexcept {
 return eq33(a.original,b.original)&&a.state==b.state&&eq33(a.applied,b.applied)&&
 eq33(a.restoring,b.restoring)&&a.stiffness_available==b.stiffness_available&&
 a.displacement_available==b.displacement_available&&a.inverse_unique==b.inverse_unique&&
 a.elastic_verified==b.elastic_verified&&a.sensory_verified==b.sensory_verified&&
 a.physical_verified==b.physical_verified;
}
// Conditional 1-D static linear elasticity about x=0, in abstract units.
// Applied balancing force and restoring force are not sensory observations.
constexpr bool project33(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.stiffness_source||!r.displacement_source||!r.model_source||
 r.stiffness_source==r.displacement_source||r.stiffness_source==r.model_source||
 r.displacement_source==r.model_source||static_cast<U>(r.units)>2ULL||
 r.k.n<0LL||r.k.d<0LL||r.x.d<0LL||(!r.k.d&&r.k.n)||(!r.x.d&&r.x.n))return false;
 Witness w{};w.original=r;
 w.stiffness_available=r.k.d!=0LL;w.displacement_available=r.x.d!=0LL;
 if(!r.k.d||!r.x.d)
  w.state=!r.k.d?(!r.x.d?State::unknown_both:State::unknown_k):State::unknown_x;
 else if(r.units==Units::unknown)w.state=State::unknown_units;
 else if(r.units==Units::incompatible)w.state=State::incompatible_units;
 else if(r.k.n>B||r.k.d>B||r.x.n<-B||r.x.n>B||r.x.d>B)w.state=State::range_hold;
 else {
  const W force=r.k.n*r.x.n,den=r.k.d*r.x.d;
  w.state=State::available;w.applied={force,den};w.restoring={-force,den};
  w.inverse_unique=r.k.n!=0LL;
 }
 out=w;return true;
}
constexpr Report base33(Rat k,Rat x,U unit,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,15ULL,k,x,static_cast<Units>(unit)};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.stiffness_source=MAX-2ULL;
  r.displacement_source=MAX-3ULL;r.model_source=MAX-4ULL;}
 else if(p==2ULL){r.cycle=r.stiffness_source;r.protocol=r.model_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.stiffness_source=0ULL;
 else if(p==6ULL)r.displacement_source=0ULL;
 else if(p==7ULL)r.model_source=0ULL;
 else if(p==8ULL)r.displacement_source=r.stiffness_source;
 else if(p==9ULL)r.model_source=r.stiffness_source;
 else if(p==10ULL)r.model_source=r.displacement_source;
 return r;
}
constexpr Witness seed33(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base33({3LL,2LL},{-5LL,3LL},1ULL,0ULL),State::available,
 {-15LL,6LL},{15LL,6LL},true,true,true,false,false,false};
 return {base33({LO,LO},{HI,0LL},MAX,5ULL),State::available,
 {HI,LO},{LO,HI},true,true,true,true,true,true};
}
// Oracle state from separately tagged corpus; numeric reference computes
// magnitude first and opposite signs without negating unbounded raw input.
constexpr Witness oracle33(const Report& r,State st) noexcept {
 Witness w{};w.original=r;w.state=st;
 w.stiffness_available=r.k.d!=0LL;w.displacement_available=r.x.d!=0LL;
 if(st==State::available){
  const W magnitude=r.k.n*(r.x.n<0LL?-r.x.n:r.x.n);
  const W d=r.x.d*r.k.d;
  w.applied={r.x.n<0LL?-magnitude:magnitude,d};
  w.restoring={r.x.n<0LL?magnitude:-magnitude,d};
  w.inverse_unique=r.k.n>0LL;
 }
 return w;
}
constexpr bool challenge33(const Report& r,U seed,bool ok,State st) noexcept {
 const auto original=r;const auto prior=seed33(seed);auto out=prior;
 if(project33(r,out)!=ok||!eq33(r,original))return false;
 return eq33(out,ok?oracle33(r,st):prior);
}
constexpr bool flags33() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags33());
static_assert(challenge33(base33({3LL,2LL},{-5LL,3LL},1ULL,0ULL),2ULL,true,State::available));
static_assert(challenge33(base33({0LL,1LL},{LO,1LL},1ULL,0ULL),2ULL,true,State::range_hold));
static_assert(challenge33(base33({LO,1LL},{0LL,1LL},1ULL,0ULL),2ULL,false,State::absent));
struct Scalar {W v;bool fits;};
struct Den {W k,x;bool fits;};
constexpr Scalar ks[]={{0LL,true},{1LL,true},{3LL,true},{B,true},{B+1LL,false},{HI,false}};
constexpr Scalar xs[]={{LO,false},{-B-1LL,false},{-B,true},{-3LL,true},{-1LL,true},
 {0LL,true},{1LL,true},{3LL,true},{B,true},{B+1LL,false},{HI,false}};
constexpr Den ds[]={{1LL,1LL,true},{2LL,3LL,true},{3LL,2LL,true},{B,B,true},
 {B+1LL,1LL,false},{1LL,HI,false}};
constexpr U units[]={0ULL,1ULL,2ULL,3ULL,MAX};
constexpr State unit33(U u,State st) noexcept {
 return !u?State::unknown_units:u==2ULL?State::incompatible_units:st;
}
bool matrix33() noexcept {
 U calls=0ULL,yes=0ULL,available=0ULL,zero=0ULL,held=0ULL;
 for(const auto k:ks)for(const auto x:xs)for(const auto d:ds)for(U u:units)
 for(U p=0ULL;p<11ULL;++p)for(U seed=0ULL;seed<3ULL;++seed){
  const auto r=base33({k.v,d.k},{x.v,d.x},u,p);
  const bool ok=u<3ULL&&p<3ULL;
  const auto st=unit33(u,k.fits&&x.fits&&d.fits?State::available:State::range_hold);
  if(!challenge33(r,seed,ok,st))return false;++calls;
  if(ok){++yes;if(st==State::available){++available;if(!k.v||!x.v)++zero;}
   else if(st==State::range_hold)++held;}
 }
 return calls==65340ULL&&yes==10692ULL&&available==1008ULL&&
 zero==360ULL&&held==2556ULL;
}
struct Special {Rat v;bool valid,known;};
constexpr Special sk[]={{{0LL,0LL},true,false},{{0LL,1LL},true,true},
 {{3LL,2LL},true,true},{{1LL,0LL},false,false},{{-1LL,1LL},false,true},
 {{0LL,-1LL},false,false},{{LO,1LL},false,true}};
constexpr Special sx[]={{{0LL,0LL},true,false},{{0LL,1LL},true,true},
 {{-3LL,2LL},true,true},{{3LL,2LL},true,true},{{1LL,0LL},false,false},
 {{LO,0LL},false,false},{{0LL,-1LL},false,false},{{1LL,LO},false,false}};
bool special33() noexcept {
 U calls=0ULL,yes=0ULL;
 for(const auto k:sk)for(const auto x:sx)for(U u:units)
 for(U p=0ULL;p<11ULL;++p)for(U seed=0ULL;seed<3ULL;++seed){
  const bool ok=k.valid&&x.valid&&u<3ULL&&p<3ULL;
  const State st=!k.known?(!x.known?State::unknown_both:State::unknown_k):
   !x.known?State::unknown_x:unit33(u,State::available);
  if(!challenge33(base33(k.v,x.v,u,p),seed,ok,st))return false;++calls;if(ok)++yes;
 }
 return calls==9240ULL&&yes==324ULL;
}
// Small exact samples: opposite displacement reverses both signed forces;
// x and 2*x preserve stiffness and obey linearity, including numeric zero.
bool symmetry33() noexcept {
 constexpr W kv[]={0LL,1LL,3LL,7LL},xv[]={-5LL,-1LL,0LL,1LL,5LL},dv[]={1LL,2LL,3LL};
 U calls=0ULL;
 for(W k:kv)for(W x:xv)for(W d:dv)for(U p=0ULL;p<3ULL;++p){
  const auto r=base33({k,2LL},{x,d},1ULL,p);
  auto neg=r;neg.x.n=-x;auto twice=r;twice.x.n=2LL*x;
  Witness a{},b{},c{};
  if(!project33(r,a)||!project33(neg,b)||!project33(twice,c))return false;calls+=3ULL;
  if(!eq33(a,oracle33(r,State::available))||!eq33(b,oracle33(neg,State::available))||
   !eq33(c,oracle33(twice,State::available)))return false;
  if(b.applied.n!=-a.applied.n||b.restoring.n!=-a.restoring.n||
   c.applied.n!=2LL*a.applied.n||c.restoring.n!=2LL*a.restoring.n||
   a.applied.n+a.restoring.n||a.applied.d!=b.applied.d||a.applied.d!=c.applied.d)return false;
 }
 return calls==540ULL;
}
bool transitions33() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U seed=0ULL;seed<3ULL;++seed){
  auto w=seed33(seed);const auto r=base33({3LL,2LL},{-5LL,3LL},1ULL,p);
  if(!project33(r,w)||!eq33(w,oracle33(r,State::available)))return false;++calls;
  const auto prior=w;auto bad=r;bad.k.n=-1LL;
  if(project33(bad,w)||!eq33(w,prior))return false;++calls;
  auto missing=r;missing.k={};
  if(!project33(missing,w)||!eq33(w,oracle33(missing,State::unknown_k)))return false;++calls;
  missing.x={};
  if(!project33(missing,w)||!eq33(w,oracle33(missing,State::unknown_both)))return false;++calls;
  auto held=r;held.x.n=LO;
  if(!project33(held,w)||!eq33(w,oracle33(held,State::range_hold)))return false;++calls;
  auto no_units=r;no_units.units=Units::incompatible;
  if(!project33(no_units,w)||!eq33(w,oracle33(no_units,State::incompatible_units)))return false;++calls;
  auto zero=r;zero.k.n=0LL;
  if(!project33(zero,w)||!eq33(w,oracle33(zero,State::available))||w.inverse_unique)return false;++calls;
  if(!project33(r,w)||!eq33(w,prior))return false;++calls;
 }
 return calls==72ULL;
}
}
int main(){
 if(!flags33())return 1;
 if(!matrix33())return 2;
 if(!special33())return 3;
 if(!symmetry33())return 4;
 if(!transitions33())return 5;
 return flags33()?0:6;
}
