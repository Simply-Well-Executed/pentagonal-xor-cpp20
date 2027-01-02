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
static_assert(B<=HI/2LL/B&&B<=HI/4LL);
// Geometric reference only: radius a/d, signed pitch p/d per full turn,
// q/4 turns, winding s in {-1,+1}. No physical self-winding operator.
enum class Shape:U { absent=0ULL,constant=1ULL,axis=2ULL,circle=3ULL,helix=4ULL };
struct Report {U cycle{},protocol{},axis{},source{};W a{},p{},q{},d{},s{};};
struct Witness {
 Report original{};W x{},y{},xy_d{},z{},z_d{},radius_sq{},turn_dz{};
 Shape shape{};bool winding_visible{},physical_verified{};
};
constexpr bool eq28(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.axis==b.axis&&a.source==b.source&&
 a.a==b.a&&a.p==b.p&&a.q==b.q&&a.d==b.d&&a.s==b.s;
}
constexpr bool eq28(const Witness& a,const Witness& b) noexcept {
 return eq28(a.original,b.original)&&a.x==b.x&&a.y==b.y&&a.xy_d==b.xy_d&&
 a.z==b.z&&a.z_d==b.z_d&&a.radius_sq==b.radius_sq&&a.turn_dz==b.turn_dz&&
 a.shape==b.shape&&a.winding_visible==b.winding_visible&&a.physical_verified==b.physical_verified;
}
constexpr bool project28(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.axis||!r.source||r.axis==r.source||
 r.a<0LL||r.a>B||r.p<-B||r.p>B||r.q<-B||r.q>B||r.d<1LL||r.d>B||
 (r.s!=-1LL&&r.s!=1LL))return false;
 Witness w{};w.original=r;
 W j=r.q%4LL;if(j<0LL)j+=4LL;
 constexpr W cx[]={1LL,0LL,-1LL,0LL},sy[]={0LL,1LL,0LL,-1LL};
 w.x=r.a*cx[U(j)];w.y=r.s*r.a*sy[U(j)];w.xy_d=r.d;
 w.z=r.p*r.q;w.z_d=4LL*r.d;w.radius_sq=r.a*r.a;
 w.turn_dz=4LL*r.p; // axial displacement numerator for one positive parameter turn
 w.winding_visible=r.a!=0LL;
 w.shape=r.a?(r.p?Shape::helix:Shape::circle):(r.p?Shape::axis:Shape::constant);
 out=w;return true;
}
// Independent quarter-turn table uses signed azimuth s*q and magnitude,
// with reverse ordering for negative phase. z retains its raw fraction.
constexpr Witness oracle28(const Report& r) noexcept {
 Witness w{};w.original=r;
 const W t=r.s*r.q;
 const U j=U(t<0LL?-t:t)%4ULL;
 const W ysign=t<0LL?-1LL:1LL;
 switch(j){
 case 0ULL:w.x=r.a;break;
 case 1ULL:w.y=ysign*r.a;break;
 case 2ULL:w.x=-r.a;break;
 default:w.y=-ysign*r.a;break;
 }
 w.xy_d=r.d;w.z=r.q*r.p;w.z_d=r.d+r.d+r.d+r.d;
 w.radius_sq=w.x*w.x+w.y*w.y;w.turn_dz=r.p+r.p+r.p+r.p;
 w.winding_visible=r.a>0LL;
 if(!r.a&&!r.p)w.shape=Shape::constant;
 else if(!r.a)w.shape=Shape::axis;
 else if(!r.p)w.shape=Shape::circle;
 else w.shape=Shape::helix;
 return w;
}
constexpr Report base28(W a,W p,W q,W d,W s,U k) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,a,p,q,d,s};
 if(k==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.axis=MAX-2ULL;r.source=MAX-3ULL;}
 else if(k==2ULL){r.cycle=r.axis;r.protocol=r.source;}
 return r;
}
constexpr Witness seed28(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base28(3LL,5LL,1LL,2LL,1LL,0ULL),0LL,3LL,2LL,5LL,8LL,
 9LL,20LL,Shape::helix,true,false};
 return {base28(LO,HI,LO,0LL,0LL,2ULL),LO,HI,0LL,HI,LO,LO,HI,
 Shape::helix,true,true};
}
constexpr bool challenge28(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed28(k);auto w=prior;
 if(project28(r,w)!=ok||!eq28(r,original))return false;
 return ok?eq28(w,oracle28(r)):eq28(w,prior);
}
constexpr bool flags28() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
static_assert(challenge28(base28(3LL,5LL,-1LL,2LL,1LL,0ULL),2ULL,true));
static_assert(challenge28(base28(0LL,0LL,0LL,1LL,-1LL,1ULL),1ULL,true));
static_assert(challenge28(base28(LO,0LL,0LL,1LL,1LL,0ULL),2ULL,false));
static_assert(flags28());
constexpr W av[]={0LL,1LL,3LL,B};
constexpr W pv[]={-B,-3LL,-1LL,0LL,1LL,3LL,B};
constexpr W qv[]={-B,-B+1LL,-5LL,-4LL,-3LL,-2LL,-1LL,0LL,1LL,2LL,3LL,4LL,5LL,B-1LL,B};
constexpr W dv[]={1LL,2LL,3LL,B};
constexpr W sv[]={-1LL,1LL};
bool matrix28() noexcept {
 U calls=0ULL,classes[4]{};
 for(W a:av)for(W p:pv)for(W q:qv)for(W d:dv)for(W s:sv)
 for(U k=0ULL;k<3ULL;++k)for(U seed=0ULL;seed<3ULL;++seed){
  const auto r=base28(a,p,q,d,s,k);
  if(!challenge28(r,seed,true))return false;++calls;
  ++classes[!a?(!p?0ULL:1ULL):(!p?2ULL:3ULL)];
 }
 return calls==30240ULL&&classes[0]==1080ULL&&classes[1]==6480ULL&&
 classes[2]==3240ULL&&classes[3]==19440ULL;
}
bool malformed28() noexcept {
 constexpr W v[]={LO,-B-1LL,-B,-2LL,-1LL,0LL,1LL,2LL,B,B+1LL,HI};
 U calls=0ULL,yes=0ULL;
 for(U k=0ULL;k<3ULL;++k)for(U seed=0ULL;seed<3ULL;++seed){
  for(U f=0ULL;f<5ULL;++f)for(W x:v){
   auto r=base28(3LL,5LL,1LL,2LL,1LL,k);
   W* const fields[]={&r.a,&r.p,&r.q,&r.d,&r.s};*fields[f]=x;
   const bool ok=f==0ULL?x>=0LL&&x<=B:f==3ULL?x>=1LL&&x<=B:
    f==4ULL?x==-1LL||x==1LL:x>=-B&&x<=B;
   if(!challenge28(r,seed,ok))return false;++calls;if(ok)++yes;
  }
  for(U f=0ULL;f<5ULL;++f){
   auto r=base28(3LL,5LL,1LL,2LL,1LL,k);
   U* const ids[]={&r.cycle,&r.protocol,&r.axis,&r.source};
   if(f<4ULL)*ids[f]=0ULL;else r.source=r.axis;
   if(!challenge28(r,seed,false))return false;++calls;
  }
 }
 return calls==540ULL&&yes==207ULL;
}
bool symmetry28() noexcept {
 U calls=0ULL,periods=0ULL;
 for(W a:av)for(W p:pv)for(W q:qv)for(W d:dv)for(W s:sv)
 for(U k=0ULL;k<3ULL;++k){
  const auto r=base28(a,p,q,d,s,k);Witness w{},y{},z{},rev{},restored{};
  if(!project28(r,w)||!eq28(w,oracle28(r)))return false;++calls;
  auto my=r;my.s=-s;auto mz=r;mz.p=-p;
  auto reverse=r;reverse.s=-s;reverse.p=-p;reverse.q=-q;
  if(!project28(my,y)||!project28(mz,z)||!project28(reverse,rev))return false;calls+=3ULL;
  auto back=reverse;back.s=-back.s;back.p=-back.p;back.q=-back.q;
  if(!project28(back,restored)||!eq28(restored,w))return false;++calls;
  if(!eq28(y,oracle28(my))||!eq28(z,oracle28(mz))||!eq28(rev,oracle28(reverse)))return false;
  if(y.x!=w.x||y.y!=-w.y||y.z!=w.z||z.x!=w.x||z.y!=w.y||z.z!=-w.z||
   rev.x!=w.x||rev.y!=w.y||rev.z!=w.z||rev.radius_sq!=w.radius_sq||
   y.radius_sq!=w.radius_sq||z.radius_sq!=w.radius_sq||
   y.turn_dz!=w.turn_dz||z.turn_dz!=-w.turn_dz||rev.turn_dz!=-w.turn_dz)return false;
  constexpr W steps[]={-4LL,4LL};
  for(W step:steps){
   auto next=r;next.q+=step;
   if(next.q<-B||next.q>B)continue;
   Witness n{};
   if(!project28(next,n)||!eq28(n,oracle28(next)))return false;++calls;++periods;
   if(n.x!=w.x||n.y!=w.y||n.z-w.z!=(step>0LL?w.turn_dz:-w.turn_dz)||
    n.xy_d!=w.xy_d||n.z_d!=w.z_d||n.shape!=w.shape)return false;
  }
 }
 return calls==67872ULL&&periods==17472ULL;
}
bool transitions28() noexcept {
 U calls=0ULL;
 for(U k=0ULL;k<3ULL;++k)for(U seed=0ULL;seed<3ULL;++seed){
  auto w=seed28(seed);const auto h=base28(3LL,5LL,1LL,2LL,1LL,k);
  if(!project28(h,w)||!eq28(w,oracle28(h)))return false;++calls;
  auto bad=h;bad.q=LO;const auto prior=w;
  if(project28(bad,w)||!eq28(w,prior))return false;++calls;
  auto flat=h;flat.p=0LL;auto axis=h;axis.a=0LL;auto point=axis;point.p=0LL;
  if(!project28(flat,w)||!eq28(w,oracle28(flat)))return false;++calls;
  if(!project28(axis,w)||!eq28(w,oracle28(axis)))return false;++calls;
  if(!project28(point,w)||!eq28(w,oracle28(point)))return false;++calls;
  auto opposite=h;opposite.s=-1LL;opposite.p=-5LL;
  if(!project28(opposite,w)||!eq28(w,oracle28(opposite)))return false;++calls;
 }
 return calls==54ULL;
}
}
int main(){
 if(!flags28())return 1;
 if(!matrix28())return 2;
 if(!malformed28())return 3;
 if(!symmetry28())return 4;
 if(!transitions28())return 5;
 return flags28()?0:6;
}
