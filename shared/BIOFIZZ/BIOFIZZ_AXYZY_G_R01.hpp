/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../precision_rounding_policy_001.hpp"
// BIOFIZZ educational mathematics, separate from CROWN electrical and FICTION.
// A X Y Z Y G is record order, not the X -> Z -> Y execution order.
// No Vec9a ABI alias, biological inference, hardware, network or scheduling claim.
namespace GLONASS::BIOFIZZ::AXYZY_G_R01 {
using L=long long;
using U=unsigned long long;
static_assert(sizeof(L)==8 && sizeof(U)==8);
inline constexpr L SCALE=256, STEP=16, QMAX=256, MAX=4194304;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class CASE:unsigned {FG,GF,HF,FH,HG,GH,FGH,HGF};
enum class MODE:unsigned {GOLDEN,VAMPIRE};
enum class OP:unsigned {ID,F,G,H};
enum class BRANCH:int {NEGATIVE=-1,ZERO=0,POSITIVE=1,NONE=2};
struct A_SEED {CASE kind{};L q16{};U source{},route{},revision{},protocol{};};
struct G_WITNESS {
 BRANCH branch=BRANCH::NONE;
 U head{},tail{};
 L level{},residual{},recovered_q16{},first{},second{};
};
struct RECORD {A_SEED A{};L X{},Y1{},Z{},Y2{};G_WITNESS G{};};
struct PATH {OP op[3];};
inline constexpr PATH paths[8]={
 {{OP::G,OP::F,OP::ID}},{{OP::F,OP::G,OP::ID}},
 {{OP::F,OP::H,OP::ID}},{{OP::H,OP::F,OP::ID}},
 {{OP::G,OP::H,OP::ID}},{{OP::H,OP::G,OP::ID}},
 {{OP::H,OP::G,OP::F}},{{OP::F,OP::G,OP::H}}
};
constexpr bool valid(A_SEED a) noexcept {
 return unsigned(a.kind)<8 && a.q16>=-QMAX && a.q16<=QMAX &&
  a.source && a.route && a.revision && a.protocol;
}
constexpr bool bounded(L x) noexcept {return x>=-MAX && x<=MAX;}
constexpr BRANCH sign(L x) noexcept {
 return x<0?BRANCH::NEGATIVE:x>0?BRANCH::POSITIVE:BRANCH::ZERO;
}
constexpr bool same(A_SEED a,A_SEED b) noexcept {
 return a.kind==b.kind && a.q16==b.q16 && a.source==b.source &&
  a.route==b.route && a.revision==b.revision && a.protocol==b.protocol;
}
constexpr bool same(const RECORD& a,const RECORD& b) noexcept {
 return same(a.A,b.A)&&a.X==b.X&&a.Y1==b.Y1&&a.Z==b.Z&&a.Y2==b.Y2&&
  a.G.branch==b.G.branch&&a.G.head==b.G.head&&a.G.tail==b.G.tail&&
  a.G.level==b.G.level&&a.G.residual==b.G.residual&&
  a.G.recovered_q16==b.G.recovered_q16&&a.G.first==b.G.first&&a.G.second==b.G.second;
}
namespace detail {
struct STATE {L v{},d1=SCALE,d2{};BRANCH branch=BRANCH::NONE;};
constexpr bool advance(OP op,STATE& s) noexcept {
 if(!bounded(s.v)||!bounded(s.d1)||!bounded(s.d2))return false;
 STATE t=s;
 switch(op){
 case OP::ID:break;
 case OP::F:t.v=4*s.v-3*SCALE;t.d1=4*s.d1;t.d2=4*s.d2;break;
 case OP::G:t.v=2*s.v+6*SCALE;t.d1=2*s.d1;t.d2=2*s.d2;break;
 case OP::H:{
  if(s.branch!=BRANCH::NONE||s.v<-32768||s.v>32768)return false;
  const L v=s.v*s.v,b=2*s.v*s.d1,c=2*s.d1*s.d1+2*s.v*s.d2;
  if(v%SCALE||b%SCALE||c%SCALE)return false;
  t={v/SCALE,b/SCALE,c/SCALE,sign(s.v)};break;
 }
 default:return false;
 }
 if(!bounded(t.v)||!bounded(t.d1)||!bounded(t.d2))return false;
 s=t;return true;
}
constexpr bool reverse(OP op,L& v,BRANCH b) noexcept {
 if(!bounded(v))return false;
 L x=v;
 switch(op){
 case OP::ID:break;
 case OP::F:if((v+3*SCALE)%4)return false;x=(v+3*SCALE)/4;break;
 case OP::G:if((v-6*SCALE)%2)return false;x=(v-6*SCALE)/2;break;
 case OP::H:{
  if(v<0||b==BRANCH::NONE)return false;
  const L target=v*SCALE;
  L lo=0,hi=32768;
  while(lo<hi){const L mid=(lo+hi+1)/2;if(mid*mid<=target)lo=mid;else hi=mid-1;}
  if(lo*lo!=target)return false;
  if(lo==0){if(b!=BRANCH::ZERO)return false;x=0;}
  else if(b==BRANCH::NEGATIVE)x=-lo;
  else if(b==BRANCH::POSITIVE)x=lo;
  else return false;
  break;
 }
 default:return false;
 }
 if(!bounded(x))return false;
 v=x;return true;
}
// Canonical nearest-odd midpoint helper. Preserve exact grid numerator via residual.
// y has scale 256; code k represents k/16, head/tail are |y| div/mod 16.
constexpr bool finish(RECORD& r,STATE s) noexcept {
 if(!bounded(r.Y1)||!bounded(s.d1)||!bounded(s.d2))return false;
 const U m=U(r.Y1<0?-r.Y1:r.Y1),head=m/U(STEP),tail=m%U(STEP);
 const L magnitude=L(head+(swe::precision_rounding_policy_001::nearest_odd_up(head,tail,U(STEP))?1u:0u));
 const L k=r.Y1<0?-magnitude:magnitude,residual=r.Y1-k*STEP;
 if(residual<-8||residual>8)return false;
 r.Y2=k*STEP+residual;
 L v=r.Y2;
 const auto path=paths[unsigned(r.A.kind)];
 for(unsigned i=3;i>0;--i)if(!reverse(path.op[i-1],v,s.branch))return false;
 if(v%16||v/16!=r.A.q16)return false;
 r.G={s.branch,head,tail,k,residual,v/16,s.d1,s.d2};
 return r.Y1==r.Y2;
}
// VAMPIRE: serial dependency order; derivatives propagated by the chain rule.
constexpr bool serial(RECORD& r) noexcept {
 STATE s{16*r.A.q16};
 const auto p=paths[unsigned(r.A.kind)];
 if(!advance(p.op[0],s))return false;
 r.X=s.v;
 if(!advance(p.op[1],s))return false;
 r.Z=s.v;
 if(!advance(p.op[2],s))return false;
 r.Y1=s.v;
 return finish(r,s);
}
// GOLDEN: independent closed-form X,Z,Y and analytic derivatives from A.
// Parallel-eligible evaluation graph only; this implementation launches no workers.
constexpr bool direct(RECORD& r) noexcept {
 const L q=r.A.q16,a=16*q,s=q*q,f=4*a-3*SCALE,g=2*a+6*SCALE;
 const L fs=(4*q-48)*(4*q-48),gs=(2*q+96)*(2*q+96);
 L c2=0,c1=0;BRANCH b=BRANCH::NONE;
 switch(r.A.kind){
 case CASE::FG:r.X=g;r.Z=8*a+21*SCALE;r.Y1=r.Z;c1=8;break;
 case CASE::GF:r.X=f;r.Z=8*a;r.Y1=r.Z;c1=8;break;
 case CASE::HF:r.X=f;r.Z=fs;r.Y1=fs;c2=16;c1=-24;b=sign(f);break;
 case CASE::FH:r.X=s;r.Z=4*s-3*SCALE;r.Y1=4*s-3*SCALE;c2=4;b=sign(q);break;
 case CASE::HG:r.X=g;r.Z=gs;r.Y1=gs;c2=4;c1=24;b=sign(g);break;
 case CASE::GH:r.X=s;r.Z=2*s+6*SCALE;r.Y1=2*s+6*SCALE;c2=2;b=sign(q);break;
 case CASE::FGH:r.X=s;r.Z=2*s+6*SCALE;r.Y1=8*s+21*SCALE;c2=8;b=sign(q);break;
 case CASE::HGF:r.X=f;r.Z=8*a;r.Y1=64*s;c2=64;b=sign(q);break;
 default:return false;
 }
 return finish(r,{r.Y1,2*c2*a+c1*SCALE,2*c2*SCALE,b});
}
} // detail
constexpr bool evaluate(MODE mode,A_SEED a,RECORD& out) noexcept {
 if(!valid(a)||unsigned(mode)>1)return false;
 RECORD r{};r.A=a;
 if(!(mode==MODE::GOLDEN?detail::direct(r):detail::serial(r)))return false;
 out=r;return true;
}
// Independent expected A required. Exact semantic verification, not authentication.
constexpr bool verify(A_SEED expected,const RECORD& observed) noexcept {
 RECORD a{},b{};
 return evaluate(MODE::GOLDEN,expected,a)&&evaluate(MODE::VAMPIRE,expected,b)&&
  same(a,b)&&same(a,observed);
}
constexpr bool fixture() noexcept {
 RECORD a{},b{};
 constexpr A_SEED q{CASE::HG,-64,1,2,3,4};
 if(!evaluate(MODE::GOLDEN,q,a)||!evaluate(MODE::VAMPIRE,q,b)||!same(a,b)||
  a.X!=-512||a.Z!=1024||a.Y1!=1024||a.Y2!=1024||
  a.G.branch!=BRANCH::NEGATIVE||a.G.recovered_q16!=-64||
  a.G.first!=-2048||a.G.second!=2048||!verify(q,a))return false;
 b.G.branch=BRANCH::POSITIVE;
 if(verify(q,b))return false;
 auto bad=q;bad.q16=257;
 if(evaluate(MODE::GOLDEN,bad,a)||!verify(q,a))return false;
 return true;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::AXYZY_G_R01
