#pragma once
// SPDX-License-Identifier: 0BSD
#include "ELEMENTARY_INTERVAL.hpp"
namespace milletstoned::lot16 {
using namespace lot14;
// Conditional enclosure: binary64 nearest, gradual underflow, strict FP.
// For |x|<= 3.142 < 4, Taylor remainder <= 4^n/n!,
// n=35 sine, n=34 cosine (zero coefficient at intervening degree).
// Compute the bound with outward rounding instead of a decimal guess.
constexpr double remainder_bound(bool sine){
 Interval r{1,1};
 for(int k=1;k<=(sine?35:34);++k)r=divpos(mul(r,{4,4}),k);
 return r.hi;
}
constexpr bool trig_r05(double x,bool sine,Interval& out){
 if(!(x>=-3.142&&x<=3.142))return false;
 Interval coeff[17]{};coeff[0]={1,1};
 for(int k=1;k<=16;++k)
 coeff[k]=divpos(neg(coeff[k-1]),sine?(2*k)*(2*k+1):(2*k-1)*(2*k));
 const auto z=mul({x,x},{x,x});Interval p=coeff[16];
 for(int k=15;k>=0;--k)p=add(coeff[k],mul(z,p));
 if(sine)p=mul({x,x},p);
 const double e=remainder_bound(sine);
 out=add(p,{-e,e});return true;
}
constexpr Interval square(Interval a){
 const double x=a.lo*a.lo,y=a.hi*a.hi;
 const auto w=widen(min2(x,y),max2(x,y));
 return {a.lo<=0&&a.hi>=0?0:max2(0,w.lo),w.hi};
}
}
