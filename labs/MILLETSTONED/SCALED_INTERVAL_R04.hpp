#pragma once
// SPDX-License-Identifier: 0BSD
#include "ELEMENTARY_INTERVAL.hpp"
namespace milletstoned::lot15 {
using namespace lot14;
// Exact powers-of-four rescaling under binary64 gradual underflow.
constexpr bool scaled_root(double x,Interval& out){
 if(!(x>=0&&x<=1e300))return false;
 if(x==0){out={0,0};return true;}
 double factor=1;
 while(x<1){x*=4;factor*=0.5;}
 while(x>=4){x*=0.25;factor*=2;}
 double lo=1,hi=2;
 for(int i=0;i<54;++i){
 const double m=lo+(hi-lo)*0.5;
 if(m==lo||m==hi)break;
 const auto q=mul({m,m},{m,m});
 if(q.hi<x)lo=m;
 else if(q.lo>x)hi=m;
 else {
 // On [1,2], |m²-x| >= |m-sqrt(x)|*2.
 // The conservative square padding is < 4e-15 here.
 const double radius=0x1p-46;
 lo=max2(lo,m-radius);hi=min2(hi,m+radius);break;
 }
 }
 out=widen(lo*factor,hi*factor);return true;
}
constexpr bool root_interval(Interval x,Interval& out){
 if(!(x.lo<=x.hi&&x.hi>=0))return false;
 Interval a{},b{};
 if(!scaled_root(max2(0,x.lo),a)||!scaled_root(x.hi,b))return false;
 out={max2(0,a.lo),b.hi};return true;
}
constexpr bool divide_positive(Interval a,Interval b,Interval& out){
 if(!(b.lo>0&&b.lo<=b.hi))return false;
 out=mul(a,widen(1/b.hi,1/b.lo));return true;
}
}
