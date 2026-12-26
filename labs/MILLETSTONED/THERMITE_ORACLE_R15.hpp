#pragma once
// SPDX-License-Identifier: 0BSD
#include "THERMITE_R14.hpp"
namespace milletstoned::lot26 {
using U=unsigned long long;
namespace T=lot25;
// Independent shift/add product, checked before each addition and doubling.
constexpr bool product(U a,U b,U& out){
 U z=0;
 while(b){
  if(b&1){if(a>~0ULL-z)return false;z+=a;}
  b>>=1;
  if(b){if(a>~0ULL-a)return false;a+=a;}
 }
 out=z;return true;
}
constexpr U gcd(U a,U b){while(b){const U t=a%b;a=b;b=t;}return a;}
constexpr bool reduce(T::Ratio a,T::Ratio& out){
 if(!a.d)return false;
 const U g=gcd(a.n,a.d);out={a.n/g,a.d/g};return true;
}
struct Entropy {bool negative{};T::Ratio magnitude{};};
constexpr bool entropy(const T::Request& r,Entropy& out){
 if(!T::bounded(r))return false;
 U a{},b{},d{};
 if(!product(r.hot_mj,r.cold_mk,a)||!product(r.cold_mj,r.hot_mk,b)||
 !product(r.hot_mk,r.cold_mk,d))return false;
 const U gain=r.mode==T::Mode::engine?b:a,loss=r.mode==T::Mode::engine?a:b;
 Entropy z{};z.negative=gain<loss;
 if(!reduce({gain<loss?loss-gain:gain-loss,d},z.magnitude))return false;
 out=z;return true;
}
constexpr bool equal(T::Ratio a,T::Ratio b){
 T::Ratio x{},y{};return reduce(a,x)&&reduce(b,y)&&x.n==y.n&&x.d==y.d;
}
// Compare nonnegative rational numbers without potentially overflowing
// cross-products; Euclidean continued fractions reverse order each step.
constexpr bool compare(T::Ratio a,T::Ratio b,int& out){
 if(!a.d||!b.d)return false;
 int sign=1;
 for(;;){
 const U x=a.n/a.d,y=b.n/b.d;
 if(x!=y){out=x<y?-sign:sign;return true;}
 const U ar=a.n%a.d,br=b.n%b.d;
 if(!ar||!br){out=ar==br?0:(!ar?-sign:sign);return true;}
 a={a.d,ar};b={b.d,br};sign=-sign;
 }
}
constexpr bool oracle(const T::Request& r,const T::Result& z){
 if(!T::bounded(r)||r.hot_mj<r.cold_mj||r.hot_mj-r.cold_mj!=r.work_mj)return false;
 Entropy e{};if(!entropy(r,e)||e.negative||!equal(e.magnitude,z.entropy_mj_per_mk))return false;
 const bool engine=r.mode==T::Mode::engine;
 const T::Ratio actual=engine?T::Ratio{r.work_mj,r.hot_mj}:T::Ratio{r.cold_mj,r.work_mj};
 const T::Ratio ideal=engine?T::Ratio{r.hot_mk-r.cold_mk,r.hot_mk}:T::Ratio{r.cold_mk,r.hot_mk-r.cold_mk};
 int cmp=0;return equal(actual,z.performance)&&equal(ideal,z.carnot)&&compare(actual,ideal,cmp)&&cmp<=0;
}
constexpr bool calculate(const T::F::Model& m,const T::Request& r,T::Result& out){
 T::Result z{};if(!T::calculate(m,r,z)||!oracle(r,z))return false;out=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
