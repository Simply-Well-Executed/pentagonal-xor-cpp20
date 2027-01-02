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
#include "../shared/somewhatjiggywithitlonga.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
using W=M::W;using U=M::U;
constexpr W HI=9223372036854775807LL,LO=-HI-1LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
constexpr auto jig=somewhatjiggywithitlonga::ORIGIN;
static_assert(jig.X==24ULL&&jig.Y==32ULL&&jig.H==40ULL&&jig.DEN==1ULL&&jig.valid);
// Test-local Cartesian reference, not a production AIRGRAP operator.
// Ordered N,E,S,W, origin (0,0), positive y north, abstract units.
enum class Role:U { n=1ULL,e=2ULL,s=3ULL,w=4ULL };
struct Point {W x{},y{};};
struct Vertex {U source{};Role role{};Point point{};};
struct Report {
 U cycle{},protocol{},jig_source{},center_source{};
 W a{},b{},c{};Point center{};Vertex v[4]{};
};
struct Witness {
 Report original{};W side_sq[4]{},triangle_twice_area[4]{};
 W diagonal_x{},diagonal_y{},diagonal_dot{},signed_twice_area{},area{};
 bool reflected{},physical_timing_known{};
};
constexpr bool eq21(Point a,Point b) noexcept {return a.x==b.x&&a.y==b.y;}
constexpr bool eq21(const Vertex& a,const Vertex& b) noexcept {
 return a.source==b.source&&a.role==b.role&&eq21(a.point,b.point);
}
constexpr bool eq21(const Report& a,const Report& b) noexcept {
 if(a.cycle!=b.cycle||a.protocol!=b.protocol||a.jig_source!=b.jig_source||
    a.center_source!=b.center_source||a.a!=b.a||a.b!=b.b||a.c!=b.c||
    !eq21(a.center,b.center))return false;
 for(U i=0ULL;i<4ULL;++i)if(!eq21(a.v[i],b.v[i]))return false;
 return true;
}
constexpr bool eq21(const Witness& a,const Witness& b) noexcept {
 if(!eq21(a.original,b.original)||a.diagonal_x!=b.diagonal_x||
    a.diagonal_y!=b.diagonal_y||a.diagonal_dot!=b.diagonal_dot||
    a.signed_twice_area!=b.signed_twice_area||a.area!=b.area||
    a.reflected!=b.reflected||a.physical_timing_known!=b.physical_timing_known)return false;
 for(U i=0ULL;i<4ULL;++i)if(a.side_sq[i]!=b.side_sq[i]||
    a.triangle_twice_area[i]!=b.triangle_twice_area[i])return false;
 return true;
}
constexpr Point sub21(Point a,Point b) noexcept {return {a.x-b.x,a.y-b.y};}
constexpr W dot21(Point a,Point b) noexcept {return a.x*b.x+a.y*b.y;}
constexpr W cross21(Point a,Point b) noexcept {return a.x*b.y-a.y*b.x;}
// Only this fixed frame is admitted; reject raw values before arithmetic.
constexpr bool project21(const Report& in,Witness& out) noexcept {
 if(!in.cycle||!in.protocol||in.a!=24LL||in.b!=32LL||in.c!=40LL||
    !eq21(in.center,Point{}))return false;
 const Point expected[4]={{0LL,in.b},{in.a,0LL},{0LL,-in.b},{-in.a,0LL}};
 const U ids[6]={in.jig_source,in.center_source,in.v[0].source,in.v[1].source,in.v[2].source,in.v[3].source};
 for(U i=0ULL;i<6ULL;++i){
  if(!ids[i])return false;
  for(U j=0ULL;j<i;++j)if(ids[i]==ids[j])return false;
 }
 for(U i=0ULL;i<4ULL;++i)
  if(in.v[i].role!=static_cast<Role>(i+1ULL)||!eq21(in.v[i].point,expected[i]))return false;
 Witness w{};w.original=in;
 for(U i=0ULL;i<4ULL;++i){
  const Point p=in.v[i].point,q=in.v[(i+1ULL)%4ULL].point;
  const Point side=sub21(q,p);
  w.side_sq[i]=dot21(side,side);
  const W det=cross21(sub21(p,in.center),sub21(q,in.center));
  w.triangle_twice_area[i]=-det; // fixed clockwise orientation
  w.signed_twice_area+=det;
 }
 const Point dx=sub21(in.v[1].point,in.v[3].point);
 const Point dy=sub21(in.v[0].point,in.v[2].point);
 w.diagonal_x=dx.x;w.diagonal_y=dy.y;w.diagonal_dot=dot21(dx,dy);
 w.area=-w.signed_twice_area/2LL;
 const Point n=in.v[0].point,e=in.v[1].point,s=in.v[2].point,t=in.v[3].point;
 w.reflected=eq21(n,Point{-s.x,-s.y})&&eq21(e,Point{-t.x,-t.y})&&
  eq21(n,Point{-n.x,n.y})&&eq21(e,Point{e.x,-e.y});
 out=w;return true;
}
// Literal independent oracle: no geometry calculated by the test comparator.
constexpr Report base21(U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,24LL,32LL,40LL,{0LL,0LL},
  {{15ULL,Role::n,{0LL,32LL}},{16ULL,Role::e,{24LL,0LL}},
   {17ULL,Role::s,{0LL,-32LL}},{18ULL,Role::w,{-24LL,0LL}}}};
 if(p==1ULL){
  r.cycle=MAX;r.protocol=MAX-1ULL;r.jig_source=MAX-2ULL;r.center_source=MAX-3ULL;
  for(U i=0ULL;i<4ULL;++i)r.v[i].source=MAX-4ULL-i;
 }else if(p==2ULL){r.cycle=r.jig_source;r.protocol=r.center_source;}
 return r;
}
constexpr Witness literal21(const Report& r) noexcept {
 return {r,{1600LL,1600LL,1600LL,1600LL},{768LL,768LL,768LL,768LL},
  48LL,64LL,0LL,-3072LL,1536LL,true,false};
}
constexpr Witness seed21(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return literal21(base21(1ULL));
 Witness w=literal21(base21(2ULL));w.original.a=LO;w.original.center.x=HI;
 w.original.v[0].source=0ULL;w.side_sq[0]=LO;w.area=HI;w.physical_timing_known=true;
 return w;
}
constexpr bool challenge21(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed21(k);auto out=prior;
 if(project21(r,out)!=ok||!eq21(r,original))return false;
 return ok?eq21(out,literal21(r)):eq21(out,prior);
}
constexpr bool flags21() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(challenge21(base21(0ULL),0ULL,true));
static_assert(challenge21(base21(1ULL),2ULL,true));
static_assert(flags21());
bool order21() noexcept {
 U calls=0ULL,yes=0ULL;
 for(U a=0ULL;a<4ULL;++a)for(U b=0ULL;b<4ULL;++b)
 for(U c=0ULL;c<4ULL;++c)for(U d=0ULL;d<4ULL;++d)
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto base=base21(p);auto r=base;
  r.v[0]=base.v[a];r.v[1]=base.v[b];r.v[2]=base.v[c];r.v[3]=base.v[d];
  const bool ok=a==0ULL&&b==1ULL&&c==2ULL&&d==3ULL;
  if(!challenge21(r,k,ok))return false;
  ++calls;if(ok)++yes;
 }
 return calls==2304ULL&&yes==9ULL;
}
bool numeric21() noexcept {
 constexpr W values[]={LO,-40LL,-33LL,-32LL,-31LL,-25LL,-24LL,-23LL,-1LL,0LL,
  1LL,23LL,24LL,25LL,31LL,32LL,33LL,39LL,40LL,41LL,HI};
 U calls=0ULL,yes=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U f=0ULL;f<13ULL;++f)
 for(W value:values)for(U k=0ULL;k<3ULL;++k){
  auto r=base21(p);
  W* const fields[]={&r.a,&r.b,&r.c,&r.center.x,&r.center.y,
   &r.v[0].point.x,&r.v[0].point.y,&r.v[1].point.x,&r.v[1].point.y,
   &r.v[2].point.x,&r.v[2].point.y,&r.v[3].point.x,&r.v[3].point.y};
  const bool ok=*fields[f]==value;*fields[f]=value;
  if(!challenge21(r,k,ok))return false;
  ++calls;if(ok)++yes;
 }
 return calls==2457ULL&&yes==117ULL;
}
bool provenance21() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  for(U i=0ULL;i<8ULL;++i){
   auto r=base21(p);
   U* const fields[]={&r.cycle,&r.protocol,&r.jig_source,&r.center_source,
    &r.v[0].source,&r.v[1].source,&r.v[2].source,&r.v[3].source};
   *fields[i]=0ULL;if(!challenge21(r,k,false))return false;++calls;
  }
  for(U i=0ULL;i<6ULL;++i)for(U j=i+1ULL;j<6ULL;++j){
   auto r=base21(p);
   U* const ids[]={&r.jig_source,&r.center_source,&r.v[0].source,
    &r.v[1].source,&r.v[2].source,&r.v[3].source};
   *ids[j]=*ids[i];if(!challenge21(r,k,false))return false;++calls;
  }
  for(U i=0ULL;i<4ULL;++i){
   const U tags[]={0ULL,5ULL,MAX,((i+1ULL)%4ULL)+1ULL};
   for(U tag:tags){
    auto r=base21(p);r.v[i].role=static_cast<Role>(tag);
    if(!challenge21(r,k,false))return false;++calls;
   }
  }
 }
 return calls==351ULL;
}
bool sequence21() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U q=0ULL;q<3ULL;++q){
  auto w=seed21(2ULL);const auto a=base21(p),b=base21(q);
  if(!project21(a,w)||!eq21(w,literal21(a)))return false;++calls;
  auto bad=b;bad.center.x=LO;const auto prior=w;
  if(project21(bad,w)||!eq21(w,prior))return false;++calls;
  if(!project21(b,w)||!eq21(w,literal21(b)))return false;++calls;
 }
 return calls==27ULL;
}
}
int main(){
 if(!flags21())return 1;
 if(!order21())return 2;
 if(!numeric21())return 3;
 if(!provenance21())return 4;
 if(!sequence21())return 5;
 return flags21()?0:6;
}
