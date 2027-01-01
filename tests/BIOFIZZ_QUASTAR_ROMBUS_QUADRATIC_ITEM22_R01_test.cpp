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
constexpr W HI=9223372036854775807LL,LO=-HI-1LL;
constexpr U MAX=~0ULL;
constexpr W LIMIT=10000000LL;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
// Raw common-denominator rational coordinates; no reduction or rounding.
// This conservative arithmetic envelope is a LAB choice, not geometry.
static_assert(LIMIT<=HI/10121LL/LIMIT);
enum class Location:U {none=0ULL,center=1ULL,interior=2ULL,edge=3ULL,vertex=4ULL,exterior=5ULL};
struct Report {U cycle{},protocol{},geometry_source{},point_source{};W x{},y{},d{};};
struct Witness {
 Report original{};
 W linear{},quadratic{},factor_left{},factor_right{};
 W signed_edge[4]{};
 U segment_mask{};
 Location location{};
 bool x_domain{},y_domain{},quadratic_zero{},extraneous{},boundary{};
};
constexpr bool eq22(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.geometry_source==b.geometry_source&&
 a.point_source==b.point_source&&a.x==b.x&&a.y==b.y&&a.d==b.d;
}
constexpr bool eq22(const Witness& a,const Witness& b) noexcept {
 if(!eq22(a.original,b.original)||a.linear!=b.linear||a.quadratic!=b.quadratic||
 a.factor_left!=b.factor_left||a.factor_right!=b.factor_right||
 a.segment_mask!=b.segment_mask||a.location!=b.location||
 a.x_domain!=b.x_domain||a.y_domain!=b.y_domain||a.quadratic_zero!=b.quadratic_zero||
 a.extraneous!=b.extraneous||a.boundary!=b.boundary)return false;
 for(U i=0ULL;i<4ULL;++i)if(a.signed_edge[i]!=b.signed_edge[i])return false;
 return true;
}
constexpr W abs22(W x) noexcept {return x<0LL?-x:x;}
constexpr bool project22(const Report& in,Witness& out) noexcept {
 if(!in.cycle||!in.protocol||!in.geometry_source||!in.point_source||
 in.geometry_source==in.point_source||in.d<1LL||in.d>LIMIT||
 in.x<-LIMIT||in.x>LIMIT||in.y<-LIMIT||in.y>LIMIT)return false;
 const W x=in.x,y=in.y,d=in.d,a=abs22(x),b=abs22(y);
 Witness w{};w.original=in;
 // Numerators of the residuals; denominators d and d*d remain exact.
 w.linear=4LL*a+3LL*b-96LL*d;
 w.quadratic=9LL*y*y-16LL*x*x+768LL*a*d-9216LL*d*d;
 w.factor_left=3LL*b-(96LL*d-4LL*a);
 w.factor_right=3LL*b+(96LL*d-4LL*a);
 w.signed_edge[0]=4LL*x+3LL*y-96LL*d; // NE
 w.signed_edge[1]=-4LL*x+3LL*y-96LL*d; // NW
 w.signed_edge[2]=-4LL*x-3LL*y-96LL*d; // SW
 w.signed_edge[3]=4LL*x-3LL*y-96LL*d; // SE
 if(x>=0LL&&y>=0LL&&!w.signed_edge[0])w.segment_mask|=1ULL;
 if(x<=0LL&&y>=0LL&&!w.signed_edge[1])w.segment_mask|=2ULL;
 if(x<=0LL&&y<=0LL&&!w.signed_edge[2])w.segment_mask|=4ULL;
 if(x>=0LL&&y<=0LL&&!w.signed_edge[3])w.segment_mask|=8ULL;
 w.x_domain=a<=24LL*d;w.y_domain=b<=32LL*d;
 w.quadratic_zero=w.quadratic==0LL;
 w.boundary=w.linear==0LL;
 w.extraneous=w.quadratic_zero&&!w.x_domain;
 w.location=!x&&!y?Location::center:w.linear<0LL?Location::interior:
 w.linear>0LL?Location::exterior:!x||!y?Location::vertex:Location::edge;
 out=w;return true;
}
constexpr Report report22(W x,W y,W d,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,x,y,d};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.geometry_source=MAX-2ULL;r.point_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.geometry_source;r.protocol=r.point_source;}
 return r;
}
// Literal seed, including a deliberately malformed stale witness.
constexpr Witness seed22(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {report22(24LL,0LL,1LL,1ULL),0LL,0LL,0LL,0LL,
 {0LL,-192LL,-192LL,0LL},9ULL,Location::vertex,true,true,true,false,true};
 return {report22(LO,HI,0LL,2ULL),LO,HI,LO,HI,{HI,LO,0LL,1LL},
 MAX,Location::exterior,true,true,true,true,true};
}
constexpr bool flags22() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
// Independent signed segment parameterization. Coordinates in numerator space.
// Interior iff all four supporting half-plane residuals are negative.
constexpr Witness oracle22(const Report& r) noexcept {
 const W x=r.x,y=r.y,d=r.d;
 const W a=x<0LL?-x:x,b=y<0LL?-y:y;
 Witness w{};w.original=r;
 const W t=96LL*d;
 const W z[4]={4LL*x+3LL*y,-4LL*x+3LL*y,-4LL*x-3LL*y,4LL*x-3LL*y};
 W maximum=z[0];bool inside=true;
 for(U i=0ULL;i<4ULL;++i){
  w.signed_edge[i]=z[i]-t;
  if(z[i]>maximum)maximum=z[i];
  if(z[i]>=t)inside=false;
 }
 // Segment bounds, independent of the candidate's quadrant-only masks.
 if(x>=0LL&&x<=24LL*d&&y>=0LL&&y<=32LL*d&&z[0]==t)w.segment_mask|=1ULL;
 if(x<=0LL&&x>=-24LL*d&&y>=0LL&&y<=32LL*d&&z[1]==t)w.segment_mask|=2ULL;
 if(x<=0LL&&x>=-24LL*d&&y<=0LL&&y>=-32LL*d&&z[2]==t)w.segment_mask|=4ULL;
 if(x>=0LL&&x<=24LL*d&&y<=0LL&&y>=-32LL*d&&z[3]==t)w.segment_mask|=8ULL;
 w.linear=maximum-t;
 w.factor_left=w.linear;
 w.factor_right=3LL*b+t-4LL*a;
 w.quadratic=w.factor_left*w.factor_right;
 w.x_domain=a<=24LL*d;w.y_domain=b<=32LL*d;
 w.boundary=w.segment_mask!=0ULL;
 w.quadratic_zero=w.factor_left==0LL||w.factor_right==0LL;
 w.extraneous=w.quadratic_zero&&!w.boundary;
 const bool vertex=(a==24LL*d&&!y)||(b==32LL*d&&!x);
 w.location=!x&&!y?Location::center:vertex?Location::vertex:
 w.boundary?Location::edge:inside?Location::interior:Location::exterior;
 return w;
}
constexpr bool challenge22(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed22(k);auto out=prior;
 if(project22(r,out)!=ok||!eq22(r,original))return false;
 if(!ok)return eq22(out,prior);
 const auto want=oracle22(r);
 if(!eq22(out,want))return false;
 return out.boundary==(out.quadratic_zero&&out.x_domain)&&
 out.boundary==(out.segment_mask!=0ULL)&&
 out.extraneous==(out.quadratic_zero&&!out.boundary)&&
 (!out.boundary||out.y_domain);
}
static_assert(challenge22(report22(3LL,28LL,1LL,0ULL),0ULL,true));
static_assert(challenge22(report22(27LL,4LL,1LL,0ULL),2ULL,true));
static_assert(challenge22(report22(LO,0LL,1LL,0ULL),1ULL,false));
static_assert(flags22());
bool lattice22() noexcept {
 U calls=0ULL;
 for(W d=1LL;d<=3LL;++d)for(W x=-40LL*d;x<=40LL*d;++x)
 for(W y=-48LL*d;y<=48LL*d;++y)
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  if(!challenge22(report22(x,y,d,p),k,true))return false;++calls;
 }
 return calls==977211ULL;
}
struct Case {W x,y,d;Location loc;U mask;bool quad,extra;};
constexpr Case edges[]={
 {0LL,0LL,1LL,Location::center,0ULL,false,false},
 {0LL,32LL,1LL,Location::vertex,3ULL,true,false},
 {24LL,0LL,1LL,Location::vertex,9ULL,true,false},
 {0LL,-32LL,1LL,Location::vertex,12ULL,true,false},
 {-24LL,0LL,1LL,Location::vertex,6ULL,true,false},
 {3LL,28LL,1LL,Location::edge,1ULL,true,false},
 {-3LL,28LL,1LL,Location::edge,2ULL,true,false},
 {-3LL,-28LL,1LL,Location::edge,4ULL,true,false},
 {3LL,-28LL,1LL,Location::edge,8ULL,true,false},
 {27LL,4LL,1LL,Location::exterior,0ULL,true,true},
 {-27LL,4LL,1LL,Location::exterior,0ULL,true,true},
 {-27LL,-4LL,1LL,Location::exterior,0ULL,true,true},
 {27LL,-4LL,1LL,Location::exterior,0ULL,true,true},
 {3LL,60LL,2LL,Location::edge,1ULL,true,false},
 {51LL,4LL,2LL,Location::exterior,0ULL,true,true},
 {24LL,1LL,1LL,Location::exterior,0ULL,false,false},
 {23LL,0LL,1LL,Location::interior,0ULL,false,false},
 {0LL,33LL,1LL,Location::exterior,0ULL,false,false},
 {LIMIT,-LIMIT,LIMIT,Location::interior,0ULL,false,false},
 {LIMIT,LIMIT,1LL,Location::exterior,0ULL,false,false},
 {-LIMIT,-LIMIT,1LL,Location::exterior,0ULL,false,false}
};
bool cases22() noexcept {
 U calls=0ULL;
 for(const auto c:edges)for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto r=report22(c.x,c.y,c.d,p);auto w=seed22(k);
  if(!project22(r,w)||!eq22(w,oracle22(r))||w.location!=c.loc||
  w.segment_mask!=c.mask||w.quadratic_zero!=c.quad||w.extraneous!=c.extra)return false;
  ++calls;
 }
 return calls==189ULL;
}
bool malformed22() noexcept {
 constexpr W values[]={LO,-LIMIT-1LL,-LIMIT,-1LL,0LL,1LL,LIMIT,LIMIT+1LL,HI};
 U calls=0ULL,yes=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  for(U f=0ULL;f<3ULL;++f)for(W v:values){
   auto r=report22(3LL,28LL,1LL,p);W* const fields[]={&r.x,&r.y,&r.d};
   *fields[f]=v;const bool ok=f==2ULL?v>=1LL&&v<=LIMIT:v>=-LIMIT&&v<=LIMIT;
   if(!challenge22(r,k,ok))return false;++calls;if(ok)++yes;
  }
  for(U f=0ULL;f<5ULL;++f){
   auto r=report22(3LL,28LL,1LL,p);
   U* const fields[]={&r.cycle,&r.protocol,&r.geometry_source,&r.point_source};
   if(f<4ULL)*fields[f]=0ULL;else r.point_source=r.geometry_source;
   if(!challenge22(r,k,false))return false;++calls;
  }
 }
 return calls==288ULL&&yes==108ULL;
}
bool sequence22() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U q=0ULL;q<3ULL;++q){
  auto w=seed22(2ULL);const auto a=report22(3LL,28LL,1LL,p),b=report22(27LL,4LL,1LL,q);
  if(!project22(a,w)||!eq22(w,oracle22(a)))return false;++calls;
  auto bad=b;bad.d=0LL;const auto prior=w;
  if(project22(bad,w)||!eq22(w,prior))return false;++calls;
  if(!project22(b,w)||!eq22(w,oracle22(b))||!w.extraneous||w.boundary)return false;++calls;
 }
 return calls==27ULL;
}
}
int main(){
 if(!flags22())return 1;
 if(!lattice22())return 2;
 if(!cases22())return 3;
 if(!malformed22())return 4;
 if(!sequence22())return 5;
 return flags22()?0:6;
}
