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
constexpr W HI=9223372036854775807LL,LO=-HI-1LL,B=1000000LL;
constexpr U MAX=~0ULL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
static_assert(B<=HI/2LL/B/B);
enum class Units:U { unknown=0ULL,compatible=1ULL,incompatible=2ULL };
struct Rat {W n{},d{};}; // (0,0) is an explicit unavailable parameter only.
struct Report {
 U cycle{},protocol{},circle_source{},line_source{},point_source{};
 W x{},y{},r{},d{};Rat m{},c{};Units units{};
};
struct Witness {
 Report original{};
 W circle_n{},circle_d{},slope_n{},slope_d{},line_n{},line_d{};
 bool circle_member{},line_available{},line_member{},intersection{};
};
constexpr bool eq26(Rat a,Rat b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool eq26(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.circle_source==b.circle_source&&
 a.line_source==b.line_source&&a.point_source==b.point_source&&a.x==b.x&&
 a.y==b.y&&a.r==b.r&&a.d==b.d&&eq26(a.m,b.m)&&eq26(a.c,b.c)&&a.units==b.units;
}
constexpr bool eq26(const Witness& a,const Witness& b) noexcept {
 return eq26(a.original,b.original)&&a.circle_n==b.circle_n&&a.circle_d==b.circle_d&&
 a.slope_n==b.slope_n&&a.slope_d==b.slope_d&&a.line_n==b.line_n&&a.line_d==b.line_d&&
 a.circle_member==b.circle_member&&a.line_available==b.line_available&&
 a.line_member==b.line_member&&a.intersection==b.intersection;
}
constexpr bool valid26(Rat v) noexcept {
 return v.d==0LL?v.n==0LL:v.d>0LL&&v.d<=B&&v.n>=-B&&v.n<=B;
}
// Candidate only. Input x=X/D, y=Y/D, radius=R/D; parameters m=M/A,c=C/E.
// Unit compatibility is a declared modeling premise, not a measured fact.
constexpr bool project26(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.circle_source||!r.line_source||!r.point_source||
 r.circle_source==r.line_source||r.circle_source==r.point_source||r.line_source==r.point_source||
 r.x<-B||r.x>B||r.y<-B||r.y>B||r.r<0LL||r.r>B||r.d<1LL||r.d>B||
 !valid26(r.m)||!valid26(r.c)||static_cast<U>(r.units)>2ULL)return false;
 Witness w{};w.original=r;
 w.circle_n=r.x*r.x+r.y*r.y-r.r*r.r;w.circle_d=r.d*r.d;
 w.circle_member=w.circle_n==0LL;
 if(r.m.d&&r.c.d&&r.units==Units::compatible){
  w.slope_n=r.m.n*r.c.n;w.slope_d=r.m.d*r.c.d;
  w.line_n=r.y*w.slope_d-r.x*w.slope_n;w.line_d=r.d*w.slope_d;
  w.line_available=true;w.line_member=w.line_n==0LL;
  w.intersection=w.line_member&&w.circle_member;
 }
 out=w;return true;
}
// Independent arithmetic grouping and raw witness expectation, valid inputs only.
constexpr Witness oracle26(const Report& r) noexcept {
 Witness w{};w.original=r;
 w.circle_n=(r.x-r.r)*(r.x+r.r)+r.y*r.y;w.circle_d=r.d*r.d;
 w.circle_member=!w.circle_n;
 if(r.units==Units::compatible&&r.m.d>0LL&&r.c.d>0LL){
  w.slope_n=r.c.n*r.m.n;w.slope_d=r.c.d*r.m.d;
  w.line_n=(r.y*r.m.d)*r.c.d-(r.x*r.m.n)*r.c.n;
  w.line_d=(r.d*r.m.d)*r.c.d;w.line_available=true;
  w.line_member=(r.y*r.m.d)*r.c.d==(r.x*r.m.n)*r.c.n;
  w.intersection=w.circle_member&&w.line_member;
 }
 return w;
}
struct Params {Rat m,c;};
constexpr Params params[]={
 {{0LL,0LL},{1LL,1LL}},{{1LL,1LL},{0LL,0LL}},{{0LL,0LL},{0LL,0LL}},
 {{0LL,1LL},{1LL,1LL}},{{1LL,1LL},{0LL,1LL}},{{0LL,1LL},{0LL,0LL}},
 {{3LL,4LL},{1LL,1LL}},{{-3LL,4LL},{1LL,1LL}},{{3LL,2LL},{1LL,2LL}},
 {{1LL,1LL},{1LL,1LL}},{{-1LL,1LL},{-1LL,1LL}},{{4LL,3LL},{1LL,1LL}},
 {{B,B},{B,B}},{{-B,1LL},{B,1LL}},{{1LL,B},{1LL,B}},
 {{B,1LL},{B,1LL}}
};
constexpr Report base26(W x,W y,W radius,W d,Params k,Units u,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,15ULL,x,y,radius,d,k.m,k.c,u};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.circle_source=MAX-2ULL;
 r.line_source=MAX-3ULL;r.point_source=MAX-4ULL;}
 else if(p==2ULL){r.cycle=r.circle_source;r.protocol=r.line_source;}
 return r;
}
constexpr Witness seed26(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return oracle26(base26(4LL,3LL,5LL,1LL,params[6],Units::compatible,0ULL));
 auto w=seed26(1ULL);w.original.point_source=0ULL;w.original.x=LO;w.line_n=HI;
 return w;
}
constexpr bool challenge26(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed26(k);auto out=prior;
 if(project26(r,out)!=ok||!eq26(r,original))return false;
 return ok?eq26(out,oracle26(r)):eq26(out,prior);
}
constexpr bool flags26() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(challenge26(base26(4LL,3LL,5LL,1LL,params[6],Units::compatible,0ULL),0ULL,true));
static_assert(challenge26(base26(-4LL,-3LL,5LL,2LL,params[6],Units::compatible,1ULL),2ULL,true));
static_assert(challenge26(base26(0LL,0LL,0LL,1LL,params[0],Units::compatible,2ULL),1ULL,true));
static_assert(flags26());
bool lattice26() noexcept {
 U calls=0ULL;
 constexpr W radii[]={0LL,1LL,5LL,7LL};
 for(W x=-5LL;x<=5LL;++x)for(W y=-5LL;y<=5LL;++y)
 for(W r:radii)for(W d=1LL;d<=2LL;++d)for(const auto k:params)
 for(U u=0ULL;u<3ULL;++u)for(U p=0ULL;p<3ULL;++p)for(U s=0ULL;s<3ULL;++s){
  if(!challenge26(base26(x,y,r,d,k,static_cast<Units>(u),p),s,true))return false;
  ++calls;
 }
 return calls==418176ULL;
}
struct Case {W x,y,r,d;U param;Units u;bool circle,available,line,both;};
constexpr Case cases[]={
 {4LL,3LL,5LL,1LL,6ULL,Units::compatible,true,true,true,true},
 {-4LL,-3LL,5LL,1LL,6ULL,Units::compatible,true,true,true,true},
 {4LL,-3LL,5LL,1LL,7ULL,Units::compatible,true,true,true,true},
 {-4LL,3LL,5LL,1LL,7ULL,Units::compatible,true,true,true,true},
 {8LL,6LL,10LL,2LL,8ULL,Units::compatible,true,true,true,true},
 {0LL,5LL,5LL,1LL,6ULL,Units::compatible,true,true,false,false},
 {4LL,3LL,6LL,1LL,6ULL,Units::compatible,false,true,true,false},
 {5LL,0LL,5LL,1LL,3ULL,Units::compatible,true,true,true,true},
 {-5LL,0LL,5LL,1LL,4ULL,Units::compatible,true,true,true,true},
 {0LL,0LL,0LL,1LL,6ULL,Units::compatible,true,true,true,true},
 {0LL,0LL,0LL,1LL,0ULL,Units::compatible,true,false,false,false},
 {5LL,0LL,5LL,1LL,5ULL,Units::compatible,true,false,false,false},
 {4LL,3LL,5LL,1LL,6ULL,Units::unknown,true,false,false,false},
 {4LL,3LL,5LL,1LL,6ULL,Units::incompatible,true,false,false,false},
 {1LL,1LL,1LL,1LL,9ULL,Units::compatible,false,true,true,false},
 {0LL,1LL,1LL,1LL,9ULL,Units::compatible,true,true,false,false},
 {B,B,B,B,12ULL,Units::compatible,false,true,true,false},
 {B,B,B,1LL,13ULL,Units::compatible,false,true,false,false},
 {-B,B,B,B,15ULL,Units::compatible,false,true,false,false}
};
bool literal26() noexcept {
 U calls=0ULL;
 for(const auto c:cases)for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto r=base26(c.x,c.y,c.r,c.d,params[c.param],c.u,p);auto w=seed26(k);
  if(!project26(r,w)||!eq26(w,oracle26(r))||w.circle_member!=c.circle||
  w.line_available!=c.available||w.line_member!=c.line||w.intersection!=c.both)return false;
  ++calls;
 }
 return calls==171ULL;
}
bool malformed26() noexcept {
 constexpr W values[]={LO,-B-1LL,-B,-1LL,0LL,1LL,B,B+1LL,HI};
 U calls=0ULL,yes=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  for(U f=0ULL;f<8ULL;++f)for(W v:values){
   auto r=base26(4LL,3LL,5LL,1LL,params[6],Units::compatible,p);
   W* const fields[]={&r.x,&r.y,&r.r,&r.d,&r.m.n,&r.m.d,&r.c.n,&r.c.d};
   *fields[f]=v;
   const bool ok=f==2ULL?v>=0LL&&v<=B:
    (f==3ULL||f==5ULL||f==7ULL)?v>=1LL&&v<=B:v>=-B&&v<=B;
   if(!challenge26(r,k,ok))return false;++calls;if(ok)++yes;
  }
  for(U f=0ULL;f<10ULL;++f){
   auto r=base26(4LL,3LL,5LL,1LL,params[6],Units::compatible,p);
   U* const ids[]={&r.cycle,&r.protocol,&r.circle_source,&r.line_source,&r.point_source};
   if(f<5ULL)*ids[f]=0ULL;
   else if(f==5ULL)r.line_source=r.circle_source;
   else if(f==6ULL)r.point_source=r.circle_source;
   else if(f==7ULL)r.point_source=r.line_source;
   else r.units=static_cast<Units>(f==8ULL?3ULL:MAX);
   if(!challenge26(r,k,false))return false;++calls;
  }
 }
 return calls==738ULL&&yes==261ULL;
}
bool sequence26() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed26(k);const auto a=base26(4LL,3LL,5LL,1LL,params[6],Units::compatible,p);
  if(!project26(a,w)||!eq26(w,oracle26(a)))return false;++calls;
  auto bad=a;bad.d=0LL;const auto prior=w;
  if(project26(bad,w)||!eq26(w,prior))return false;++calls;
  auto unknown=a;unknown.m={};if(!project26(unknown,w)||!eq26(w,oracle26(unknown))||
  w.line_available||w.intersection)return false;++calls;
  auto other=a;other.y=-3LL;if(!project26(other,w)||!eq26(w,oracle26(other))||
  !w.circle_member||w.line_member)return false;++calls;
  if(!project26(a,w)||!eq26(w,prior))return false;++calls;
 }
 return calls==45ULL;
}
}
int main(){
 if(!flags26())return 1;
 if(!lattice26())return 2;
 if(!literal26())return 3;
 if(!malformed26())return 4;
 if(!sequence26())return 5;
 return flags26()?0:6;
}
