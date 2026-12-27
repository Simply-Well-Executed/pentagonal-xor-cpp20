/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_R02.hpp"
#include "../labs/MILLETSTONED/KORACK_R17.hpp"
// Standalone XY instruments; BIOFIZZ remains outside this header.
namespace GLONASS::FLOMOTION_PRECISION_R03 {
namespace F=FLOMOTION_R02;
namespace K=::milletstoned::lot28;
namespace O=::milletstoned::lot26;
namespace H=::milletstoned::lot27;
using U=F::U;using I=F::I;using Status=F::Status;using Ratio=K::Ratio;
inline constexpr U MAX=~0ULL,S=1000000000000ULL;
struct Division {U q{},r{};};
// Exact floor(a*b/d), remainder; no wider compiler extension required.
constexpr bool muldiv(U a,U b,U d,Division& out) noexcept {
 if(!d)return false;
 if(!b||a<=MAX/b){const U p=a*b;out={p/d,p%d};return true;}
 U q=0,r=0;const U aq=a/d,ar=a%d;
 for(unsigned i=64;i;--i){
  if(q>MAX/2)return false;q*=2;
  if(r>=d-r){r-=d-r;if(q==MAX)return false;++q;}else r+=r;
  if((b>>(i-1))&1ULL){
   if(q>MAX-aq)return false;q+=aq;
   if(r>=d-ar){r-=d-ar;if(q==MAX)return false;++q;}else r+=ar;
  }
 }
 out={q,r};return true;
}
constexpr bool power10(unsigned n,U& out) noexcept {
 if(n>19)return false;U v=1;for(unsigned i=0;i<n;++i)v*=10;out=v;return true;
}
constexpr bool magnitude(Ratio a,int& out) noexcept {
 if(!a.n||!a.d)return false;
 U v=a.n/a.d;int e=0;
 if(v){while(v>=10){v/=10;++e;}}
 else{U r=a.n;do{Division w{};if(!muldiv(r,10,a.d,w))return false;--e;r=w.r;if(w.q)break;}while(e>-20);}
 out=e;return true;
}
struct Decimal {
 Ratio exact{};bool zero{};int order{},quantum{};unsigned significant{};
 U lower{},upper{},nearest{}; // integer coefficients times 10^quantum
};
constexpr Status decimal(Ratio a,unsigned significant,Decimal& out) noexcept {
 if(!a.d||!significant||significant>9)return Status::REJECTED;
 Decimal z{};if(!O::reduce(a,z.exact))return Status::REJECTED;
 z.significant=significant;
 if(!a.n){z.zero=true;out=z;return Status::PASS;}
 if(!magnitude(a,z.order))return Status::REJECTED;
 z.quantum=z.order-static_cast<int>(significant)+1;
 U scale{};Division w{};U denominator=a.d;
 if(!power10(static_cast<unsigned>(z.quantum<0?-z.quantum:z.quantum),scale))return Status::HOLD;
 if(z.quantum<0){if(!muldiv(a.n,scale,a.d,w))return Status::HOLD;}
 else{
  Ratio adjusted{};if(!K::divide(a,{scale,1},adjusted))return Status::HOLD;
  denominator=adjusted.d;w={adjusted.n/denominator,adjusted.n%denominator};
 }
 if(w.r&&w.q==MAX)return Status::HOLD;
 z.lower=w.q;z.upper=w.q+(w.r?1:0);
 z.nearest=w.q+((w.r>denominator-w.r||(w.r==denominator-w.r&&!(w.q&1)))?1:0);
 out=z;return Status::PASS;
}
// Exact thermal ratio A=Th/U, not the Debye function. A/B/C/D/Q
// preserves five names; B,C,D,Q semantics are not assigned here.
struct Key {U source{},protocol{},sample{},elapsed_ms{};};
struct ThermalInput {Key key{};O::Transfer transfer{};U upper_mj{};unsigned significant{};};
struct Thermal {ThermalInput input{};Ratio Th{},A{};Decimal precision{};bool within{};};
constexpr Status thermal(const ThermalInput& in,Thermal& out) noexcept {
 if(!in.key.source||!in.key.protocol||!in.key.sample||in.key.elapsed_ms!=in.transfer.duration_ms||
 !in.upper_mj||in.upper_mj> K::T::LIMIT||!in.significant||in.significant>9)return Status::REJECTED;
 const auto& t=in.transfer;
 if(!K::T::temperature(t.hot_mk)||!K::T::temperature(t.cold_mk)||t.hot_mk<t.cold_mk||
 t.conductance_mw_per_k>K::T::LIMIT||t.duration_ms>K::T::LIMIT)return Status::REJECTED;
 Thermal z{};z.input=in;
 if(!H::heat(t,z.Th)||!K::divide(z.Th,{in.upper_mj,1},z.A))return Status::HOLD;
 // Independently staged exact factors, not the historical heat() path.
 Ratio p{},q{},back{};
 if(!K::multiply({t.hot_mk-t.cold_mk,1000},{t.conductance_mw_per_k,1000},p)||
 !K::multiply(p,{t.duration_ms,1},q)||!O::equal(q,z.Th)||
 !K::multiply(z.A,{in.upper_mj,1},back)||!O::equal(back,z.Th))return Status::HOLD;
 int cmp=0;if(!O::compare(z.A,{1,1},cmp))return Status::REJECTED;
 z.within=cmp<=0;
 const auto s=decimal(z.A,in.significant,z.precision);
 if(s!=Status::PASS)return s;
 out=z;return z.within?Status::PASS:Status::HOLD;
}
struct SignedRatio {bool negative{};Ratio magnitude{};};
constexpr bool difference(Ratio a,Ratio b,SignedRatio& out) noexcept {
 // a-b. Checked common denominator; cancellation before multiplication.
 if(!a.d||!b.d)return false;
 const U g=O::gcd(a.d,b.d);U x{},y{},d{};
 if(!O::product(a.n,b.d/g,x)||!O::product(b.n,a.d/g,y)||!O::product(a.d,b.d/g,d))return false;
 SignedRatio z{};z.negative=x<y;
 if(!O::reduce({x<y?y-x:x-y,d},z.magnitude))return false;
 out=z;return true;
}
struct Evolution {Thermal before{},after{};SignedRatio delta{},rate_per_ms{};U elapsed_ms{};};
constexpr Status evolve(const ThermalInput& a,const ThermalInput& b,Evolution& out) noexcept {
 if(a.key.source!=b.key.source||a.key.protocol!=b.key.protocol||a.key.sample==b.key.sample||
 a.key.elapsed_ms>=b.key.elapsed_ms)return Status::REJECTED;
 Evolution z{};
 auto s=thermal(a,z.before);if(s!=Status::PASS)return s;
 s=thermal(b,z.after);if(s!=Status::PASS)return s;
 z.elapsed_ms=b.key.elapsed_ms-a.key.elapsed_ms;
 if(!difference(z.after.A,z.before.A,z.delta))return Status::HOLD;
 Ratio p{},q{},d{},rate{};SignedRatio alt{};
 if(!K::multiply(z.after.Th,{a.upper_mj,1},p)||!K::multiply(z.before.Th,{b.upper_mj,1},q)||
 !difference(p,q,alt)||!K::multiply({a.upper_mj,1},{b.upper_mj,1},d)||
 !K::divide(alt.magnitude,d,alt.magnitude)||alt.negative!=z.delta.negative||!O::equal(alt.magnitude,z.delta.magnitude)||
 !K::divide(z.delta.magnitude,{z.elapsed_ms,1},rate))return Status::HOLD;
 z.rate_per_ms={z.delta.negative,rate};out=z;return Status::PASS;
}
// Nada prism: integer tenths of a second; each coordinate coefficient
// a,b,c is in twentieths of cm, with physical y coordinate sqrt(3)*b.
struct Prism {U tick{},a{},b{},c{},phase{};Ratio area_squared{};};
constexpr Status prism(U tick,Prism& out) noexcept {
 if(tick>100)return Status::REJECTED;
 Prism z{};z.tick=tick;
 if(tick<=40){z.a=z.b=tick;z.phase=1;}
 else if(tick<=80){z.a=z.b=40;z.c=2*(tick-40);z.phase=2;}
 else{z.a=2*(100-tick);z.b=40;z.c=80;z.phase=3;}
 const U n=z.a*z.a*(3*z.b*z.b+z.c*z.c);
 const U independent=tick<=40?3*tick*tick*tick*tick:
 tick<=80?160000ULL*48+6400*(tick-40)*(tick-40):
 44800*(100-tick)*(100-tick);
 if(n!=independent||!O::reduce({n,160000},z.area_squared))return Status::REJECTED;
 out=z;return Status::PASS;
}
struct V3 {I x{},y{},z{};};
inline constexpr V3 vertex[6]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
constexpr V3 sub(V3 a,V3 b) noexcept{return {a.x-b.x,a.y-b.y,a.z-b.z};}
constexpr I determinant(V3 a,V3 b,V3 c) noexcept {
 return a.x*(b.y*c.z-b.z*c.y)-a.y*(b.x*c.z-b.z*c.x)+a.z*(b.x*c.y-b.y*c.x);
}
struct Octahedron {U outcomes{},noncoplanar{},coplanar{},repeat{};Ratio probability{};};
constexpr bool octahedron(Octahedron& out) noexcept {
 Octahedron z{};
 for(unsigned a=0;a<6;++a)for(unsigned b=0;b<6;++b)for(unsigned c=0;c<6;++c)for(unsigned d=0;d<6;++d){
  ++z.outcomes;
  if(a==b||a==c||a==d||b==c||b==d||c==d){++z.repeat;continue;}
  if(determinant(sub(vertex[b],vertex[a]),sub(vertex[c],vertex[a]),sub(vertex[d],vertex[a])))++z.noncoplanar;
  else ++z.coplanar;
 }
 if(z.outcomes!=1296||z.noncoplanar!=288||z.coplanar!=72||z.repeat!=936||
 !O::reduce({z.noncoplanar,z.outcomes},z.probability))return false;
 out=z;return true;
}
// Outward-rounded fixed decimal lattice. Values are nonnegative; subtraction
// is only used where the mathematical expression is known nonnegative.
struct Interval {U lo{},hi{};};
inline constexpr Interval one{S,S};
constexpr bool valid(Interval a) noexcept{return a.lo<=a.hi;}
constexpr bool add(Interval a,Interval b,Interval& out) noexcept {
 if(!valid(a)||!valid(b)||a.hi>MAX-b.hi)return false;
 out={a.lo+b.lo,a.hi+b.hi};return true;
}
constexpr bool subtract(Interval a,Interval b,Interval& out) noexcept {
 if(!valid(a)||!valid(b)||a.hi<b.lo)return false;
 out={a.lo>b.hi?a.lo-b.hi:0,a.hi-b.lo};return true;
}
constexpr bool outward(U a,U b,U d,U& low,U& high) noexcept {
 Division w{};if(!muldiv(a,b,d,w)||(w.r&&w.q==MAX))return false;
 low=w.q;high=w.q+(w.r?1:0);return true;
}
constexpr bool mul(Interval a,Interval b,Interval& out) noexcept {
 U l{},h{},ignore{};
 if(!valid(a)||!valid(b)||!outward(a.lo,b.lo,S,l,ignore)||!outward(a.hi,b.hi,S,ignore,h))return false;
 out={l,h};return true;
}
constexpr bool div(Interval a,Interval b,Interval& out) noexcept {
 U l{},h{},ignore{};
 if(!valid(a)||!valid(b)||!b.lo||!outward(a.lo,S,b.hi,l,ignore)||!outward(a.hi,S,b.lo,ignore,h))return false;
 out={l,h};return true;
}
constexpr bool fraction(Interval a,U n,U d,Interval& out) noexcept {
 U l{},h{},ignore{};
 if(!valid(a)||!outward(a.lo,n,d,l,ignore)||!outward(a.hi,n,d,ignore,h))return false;
 out={l,h};return true;
}
constexpr bool intersect(Interval a,Interval b,Interval& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 Interval z{a.lo>b.lo?a.lo:b.lo,a.hi<b.hi?a.hi:b.hi};
 if(!valid(z))return false;out=z;return true;
}
// pi bounds on the internal lattice; independently checked via Machin series.
inline constexpr Interval pi{3141592653589ULL,3141592653590ULL};
constexpr bool expneg(Interval x,Interval& out) noexcept {
 Interval z{},term=one,sum=one,even{};
 if(!fraction(x,1,64,z)||z.hi>S/2)return false;
 for(U k=1;k<=13;++k){
  if(!mul(term,z,term)||!fraction(term,1,k,term))return false;
  if(k&1){if(!subtract(sum,term,sum))return false;}
  else if(!add(sum,term,sum))return false;
  if(k==12)even=sum;
 }
 Interval q{sum.lo,even.hi};
 for(unsigned i=0;i<6;++i)if(!mul(q,q,q))return false;
 out=q;return valid(q)&&q.hi<S;
}
constexpr bool powers(Interval x,Interval& x2,Interval& x3,Interval& x4) noexcept {
 return mul(x,x,x2)&&mul(x2,x,x3)&&mul(x2,x2,x4);
}
// Debye high-temperature alternating bounds, x <= 1 (x=0 is a limit).
constexpr bool high(Interval x,Interval& D,Interval& C) noexcept {
 Interval x2{},x3{},x4{},x6{},p{},q{},r{},z{},w{};
 if(!powers(x,x2,x3,x4)||!mul(x4,x2,x6)||
 !fraction(x,3,8,p)||!subtract(one,p,z)||!fraction(x2,1,20,q)||!add(z,q,z)||
 !fraction(x4,1,1680,r)||!subtract(z,r,z)||!fraction(x6,1,90720,r)||!add(z,r,w))return false;
 D={z.lo,w.hi};
 if(!subtract(one,q,z)||!fraction(x4,1,560,r)||!add(z,r,z)||
 !fraction(x6,1,18144,r)||!subtract(z,r,w))return false;
 C={w.lo,z.hi};return valid(D)&&valid(C);
}
// Positive tail polynomials after integration by parts; n <=129.
constexpr bool polynomial(Interval x,Interval x2,Interval x3,Interval x4,U n,Interval& p,Interval& c) noexcept {
 const U n2=n*n,n3=n2*n,n4=n2*n2;
 Interval a{},b{},z{},w{};
 if(!fraction(x3,1,n,z)||!fraction(x2,3,n2,a)||!add(z,a,z)||
 !fraction(x,6,n3,a)||!add(z,a,z)||!fraction(one,6,n4,a)||!add(z,a,p))return false;
 if(!fraction(x3,4,n,w)||!add(x4,w,w)||!fraction(x2,12,n2,a)||!add(w,a,w)||
 !fraction(x,24,n3,a)||!add(w,a,w)||!fraction(one,24,n4,b)||!add(w,b,c))return false;
 return true;
}
enum class Route:unsigned {SERIES,EXPONENTIAL};
struct Debye {
 U x_hundredths{},terms{};unsigned digits{};Route route{};
 Interval D{},C{},C_identity{};U tolerance_ticks{};bool identity_available{},qualified_width{};
};
// Absolute precision budget on a declared lattice; not relative digits.
// D and C are dimensionless; C=C_V/(3Nk_B). x is Theta_D/temperature,
// never elapsed time. No extrapolation beyond x in [0,32].
constexpr Status debye(U k,U terms,unsigned digits,Debye& out) noexcept {
 if(k>3200||!terms||terms>128||!digits||digits>9)return Status::REJECTED;
 Debye z{};z.x_hundredths=k;z.digits=digits;
 if(!power10(12-digits,z.tolerance_ticks))return Status::REJECTED;
 const Interval x{k*(S/100),k*(S/100)};
 if(k<=100){
  z.route=Route::SERIES;z.terms=0;if(!high(x,z.D,z.C))return Status::HOLD;
 }else{
  z.route=Route::EXPONENTIAL;z.terms=terms;
  Interval x2{},x3{},x4{},q{},qn=one,gap{},pi2{},pi4{},base{},cbase{},ds{},cs{};
  if(!powers(x,x2,x3,x4)||!expneg(x,q)||!subtract(one,q,gap)||!gap.lo||
   !mul(pi,pi,pi2)||!mul(pi2,pi2,pi4)||!fraction(pi4,1,5,base)||!fraction(base,4,1,cbase))return Status::HOLD;
  for(U n=1;n<=terms+1;++n){
   Interval p{},c{},a{},b{};
   if(!mul(qn,q,qn)||!polynomial(x,x2,x3,x4,n,p,c)||!mul(qn,p,a)||!mul(qn,c,b))return Status::HOLD;
   if(n<=terms){if(!add(ds,a,ds)||!add(cs,b,cs))return Status::HOLD;}
   else{
    // Monotonically decreasing positive polynomial; geometric remainder.
    if(!div(a,gap,a)||!div(b,gap,b)||!add(ds,{0,a.hi},ds)||!add(cs,{0,b.hi},cs))return Status::HOLD;
   }
  }
  if(!fraction(ds,3,1,ds)||!fraction(cs,3,1,cs)||!subtract(base,ds,base)||!subtract(cbase,cs,cbase)||
   !div(base,x3,z.D)||!div(cbase,x3,z.C))return Status::HOLD;
  Interval t{},u{};
  if(!mul(x,q,t)||!fraction(t,3,1,t)||!div(t,gap,t)||!fraction(z.D,4,1,u)||!subtract(u,t,z.C_identity)||
   !intersect(z.C,z.C_identity,z.C))return Status::HOLD;
  z.identity_available=true;
 }
 // Both integrands imply normalized values in [0,1] for x >= 0.
 if(!intersect(z.D,{0,S},z.D)||!intersect(z.C,{0,S},z.C))return Status::HOLD;
 z.qualified_width=z.D.hi-z.D.lo<=z.tolerance_ticks&&z.C.hi-z.C.lo<=z.tolerance_ticks;
 out=z;return z.qualified_width?Status::PASS:Status::HOLD;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
} // namespace GLONASS::FLOMOTION_PRECISION_R03
