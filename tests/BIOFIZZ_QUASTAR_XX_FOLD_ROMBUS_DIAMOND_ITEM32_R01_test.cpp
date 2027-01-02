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
constexpr W HI=9223372036854775807LL,LO=-HI-1LL,B=400000000LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(B<=HI/48LL/B&&B<=HI/8LL);
enum class Units:U { unknown=0ULL,compatible=1ULL,incompatible=2ULL };
enum class State:U { absent=0ULL,available=1ULL,unknown_c=2ULL,
 unknown_units=3ULL,incompatible_units=4ULL,range_hold=5ULL };
struct Rat {W n{},d{};};
struct Point {W x{},y{};};
struct Report {U cycle{},protocol{},scale_source{},geometry_source{};Rat c{};Units units{};};
struct Witness {
 Report original{};State state{};Point vertex[4]{},center{};
 W coordinate_d{};Rat side{},side_sq{},horizontal{},vertical{},perimeter{};
 Rat signed_double_area{},area{},circle_pi_coefficient{},diagonal_ratio{};
 bool distinct_vertices{},ratio_available{},physical_verified{};
};
constexpr bool eq32(Rat a,Rat b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool eq32(Point a,Point b) noexcept {return a.x==b.x&&a.y==b.y;}
constexpr bool eq32(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.scale_source==b.scale_source&&
 a.geometry_source==b.geometry_source&&eq32(a.c,b.c)&&a.units==b.units;
}
constexpr bool eq32(const Witness& a,const Witness& b) noexcept {
 for(U i=0ULL;i<4ULL;++i)if(!eq32(a.vertex[i],b.vertex[i]))return false;
 return eq32(a.original,b.original)&&a.state==b.state&&eq32(a.center,b.center)&&
 a.coordinate_d==b.coordinate_d&&eq32(a.side,b.side)&&eq32(a.side_sq,b.side_sq)&&
 eq32(a.horizontal,b.horizontal)&&eq32(a.vertical,b.vertical)&&eq32(a.perimeter,b.perimeter)&&
 eq32(a.signed_double_area,b.signed_double_area)&&eq32(a.area,b.area)&&
 eq32(a.circle_pi_coefficient,b.circle_pi_coefficient)&&eq32(a.diagonal_ratio,b.diagonal_ratio)&&
 a.distinct_vertices==b.distinct_vertices&&a.ratio_available==b.ratio_available&&
 a.physical_verified==b.physical_verified;
}
// Author-selected scaling of a 3:4:5 right triangle, not an XX-FOLD operator.
constexpr bool project32(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.scale_source||!r.geometry_source||
 r.scale_source==r.geometry_source||static_cast<U>(r.units)>2ULL||
 r.c.n<0LL||r.c.d<0LL||(!r.c.d&&r.c.n))return false;
 Witness w{};w.original=r;
 if(!r.c.d)w.state=State::unknown_c;
 else if(r.units==Units::unknown)w.state=State::unknown_units;
 else if(r.units==Units::incompatible)w.state=State::incompatible_units;
 else if(r.c.n>B||r.c.d>B)w.state=State::range_hold;
 else {
  const W n=r.c.n,d=r.c.d,nn=n*n,dd=d*d;
  w.state=State::available;w.coordinate_d=4LL*d;
  w.vertex[0]={0LL,4LL*n};w.vertex[1]={3LL*n,0LL};
  w.vertex[2]={0LL,-4LL*n};w.vertex[3]={-3LL*n,0LL};
  w.side={5LL*n,4LL*d};w.side_sq={25LL*nn,16LL*dd};
  w.horizontal={6LL*n,4LL*d};w.vertical={8LL*n,4LL*d};
  w.perimeter={5LL*n,d};
  w.signed_double_area={-48LL*nn,16LL*dd};
  w.area={3LL*nn,2LL*dd};w.circle_pi_coefficient={nn,dd};
  w.distinct_vertices=n!=0LL;w.ratio_available=n!=0LL;
  if(n)w.diagonal_ratio={3LL,4LL};
 }
 out=w;return true;
}
// Independent geometric oracle for available records: check all edges,
// shoelace, reflection, diagonal bisection, center and squared side.
constexpr bool geometry32(const Witness& w) noexcept {
 if(w.state!=State::available)return false;
 const W n=w.original.c.n,d=w.original.c.d;
 if(!eq32(w.center,{0LL,0LL})||w.coordinate_d!=4LL*d||
 !eq32(w.vertex[0],{0LL,4LL*n})||!eq32(w.vertex[1],{3LL*n,0LL})||
 !eq32(w.vertex[2],{0LL,-4LL*n})||!eq32(w.vertex[3],{-3LL*n,0LL}))return false;
 W shoelace=0LL;
 for(U i=0ULL;i<4ULL;++i){
  const auto p=w.vertex[i],q=w.vertex[(i+1ULL)&3ULL],opp=w.vertex[(i+2ULL)&3ULL];
  const W dx=q.x-p.x,dy=q.y-p.y;
  if(dx*dx+dy*dy!=w.side_sq.n||p.x+opp.x||p.y+opp.y)return false;
  if(n&&eq32(p,q))return false;
  shoelace+=p.x*q.y-p.y*q.x;
 }
 const W h=w.vertex[1].x-w.vertex[3].x,v=w.vertex[0].y-w.vertex[2].y;
 // h*v=48*n*n; area has coefficient 3*n*n/(2*d*d).
 if(!eq32(w.horizontal,{h,w.coordinate_d})||!eq32(w.vertical,{v,w.coordinate_d})||
 !eq32(w.signed_double_area,{shoelace,16LL*d*d})||shoelace!=-h*v||
 !eq32(w.area,{h*v/16LL,2LL*d*d})||
 !eq32(w.circle_pi_coefficient,{n*n,d*d})||
 !eq32(w.side,{5LL*n,w.coordinate_d})||w.side_sq.n!=w.side.n*w.side.n||
 w.side_sq.d!=w.coordinate_d*w.coordinate_d||!eq32(w.perimeter,{w.side.n,d}))return false;
 return w.distinct_vertices==(n!=0LL)&&w.ratio_available==(n!=0LL)&&
 eq32(w.diagonal_ratio,n?Rat{3LL,4LL}:Rat{})&&!w.physical_verified;
}
constexpr Report base32(Rat c,U unit,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,c,static_cast<Units>(unit)};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.scale_source=MAX-2ULL;r.geometry_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.scale_source;r.protocol=r.geometry_source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.scale_source=0ULL;
 else if(p==6ULL)r.geometry_source=0ULL;
 else if(p==7ULL)r.geometry_source=r.scale_source;
 return r;
}
constexpr Witness seed32(U k) noexcept {
 if(!k)return {};
 Witness w{};w.original=base32({32LL,1LL},1ULL,0ULL);w.state=State::available;
 w.vertex[0]={0LL,128LL};w.vertex[1]={96LL,0LL};w.vertex[2]={0LL,-128LL};w.vertex[3]={-96LL,0LL};
 w.coordinate_d=4LL;w.side={160LL,4LL};w.side_sq={25600LL,16LL};
 w.horizontal={192LL,4LL};w.vertical={256LL,4LL};w.perimeter={160LL,1LL};
 w.signed_double_area={-49152LL,16LL};w.area={3072LL,2LL};w.circle_pi_coefficient={1024LL,1LL};
 w.diagonal_ratio={3LL,4LL};w.distinct_vertices=true;w.ratio_available=true;
 if(k==2ULL){w.original=base32({LO,LO},MAX,5ULL);w.vertex[0]={HI,LO};
  w.area={LO,HI};w.physical_verified=true;}
 return w;
}
constexpr bool challenge32(const Report& r,U k,bool ok,State st) noexcept {
 const auto original=r;const auto prior=seed32(k);auto out=prior;
 if(project32(r,out)!=ok||!eq32(r,original))return false;
 if(!ok)return eq32(out,prior);
 if(!eq32(out.original,r)||out.state!=st)return false;
 if(st==State::available)return geometry32(out);
 Witness blank{};blank.original=r;blank.state=st;return eq32(out,blank);
}
constexpr bool flags32() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(flags32());
static_assert(geometry32(seed32(1ULL)));
static_assert(challenge32(base32({32LL,1LL},1ULL,0ULL),2ULL,true,State::available));
static_assert(challenge32(base32({0LL,1LL},1ULL,0ULL),2ULL,true,State::available));
static_assert(challenge32(base32({LO,1LL},1ULL,0ULL),2ULL,false,State::absent));
struct Scalar {W v;bool fits;};
constexpr Scalar ns[]={{0LL,true},{1LL,true},{3LL,true},{16LL,true},{32LL,true},
 {64LL,true},{B-1LL,true},{B,true},{B+1LL,false},{HI,false}};
constexpr Scalar ds[]={{1LL,true},{2LL,true},{3LL,true},{B-1LL,true},{B,true},{B+1LL,false},{HI,false}};
constexpr U units[]={0ULL,1ULL,2ULL,3ULL,MAX};
bool matrix32() noexcept {
 U calls=0ULL,yes=0ULL,zero=0ULL,positive=0ULL,held=0ULL;
 for(const auto n:ns)for(const auto d:ds)for(U u:units)for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto r=base32({n.v,d.v},u,p);const bool ok=u<3ULL&&p<3ULL;
  const State st=!u?State::unknown_units:u==2ULL?State::incompatible_units:
   n.fits&&d.fits?State::available:State::range_hold;
  if(!challenge32(r,k,ok,st))return false;++calls;
  if(ok){++yes;if(u==1ULL){
   if(st==State::range_hold)++held;else if(!n.v)++zero;else ++positive;}}
 }
 return calls==8400ULL&&yes==1890ULL&&zero==45ULL&&positive==315ULL&&held==270ULL;
}
bool invalid32() noexcept {
 constexpr Rat vals[]={{0LL,0LL},{1LL,0LL},{HI,0LL},{-1LL,1LL},{LO,1LL},
 {0LL,-1LL},{1LL,LO},{LO,LO}};
 U calls=0ULL,yes=0ULL;
 for(const auto c:vals)for(U u:units)for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const bool ok=!c.n&&!c.d&&u<3ULL&&p<3ULL;
  if(!challenge32(base32(c,u,p),k,ok,State::unknown_c))return false;++calls;if(ok)++yes;
 }
 return calls==960ULL&&yes==27ULL;
}
bool scaling32() noexcept {
 constexpr W nvals[]={0LL,1LL,3LL,16LL,32LL},dvals[]={1LL,2LL,3LL},fvals[]={1LL,2LL,4LL};
 U calls=0ULL;
 for(W n:nvals)for(W d:dvals)for(W f:fvals)for(U p=0ULL;p<3ULL;++p){
  const auto r=base32({n,d},1ULL,p),s=base32({n*f,d},1ULL,p);
  Witness x=seed32(2ULL),y=seed32(2ULL);
  if(!project32(r,x)||!project32(s,y)||!geometry32(x)||!geometry32(y))return false;calls+=2ULL;
  if(!eq32(x.original,r)||!eq32(y.original,s))return false;
  for(U i=0ULL;i<4ULL;++i)
   if(y.vertex[i].x!=x.vertex[i].x*f||y.vertex[i].y!=x.vertex[i].y*f)return false;
  if(y.side.n!=x.side.n*f||y.perimeter.n!=x.perimeter.n*f||
   y.horizontal.n!=x.horizontal.n*f||y.vertical.n!=x.vertical.n*f||
   y.area.n!=x.area.n*f*f||y.side_sq.n!=x.side_sq.n*f*f||
   y.circle_pi_coefficient.n!=x.circle_pi_coefficient.n*f*f||
   y.signed_double_area.n!=x.signed_double_area.n*f*f||
   !eq32(y.diagonal_ratio,x.diagonal_ratio)||y.ratio_available!=x.ratio_available)return false;
 }
 return calls==270ULL;
}
bool transitions32() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed32(k);const auto r=base32({32LL,1LL},1ULL,p);
  if(!project32(r,w)||!geometry32(w)||!eq32(w.area,{3072LL,2LL}))return false;++calls;
  const auto first=w;auto bad=r;bad.c.d=0LL;
  if(project32(bad,w)||!eq32(w,first))return false;++calls;
  auto unknown=r;unknown.c={};Witness u{};u.original=unknown;u.state=State::unknown_c;
  if(!project32(unknown,w)||!eq32(w,u))return false;++calls;
  auto held=r;held.c={HI,1LL};Witness h{};h.original=held;h.state=State::range_hold;
  if(!project32(held,w)||!eq32(w,h))return false;++calls;
  auto no_units=r;no_units.units=Units::incompatible;Witness z{};z.original=no_units;z.state=State::incompatible_units;
  if(!project32(no_units,w)||!eq32(w,z))return false;++calls;
  auto zero=r;zero.c={0LL,2LL};
  if(!project32(zero,w)||!geometry32(w)||w.distinct_vertices||w.ratio_available)return false;++calls;
  if(!project32(r,w)||!eq32(w,first))return false;++calls;
 }
 return calls==63ULL;
}
}
int main(){
 if(!flags32())return 1;
 if(!matrix32())return 2;
 if(!invalid32())return 3;
 if(!scaling32())return 4;
 if(!transitions32())return 5;
 return flags32()?0:6;
}
