#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned::lot14 {
// Binary64 outward rounding by conservative relative padding.
// Assumes round-to-nearest, gradual underflow, /fp:strict; no overflow.
// Domain restricted to finite |x|<=4 for elementary inputs.
struct Interval { double lo,hi; };
constexpr double absval(double x){return x<0?-x:x;}
constexpr double pad(double x){return absval(x)*0x1p-51+0x1p-1022;}
constexpr Interval widen(double a,double b){return {a-pad(a),b+pad(b)};}
constexpr Interval add(Interval a,Interval b){return widen(a.lo+b.lo,a.hi+b.hi);}
constexpr Interval neg(Interval a){return {-a.hi,-a.lo};}
constexpr double min2(double a,double b){return a<b?a:b;}
constexpr double max2(double a,double b){return a>b?a:b;}
constexpr Interval mul(Interval a,Interval b){
 const double p=a.lo*b.lo,q=a.lo*b.hi,r=a.hi*b.lo,s=a.hi*b.hi;
 return widen(min2(min2(p,q),min2(r,s)),max2(max2(p,q),max2(r,s)));
}
constexpr Interval divpos(Interval a,double b){return widen(a.lo/b,a.hi/b);}
constexpr bool contains(Interval a,double x){return a.lo<=x&&x<=a.hi;}
// Independent polynomial via Horner evaluation, not CALCI recurrence.
// Taylor remainder bounds on |x|<= 22/7: sin <= (22/7)^35/35!,
// cos <= (22/7)^34/34!, conservatively both < 1e-20.
constexpr bool trig_enclosure(double x,bool sine,Interval& out){
 if(!(x>=-22.0/7&&x<=22.0/7))return false;
 Interval coeff[17]{};coeff[0]={1,1};
 for(int k=1;k<=16;++k){
 const int d=sine?(2*k)*(2*k+1):(2*k-1)*(2*k);
 coeff[k]=divpos(neg(coeff[k-1]),d);
 }
 const auto z=mul({x,x},{x,x});Interval p=coeff[16];
 for(int k=15;k>=0;--k)p=add(coeff[k],mul(z,p));
 if(sine)p=mul({x,x},p);
 out=add(p,{-1e-20,1e-20});return true;
}
// Independent square-root enclosure by bisection, using outward squared
// midpoint bounds. Restrict domain to [0,4e18], including subnormals.
constexpr bool sqrt_enclosure(double x,Interval& out){
 if(!(x>=0&&x<=4e18))return false;
 if(x==0){out={0,0};return true;}
 double lo=0,hi=x>=1?2e9:1;
 for(int i=0;i<1200;++i){
 const double m=lo+(hi-lo)*0.5;
 if(m==lo||m==hi)break;
 const auto sq=mul({m,m},{m,m});
 if(sq.hi<x)lo=m;
 else if(sq.lo>x)hi=m;
 else break;
 }
 out={lo,hi};return true;
}
}
