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
// Author-only smooth circular-helix family, fixed right-handed XYZ frame:
// r(t)=(a*cos(t),s*a*sin(t),b*t), a>=0, b signed, s in {-1,+1}.
// t increases in radians; a,b are abstract length units, not measured.
enum class State:U { absent=0ULL,positive=1ULL,negative=2ULL,zero=3ULL,undefined=4ULL };
struct Report {U cycle{},protocol{},axis{},source{};W a{},b{},s{};};
struct Witness {
 Report original{};W curvature_n{},torsion_n{},den{};
 State state{};bool available{};
};
constexpr bool equal24(const Report& a,const Report& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.axis==b.axis&&
 a.source==b.source&&a.a==b.a&&a.b==b.b&&a.s==b.s;
}
constexpr bool equal24(const Witness& a,const Witness& b) noexcept {
 return equal24(a.original,b.original)&&a.curvature_n==b.curvature_n&&
 a.torsion_n==b.torsion_n&&a.den==b.den&&a.state==b.state&&a.available==b.available;
}
constexpr bool project24(const Report& r,Witness& out) noexcept {
 if(!r.cycle||!r.protocol||!r.axis||!r.source||r.axis==r.source||
 r.a<0LL||r.a>B||r.b<-B||r.b>B||(r.s!=1LL&&r.s!=-1LL))return false;
 Witness w{};w.original=r;w.state=State::undefined;
 // At a=0 the curve is straight or constant; Frenet torsion undefined.
 // Do not apply the simplified helix quotient to the degenerate case.
 if(r.a){
  w.den=r.a*r.a+r.b*r.b;
  w.curvature_n=r.a;w.torsion_n=r.s*r.b;
  w.state=w.torsion_n>0LL?State::positive:w.torsion_n<0LL?State::negative:State::zero;
  w.available=true;
 }
 out=w;return true;
}
constexpr Report base24(W a,W b,W s,U p) noexcept {
 Report r{11ULL,12ULL,13ULL,14ULL,a,b,s};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.axis=MAX-2ULL;r.source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=r.axis;r.protocol=r.source;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.axis=0ULL;
 else if(p==6ULL)r.source=0ULL;
 else if(p==7ULL)r.source=r.axis;
 return r;
}
constexpr Witness seed24(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {base24(3LL,4LL,-1LL,0ULL),3LL,-4LL,25LL,State::negative,true};
 return {base24(LO,HI,0LL,5ULL),LO,HI,LO,State::positive,true};
}
// Independent oracle uses squared magnitude and sign classification,
// and literal undefined witness; no large derivative cross products.
constexpr Witness oracle24(const Report& r) noexcept {
 if(!r.a)return {r,0LL,0LL,0LL,State::undefined,false};
 const W m=r.b<0LL?-r.b:r.b;
 const bool negative=(r.b<0LL)!=(r.s<0LL);
 const W n=negative?-m:m;
 return {r,r.a,n,r.a*r.a+m*m,!m?State::zero:
 negative?State::negative:State::positive,true};
}
constexpr bool challenge24(const Report& r,U k,bool ok) noexcept {
 const auto original=r;const auto prior=seed24(k);auto out=prior;
 if(project24(r,out)!=ok||!equal24(r,original))return false;
 return ok?equal24(out,oracle24(r)):equal24(out,prior);
}
constexpr bool flags24() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED;
}
constexpr bool literals24() noexcept {
 Witness w{};
 if(!project24(base24(3LL,4LL,1LL,0ULL),w)||w.curvature_n!=3LL||
 w.torsion_n!=4LL||w.den!=25LL||w.state!=State::positive)return false;
 if(!project24(base24(3LL,4LL,-1LL,0ULL),w)||w.torsion_n!=-4LL||
 w.den!=25LL||w.state!=State::negative)return false;
 if(!project24(base24(3LL,0LL,1LL,0ULL),w)||!w.available||
 w.torsion_n||w.den!=9LL||w.state!=State::zero)return false;
 if(!project24(base24(0LL,4LL,1LL,0ULL),w)||w.available||
 w.den||w.state!=State::undefined)return false;
 if(!project24(base24(B,-B,-1LL,0ULL),w)||w.torsion_n!=B||
 w.den!=2000000000000000000LL)return false;
 return true;
}
static_assert(literals24());
static_assert(flags24());
static_assert(challenge24(base24(LO,0LL,1LL,0ULL),2ULL,false));
constexpr W av[]={LO,-1LL,0LL,1LL,3LL,24LL,B-1LL,B,B+1LL,HI};
constexpr W bv[]={LO,-B-1LL,-B,-B+1LL,-4LL,-1LL,0LL,1LL,4LL,B-1LL,B,B+1LL,HI};
constexpr W sv[]={LO,-2LL,-1LL,0LL,1LL,2LL,HI};
bool matrix24() noexcept {
 U calls=0ULL,yes=0ULL,no=0ULL,pos=0ULL,neg=0ULL,zero=0ULL,undef=0ULL;
 for(W a:av)for(W b:bv)for(W s:sv)for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const bool ok=p<3ULL&&a>=0LL&&a<=B&&b>=-B&&b<=B&&(s==-1LL||s==1LL);
  const auto r=base24(a,b,s,p);
  if(!challenge24(r,k,ok))return false;++calls;
  if(!ok){++no;continue;}++yes;
  if(!a)++undef;else if(!b)++zero;else if((s<0LL)==(b<0LL))++pos;else ++neg;
 }
 return calls==21840ULL&&yes==972ULL&&no==20868ULL&&
 pos==360ULL&&neg==360ULL&&zero==90ULL&&undef==162ULL;
}
// Spatial reflection y -> -y: flip s, preserve axis and axial advance.
// Reflection z -> -z: flip b in the fixed frame, same invariants.
// Parameter reversal is NOT either reflection: (s,b)->(-s,-b).
bool symmetry24() noexcept {
 U calls=0ULL,defined=0ULL,undef=0ULL;
 for(W a:av)if(a>=0LL&&a<=B)for(W b:bv)if(b>=-B&&b<=B)
 for(W s:sv)if(s==-1LL||s==1LL)for(U p=0ULL;p<3ULL;++p){
  const auto r=base24(a,b,s,p);Witness w{},y{},z{},both{},restored{};
  if(!project24(r,w)||!equal24(w,oracle24(r)))return false;++calls;
  auto ry=r;ry.s=-s;auto rz=r;rz.b=-b;auto rb=ry;rb.b=-b;
  if(!project24(ry,y)||!project24(rz,z)||!project24(rb,both))return false;
  calls+=3ULL;
  auto rr=ry;rr.s=-rr.s;
  if(!project24(rr,restored)||!equal24(restored,w))return false;++calls;
  if(!equal24(y,oracle24(ry))||!equal24(z,oracle24(rz))||!equal24(both,oracle24(rb)))return false;
  if(w.available){
   if(!y.available||!z.available||!both.available||y.den!=w.den||z.den!=w.den||
   both.den!=w.den||y.curvature_n!=w.curvature_n||z.curvature_n!=w.curvature_n||
   both.curvature_n!=w.curvature_n||y.torsion_n!=-w.torsion_n||
   z.torsion_n!=-w.torsion_n||both.torsion_n!=w.torsion_n)return false;
   ++defined;
  }else{
   if(y.available||z.available||both.available||y.state!=State::undefined||
   z.state!=State::undefined||both.state!=State::undefined)return false;
   ++undef;
  }
 }
 return calls==1620ULL&&defined==270ULL&&undef==54ULL;
}
bool transitions24() noexcept {
 U calls=0ULL;
 for(U p=0ULL;p<3ULL;++p)for(U k=0ULL;k<3ULL;++k){
  auto w=seed24(k);const auto positive=base24(3LL,4LL,1LL,p);
  if(!project24(positive,w)||!equal24(w,oracle24(positive)))return false;++calls;
  auto bad=positive;bad.b=LO;const auto prior=w;
  if(project24(bad,w)||!equal24(w,prior))return false;++calls;
  const auto flat=base24(3LL,0LL,1LL,p),line=base24(0LL,4LL,1LL,p),
   negative=base24(3LL,4LL,-1LL,p);
  if(!project24(flat,w)||!equal24(w,oracle24(flat)))return false;++calls;
  if(!project24(line,w)||!equal24(w,oracle24(line)))return false;++calls;
  if(!project24(negative,w)||!equal24(w,oracle24(negative)))return false;++calls;
 }
 return calls==45ULL;
}
}
int main(){
 if(!flags24()||!literals24())return 1;
 if(!matrix24())return 2;
 if(!symmetry24())return 3;
 if(!transitions24())return 4;
 return flags24()?0:5;
}
