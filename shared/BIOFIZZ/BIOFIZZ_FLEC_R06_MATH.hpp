/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// R06 shared bounded exact rational arithmetic. No runtime libraries or I/O.
namespace GLONASS::BIOFIZZ::FLEC_R06 {
using U=unsigned long long;
static_assert(sizeof(U)==8);
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,CRE_QUALIFIED=false;
inline constexpr U MAX=~U(0);
struct Q {U n{},d{1};};
struct INTERVAL {Q lo{},hi{};};
constexpr U gcd(U a,U b) noexcept {while(b){const U r=a%b;a=b;b=r;}return a;}
constexpr bool make(U n,U d,Q& out) noexcept {
 if(!d)return false;const U g=gcd(n,d);out={n/g,d/g};return true;
}
constexpr bool valid(Q q) noexcept {return q.d&&gcd(q.n,q.d)==1;}
constexpr bool same(Q a,Q b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool same(INTERVAL a,INTERVAL b) noexcept {return same(a.lo,b.lo)&&same(a.hi,b.hi);}
constexpr bool product(U a,U b,U& out) noexcept {
 if(b&&a>MAX/b)return false;out=a*b;return true;
}
constexpr bool sum(U a,U b,U& out) noexcept {
 if(a>MAX-b)return false;out=a+b;return true;
}
// Exact comparison by Euclidean quotients; accepts unreduced positive denominators.
constexpr int cmp(Q a,Q b) noexcept {
 if(!a.d||!b.d)return 2;
 bool flip=false;
 for(;;){
  const U x=a.n/a.d,y=b.n/b.d;
  if(x!=y){const int r=x<y?-1:1;return flip?-r:r;}
  const U r=a.n%a.d,s=b.n%b.d;
  if(!r||!s){const int k=r==s?0:r?1:-1;return flip?-k:k;}
  a={a.d,r};b={b.d,s};flip=!flip;
 }
}
constexpr bool valid(INTERVAL a) noexcept {return valid(a.lo)&&valid(a.hi)&&cmp(a.lo,a.hi)<=0;}
constexpr bool mul(Q a,Q b,Q& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 const U g=gcd(a.n,b.d),h=gcd(b.n,a.d);U n=0,d=0;
 if(!product(a.n/g,b.n/h,n)||!product(a.d/h,b.d/g,d))return false;
 return make(n,d,out);
}
constexpr bool div(Q a,Q b,Q& out) noexcept {
 return valid(b)&&b.n&&mul(a,{b.d,b.n},out);
}
constexpr bool combine(Q a,Q b,bool subtract,Q& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 const U g=gcd(a.d,b.d);U x=0,y=0,d=0,n=0;
 if(!product(a.n,b.d/g,x)||!product(b.n,a.d/g,y))return false;
 if(subtract){if(x<y)return false;n=x-y;}else if(!sum(x,y,n))return false;
 // Cancel numerator against common denominator before final denominator product.
 const U h=gcd(n,g);
 if(!product(a.d/g,b.d/h,d))return false;
 return make(n/h,d,out);
}
constexpr bool add(Q a,Q b,Q& out) noexcept {return combine(a,b,false,out);}
constexpr bool sub(Q a,Q b,Q& out) noexcept {return combine(a,b,true,out);}
constexpr bool square(Q a,Q& out) noexcept {return mul(a,a,out);}
constexpr bool exact(Q a,INTERVAL& out) noexcept {if(!valid(a))return false;out={a,a};return true;}
constexpr bool scale(INTERVAL a,Q k,INTERVAL& out) noexcept {
 INTERVAL t{};if(!valid(a)||!mul(a.lo,k,t.lo)||!mul(a.hi,k,t.hi))return false;out=t;return true;
}
// Certified square-root enclosure on grid 1/scale; cap and scale explicitly bounded.
// No rounded floating arithmetic, no overflow in candidate square.
constexpr bool sqrt_bounds(Q a,U scale,U cap,INTERVAL& out) noexcept {
 if(!valid(a)||!scale||scale>1000000||!cap||cap>1000000000)return false;
 const U den=scale*scale;
 if(cmp({cap*cap,den},a)<0)return false;
 U lo=0,hi=cap;
 while(lo<hi){const U m=lo+(hi-lo+1)/2;if(cmp({m*m,den},a)<=0)lo=m;else hi=m-1;}
 const bool eq=cmp({lo*lo,den},a)==0;
 INTERVAL t{};
 if(!make(lo,scale,t.lo)||!make(eq?lo:lo+1,scale,t.hi))return false;
 out=t;return true;
}
// e^-x lies between max(0,1-x) and 1/(1+x), for x>=0.
constexpr bool exp_negative_bounds(Q x,INTERVAL& out) noexcept {
 if(!valid(x))return false;INTERVAL t{};Q d{};
 if(cmp(x,{1,1})<0&&!sub({1,1},x,t.lo))return false;
 if(!add({1,1},x,d)||!div({1,1},d,t.hi))return false;
 out=t;return true;
}
struct SIGNED {bool negative{};Q magnitude{};};
constexpr bool difference(Q a,Q b,SIGNED& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 SIGNED t{};t.negative=cmp(a,b)<0;
 if(!(t.negative?sub(b,a,t.magnitude):sub(a,b,t.magnitude)))return false;
 out=t;return true;
}
constexpr bool fixture() noexcept {
 Q q{};INTERVAL z{};
 return add({1,6},{1,15},q)&&same(q,{7,30})&&mul({MAX,2},{2,MAX},q)&&same(q,{1,1})&&
 cmp({MAX,MAX-1},{MAX-1,MAX-2})<0&&sqrt_bounds({2,1},1000,2000,z)&&
 same(z,{{707,500},{283,200}})&&exp_negative_bounds({1,2},z)&&same(z,{{1,2},{2,3}});
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R06
