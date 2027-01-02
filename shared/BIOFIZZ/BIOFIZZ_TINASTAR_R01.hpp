/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_AXYZY_G_R01.hpp"
#include "../CISTIRN_BIDI_PIPI_PING_R01.hpp"
// Local educational TINASTAR contract. A true inverse needs injectivity;
// symmetry can create collisions, but an involution itself is invertible.
// TIN stores a symbolic principal tangent argument and winding, not an
// approximation of tan. PiPi is a tagged data roundtrip, not mathematical pi.
namespace GLONASS::BIOFIZZ::TINASTAR_R01 {
namespace B=AXYZY_G_R01;
namespace P=SWE::CISTIRN::BIDI_PIPI_PING_R01;
using L=B::L;
using U=B::U;
enum class FORM:unsigned {Q13A,Q13B,Q13C,Q13D,Q13E,Q13F,Q14,IDENTITY,NEGATION,SQUARE,FGH,HGF,TAN};
enum class SLOT:unsigned {Y,Z};
enum class TYPE:unsigned {RATIONAL,TAN_SYMBOL,POLE};
enum class STATUS:unsigned {HOLD,CONTRADICTED,PASS,POLE,ANGLE_ONLY};
struct RATIO { L n{},d=1; };
struct VALUE {
 FORM form{}; SLOT slot{}; TYPE type{}; RATIO v{};
 B::BRANCH branch=B::BRANCH::NONE; L winding{};
};
struct SOURCE { P::A_SEED A{}; FORM form{}; SLOT slot{}; L q{}; };
// q is numerator on the 1/16 input grid, except TAN where q is integer degrees.
// Local extended profile: four unwrapped turns in either direction.
inline constexpr L LIMIT=4194304,ANGLE_LIMIT=1440;
constexpr L mag(L x) noexcept {return x<0?-x:x;} // bounded caller
constexpr bool ratio(L n,L d,RATIO& out) noexcept {
 if(n<-LIMIT||n>LIMIT||d<1||d>256)return false;
 L a=mag(n),b=d;
 while(b){const L t=a%b;a=b;b=t;}
 out={n/a,d/a};return true;
}
constexpr bool canonical(RATIO x) noexcept {
 RATIO y{};return ratio(x.n,x.d,y)&&x.n==y.n&&x.d==y.d;
}
constexpr bool same(VALUE a,VALUE b) noexcept {
 return a.form==b.form&&a.slot==b.slot&&a.type==b.type&&
 a.v.n==b.v.n&&a.v.d==b.v.d&&a.branch==b.branch&&a.winding==b.winding;
}
constexpr bool allowed(FORM f,SLOT s) noexcept {
 return unsigned(f)<=unsigned(FORM::TAN)&&unsigned(s)<=1&&
 (s==SLOT::Y||f==FORM::FGH||f==FORM::HGF);
}
constexpr bool valid(SOURCE s) noexcept {
 return s.A.source&&s.A.session&&s.A.generation&&s.A.route&&s.A.protocol&&
 allowed(s.form,s.slot)&&(s.form==FORM::TAN?(s.q>=-ANGLE_LIMIT&&s.q<=ANGLE_LIMIT):(s.q>=-256&&s.q<=256));
}
// y=(a*x+b)/d or y=a*x^2+b. Every selected stage has explicit semantics.
struct PLAN {L a,b,d;bool square;};
constexpr bool plan(FORM f,SLOT s,PLAN& out) noexcept {
 if(!allowed(f,s)||f==FORM::TAN)return false;
 constexpr PLAN affine[9]={{2,0,1,false},{1,-6,1,false},{1,0,3,false},
 {5,1,1,false},{2,0,7,false},{1,-2,6,false},{1,0,4,false},{1,0,1,false},{-1,0,1,false}};
 if(unsigned(f)<9){out=affine[unsigned(f)];return true;}
 if(f==FORM::SQUARE)out={1,0,1,true};
 else if(f==FORM::FGH)out=s==SLOT::Z?PLAN{2,6,1,true}:PLAN{8,21,1,true};
 else if(f==FORM::HGF)out=s==SLOT::Z?PLAN{8,0,1,false}:PLAN{64,0,1,true};
 else return false;
 return true;
}
constexpr bool forward(B::MODE mode,SOURCE s,VALUE& out) noexcept {
 if(!valid(s)||unsigned(mode)>1)return false;
 VALUE v{};v.form=s.form;v.slot=s.slot;
 if(s.form==FORM::TAN){
  const L r=(s.q%360+360)%360;
  if(r==90||r==270){
   // acos(0)=90 degrees exactly; sign of sine selects the upper/lower ray.
   // This is cosine-based angle recovery, NOT a finite tangent at a pole.
   v.type=TYPE::POLE;v.v={0,1};
   v.branch=r==90?B::BRANCH::POSITIVE:B::BRANCH::NEGATIVE;
   v.winding=(s.q-r)/360; // full turns at poles
  }else{
   const L alpha=(r+90)%180-90;
   v.type=TYPE::TAN_SYMBOL;v.v={alpha,1};
   v.winding=(s.q-alpha)/180; // half turns for finite tangent
  }
 }else{
  PLAN p{};if(!plan(s.form,s.slot,p))return false;
  if(s.form==FORM::FGH||s.form==FORM::HGF){
   B::RECORD a{};
   const B::CASE c=s.form==FORM::FGH?B::CASE::FGH:B::CASE::HGF;
   if(!B::evaluate(mode,{c,s.q,s.A.source,s.A.route,s.A.generation,s.A.protocol},a)||
    !ratio(s.slot==SLOT::Y?a.Y1:a.Z,256,v.v))return false;
  }else if(p.square){
   if(!ratio(p.a*s.q*s.q+256*p.b,256,v.v))return false;
  }else if(!ratio(p.a*s.q+16*p.b,16*p.d,v.v))return false;
  if(p.square)v.branch=B::sign(s.q);
 }
 out=v;return true;
}
// Symbolic ARCTAN for finite tan(alpha), exact ARCCOS(0) plus sine sign at poles.
// Full-turn and half-turn witnesses have distinct TYPE tags.
constexpr STATUS recover_angle(VALUE v,L& q) noexcept {
 if(v.form!=FORM::TAN||v.slot!=SLOT::Y||!canonical(v.v)||v.v.d!=1)
  return STATUS::HOLD;
 L t=0;STATUS s=STATUS::HOLD;
 if(v.type==TYPE::POLE){
  if(v.v.n!=0||v.winding<-4||v.winding>4)return s;
  if(v.branch==B::BRANCH::POSITIVE)t=90;
  else if(v.branch==B::BRANCH::NEGATIVE)t=360-90;
  else return s;
  t+=360*v.winding;s=STATUS::ANGLE_ONLY;
 }else if(v.type==TYPE::TAN_SYMBOL){
  if(v.branch!=B::BRANCH::NONE||v.v.n<-89||v.v.n>89||
     v.winding<-8||v.winding>8)return s;
  t=v.v.n+180*v.winding;s=STATUS::PASS;
 }else return s;
 if(t<-ANGLE_LIMIT||t>ANGLE_LIMIT)return STATUS::HOLD;
 q=t;return s;
}
// No original input is passed to inverse. At poles there is no real tangent
// output; angle-only recovery is separate and does not alter this destination.
constexpr STATUS inverse(VALUE v,L& q) noexcept {
 if(!allowed(v.form,v.slot)||!canonical(v.v))return STATUS::HOLD;
 L t=0;
 if(v.form==FORM::TAN){
  const auto s=recover_angle(v,t);
  if(s==STATUS::ANGLE_ONLY)return STATUS::POLE;
  if(s!=STATUS::PASS)return STATUS::HOLD;
 }else{
  if(v.type!=TYPE::RATIONAL||v.winding!=0)return STATUS::HOLD;
  PLAN p{};if(!plan(v.form,v.slot,p))return STATUS::HOLD;
  if(p.square){
   const L n=256*(v.v.n-p.b*v.v.d),d=p.a*v.v.d;
   if(n<0||n%d)return STATUS::HOLD;
   const L k=n/d;
   if(k>65536)return STATUS::HOLD;
   L lo=0,hi=256;
   while(lo<hi){const L m=(lo+hi+1)/2;if(m*m<=k)lo=m;else hi=m-1;}
   if(lo*lo!=k)return STATUS::HOLD;
   if(lo==0){if(v.branch!=B::BRANCH::ZERO)return STATUS::HOLD;}
   else if(v.branch==B::BRANCH::POSITIVE)t=lo;
   else if(v.branch==B::BRANCH::NEGATIVE)t=-lo;
   else return STATUS::HOLD;
  }else{
   if(v.branch!=B::BRANCH::NONE)return STATUS::HOLD;
   const L n=16*(p.d*v.v.n-p.b*v.v.d),d=p.a*v.v.d;
   if(n%d)return STATUS::HOLD;
   t=n/d;if(t<-256||t>256)return STATUS::HOLD;
  }
 }
 q=t;return STATUS::PASS;
}
// 9 x 6-byte fixed canonical record, using the existing BiDi transport.
// Each field: one sign byte, five magnitude bytes, little endian; no -0.
// Canonical fields: format, form, slot, type, numerator, denominator,
// square-branch, winding, reserved. Original input is NOT in this payload.
constexpr void put(P::FRAME& f,unsigned lane,L x) noexcept {
 U n=U(mag(x));const unsigned i=6*lane;
 f.data[i]=static_cast<unsigned char>(x<0?1:0);
 for(unsigned j=1;j<6;++j){f.data[i+j]=static_cast<unsigned char>(n&255u);n>>=8;}
}
constexpr bool get(const P::FRAME& f,unsigned lane,L& x) noexcept {
 const unsigned i=6*lane;U n=0;
 if(f.data[i]>1)return false;
 for(unsigned j=5;j>0;--j)n=(n<<8)|f.data[i+j];
 if(n>U(LIMIT)||(n==0&&f.data[i]))return false;
 x=f.data[i]?-L(n):L(n);return true;
}
constexpr bool pack(P::A_SEED a,VALUE v,P::FRAME& out) noexcept {
 L q=0;const auto s=inverse(v,q);
 if(s!=STATUS::PASS&&s!=STATUS::POLE)return false;
 P::FRAME f{a,P::TAG::MINZA_GROUPED,{}};
 if(!P::valid(f))return false;
 const L fields[9]={2,L(v.form),L(v.slot),L(v.type),v.v.n,v.v.d,L(v.branch),v.winding,0};
 for(unsigned i=0;i<9;++i)put(f,i,fields[i]);
 out=f;return true;
}
constexpr bool unpack(const P::FRAME& f,VALUE& out) noexcept {
 if(!P::valid(f)||f.tag!=P::TAG::MINZA_GROUPED)return false;
 L x[9]{};
 for(unsigned i=0;i<9;++i)if(!get(f,i,x[i]))return false;
 if(x[0]!=2||x[8]!=0||x[1]<0||x[1]>12||x[2]<0||x[2]>1||
    x[3]<0||x[3]>2||x[6]<-1||x[6]>2)return false;
 const VALUE v{static_cast<FORM>(x[1]),static_cast<SLOT>(x[2]),
  static_cast<TYPE>(x[3]),{x[4],x[5]},static_cast<B::BRANCH>(x[6]),x[7]};
 L q=0;const auto s=inverse(v,q);
 if(s!=STATUS::PASS&&s!=STATUS::POLE)return false;
 out=v;return true;
}
constexpr bool emit(B::MODE m,SOURCE a,P::FRAME& out) noexcept {
 VALUE v{};P::FRAME f{};
 return forward(m,a,v)&&pack(a.A,v,f)&&P::transform(f,out);
}
// PiPi requires separately supplied observed opposite-tag frame and expected A.
// Does not trust a copied result or authenticate source/session identifiers.
constexpr STATUS ping(SOURCE a,const P::FRAME& observed,L& recovered) noexcept {
 VALUE g{},v{},actual{};P::FRAME original{},restored{};
 if(!forward(B::MODE::GOLDEN,a,g)||!forward(B::MODE::VAMPIRE,a,v)||
    !same(g,v)||!pack(a.A,g,original)||!P::valid(observed))return STATUS::HOLD;
 const auto proof=P::ping(original,observed);
 if(proof.status==P::STATUS::HOLD)return STATUS::HOLD;
 if(proof.status!=P::STATUS::PASS)return STATUS::CONTRADICTED;
 if(!P::transform(observed,restored)||!unpack(restored,actual)||!same(g,actual))
  return STATUS::CONTRADICTED;
 L q=0;const auto s=inverse(actual,q);
 if(s==STATUS::POLE){
  if(recover_angle(actual,q)!=STATUS::ANGLE_ONLY||q!=a.q)return STATUS::CONTRADICTED;
  recovered=q;return STATUS::ANGLE_ONLY;
 }
 if(s!=STATUS::PASS||q!=a.q)return STATUS::CONTRADICTED;
 recovered=q;return STATUS::PASS;
}
// FGH worksheet chain: z=2x^2+6, y=4z-3. Integrate 4*x*y dx.
// Substituting Z gives 2z^2-3z; substituting Y gives y^2/8.
// Their difference is 9/8, a constant, not a lost branch.
// Both primitives have common denominator 8*SCALE^2; both derivatives
// have denominator 4*SCALE^2. Retain full numerators and both stages.
struct SUBSTITUTION {
 P::A_SEED A{}; VALUE Y{},Z{};
 L primitive_y{},primitive_z{},derivative_y{},derivative_z{};
};
inline constexpr L PRIMITIVE_DEN=8*B::SCALE*B::SCALE;
inline constexpr L DERIVATIVE_DEN=4*B::SCALE*B::SCALE;
constexpr bool substitute(B::MODE mode,SOURCE s,SUBSTITUTION& out) noexcept {
 if(!valid(s)||s.form!=FORM::FGH||unsigned(mode)>1)return false;
 B::RECORD r{};
 if(!B::evaluate(mode,{B::CASE::FGH,s.q,s.A.source,s.A.route,s.A.generation,s.A.protocol},r))
  return false;
 SUBSTITUTION t{};t.A=s.A;
 s.slot=SLOT::Y;if(!forward(mode,s,t.Y))return false;
 s.slot=SLOT::Z;if(!forward(mode,s,t.Z))return false;
 L yq=0,zq=0;
 if(inverse(t.Y,yq)!=STATUS::PASS||inverse(t.Z,zq)!=STATUS::PASS||
    yq!=s.q||zq!=s.q)return false;
 const L y=r.Y1,z=r.Z,S=B::SCALE,dz=64*s.q,dy=r.G.first;
 if(y!=4*z-3*S||dy!=4*dz)return false;
 t.primitive_y=y*y;t.primitive_z=8*(2*z*z-3*z*S);
 t.derivative_y=y*dy;t.derivative_z=4*(4*z-3*S)*dz;
 if(t.primitive_y-t.primitive_z!=9*S*S||
    t.derivative_y!=t.derivative_z)return false;
 out=t;return true;
}
constexpr bool same(const SUBSTITUTION& a,const SUBSTITUTION& b) noexcept {
 return P::same(a.A,b.A)&&same(a.Y,b.Y)&&same(a.Z,b.Z)&&
 a.primitive_y==b.primitive_y&&a.primitive_z==b.primitive_z&&
 a.derivative_y==b.derivative_y&&a.derivative_z==b.derivative_z;
}
constexpr bool fixture() noexcept {
 SOURCE a{{1,2,3,4,5},FORM::SQUARE,SLOT::Y,-48};
 P::FRAME f{};L q=99;
 if(!emit(B::MODE::GOLDEN,a,f)||ping(a,f,q)!=STATUS::PASS||q!=-48)return false;
 auto other=a;other.q=48;q=99;
 if(ping(other,f,q)!=STATUS::CONTRADICTED||q!=99)return false;
 a.form=FORM::HGF;a.slot=SLOT::Z;
 if(!emit(B::MODE::VAMPIRE,a,f)||ping(a,f,q)!=STATUS::PASS||q!=-48)return false;
 a.form=FORM::TAN;a.slot=SLOT::Y;a.q=297;
 if(!emit(B::MODE::GOLDEN,a,f)||ping(a,f,q)!=STATUS::PASS||q!=297)return false;
 constexpr L poles[]={90,270,-90,-270,450,630,1170,-1170};
 for(L d:poles){
  a.q=d;q=99;
  VALUE v{};
  if(!forward(B::MODE::GOLDEN,a,v)||inverse(v,q)!=STATUS::POLE||q!=99||
     recover_angle(v,q)!=STATUS::ANGLE_ONLY||q!=d||
     !emit(B::MODE::VAMPIRE,a,f)||ping(a,f,q)!=STATUS::ANGLE_ONLY||q!=d)return false;
 }
 a.q=1440;
 if(!emit(B::MODE::GOLDEN,a,f)||ping(a,f,q)!=STATUS::PASS||q!=1440)return false;
 a.form=FORM::FGH;a.q=0;
 SUBSTITUTION lower{},upper{},serial{};
 if(!substitute(B::MODE::GOLDEN,a,lower))return false;
 a.q=16;
 if(!substitute(B::MODE::GOLDEN,a,upper)||!substitute(B::MODE::VAMPIRE,a,serial)||
    !same(upper,serial)||upper.primitive_y-lower.primitive_y!=50*PRIMITIVE_DEN||
    upper.primitive_z-lower.primitive_z!=50*PRIMITIVE_DEN)return false;
 return true;
}
static_assert(fixture());
inline constexpr bool NETWORK=false,AUTHENTICATED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
} // GLONASS::BIOFIZZ::TINASTAR_R01
