// SPDX-License-Identifier: 0BSD
#pragma once
#include "LAW_POWER.hpp"
namespace GLONASS::LAW_POWER::CASCADE {
using U=unsigned long long;
struct Q { U n,d; };
struct WITNESS { Q rad2,rad9,product; U pairs; };
// Exploratory convention: RAD2 and RAD9 are rational radian multipliers,
// not a verified statutory mapping. TAN is retained as a symbolic operator.
struct TAN_FORM { Q radians; };
constexpr U gcd(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
constexpr STATUS multiply(Q a,Q b,Q& out) noexcept {
 if(!a.d||!b.d)return STATUS::REJECTED;
 U g=gcd(a.n,b.d),h=gcd(b.n,a.d);
 a.n/=g;b.d/=g;b.n/=h;a.d/=h;
 if((b.n&&a.n>~U(0)/b.n)||a.d>~U(0)/b.d)return STATUS::HOLD;
 U n=a.n*b.n,d=a.d*b.d,k=gcd(n,d);out={n/k,d/k};return STATUS::EXACT;
}
// Every cross pair contributes both fractions; no sampling or omitted pair.
// Exact positive rational domain only; caller retains original arrays.
template<unsigned A,unsigned B> constexpr STATUS evaluate(
 Q t2,Q t1,const Q (&x)[A],const Q (&y)[B],
 WITNESS& witness,TAN_FORM& result) noexcept {
 static_assert(A>0&&B>0&&A<=64&&B<=64);
 if(!t2.d||!t1.d)return STATUS::REJECTED;
 for(auto q:x)if(!q.d)return STATUS::REJECTED;
 for(auto q:y)if(!q.d)return STATUS::REJECTED;
 WITNESS w{};Q p{1,1};
 auto s=multiply(t2,{2,1},w.rad2);if(s!=STATUS::EXACT)return s;
 s=multiply(t1,{9,1},w.rad9);if(s!=STATUS::EXACT)return s;
 s=multiply(w.rad2,w.rad9,p);if(s!=STATUS::EXACT)return s;
 for(auto a:x)for(auto b:y){
  Q pair{};s=multiply(a,b,pair);if(s!=STATUS::EXACT)return s;
  s=multiply(p,pair,p);if(s!=STATUS::EXACT)return s;
  ++w.pairs;
 }
 w.product=p;witness=w;result={p};return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 const Q x[]={{1,2},{2,3}},y[]={{3,5},{5,7}};
 WITNESS w{};TAN_FORM t{};
 if(evaluate({1,2},{1,3},x,y,w,t)!=STATUS::EXACT)return false;
 if(w.rad2.n!=1||w.rad2.d!=1||w.rad9.n!=3||w.rad9.d!=1||w.pairs!=4)return false;
 // 3 * (1/2 * 2/3)^2 * (3/5 * 5/7)^2 = 3/49.
 if(t.radians.n!=3||t.radians.d!=49)return false;
 const Q bad[]={{1,0}};
 if(evaluate({1,2},{1,3},bad,y,w,t)!=STATUS::REJECTED)return false;
 return t.radians.n==3&&t.radians.d==49;
}
static_assert(regression());
inline constexpr bool TAN_NUMERIC_QUALIFIED=false,STATUTORY_MAPPING_VERIFIED=false,RELEASE_HOLD=true;
}
