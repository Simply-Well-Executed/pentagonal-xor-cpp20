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
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_04_CUBIC_SEPARATION_R01.hpp"
namespace {
namespace B=SWE::BIOFIZZ::BM02_04_CUBIC_SEPARATION_R01;
using W=B::W;using Q=B::Radical;using S=B::Status;
constexpr bool eq(Q x,Q y) noexcept{return x.a==y.a&&x.b==y.b;}
constexpr Q add(Q x,Q y) noexcept{return {x.a+y.a,x.b+y.b};}
constexpr Q sub(Q x,Q y) noexcept{return {x.a-y.a,x.b-y.b};}
constexpr Q times(Q x,W m) noexcept{return {x.a*m,x.b*m};}
constexpr Q mul(Q x,Q y,W r) noexcept{return {x.a*y.a+r*x.b*y.b,x.a*y.b+x.b*y.a};}
constexpr bool check(W p,W d) noexcept {
 const auto w=B::separate({p,d});
 const W d2=d*d,d3=d2*d,D=2LL*d,D2=D*D,R=w.radicand;
 if(w.beta.numerator!=p||w.beta.denominator!=d||w.k.denominator!=d3||
    w.root_denominator!=D||w.derivative_denominator!=2LL*d2||
    w.derivative_sum.denominator!=d2||w.discriminant.denominator!=d3*d3||
    R!=12LL*d2-3LL*p*p||!eq(w.root[1],{2LL*p,0LL}))return false;
 const bool repeated=p==d||p==-d;
 if(w.status!=(repeated?S::repeated:S::three_distinct))return false;
 Q sum{},square{};
 for(W i=0LL;i<3LL;++i){
  const Q x=w.root[i],x2=mul(x,x,R);
  // Clear denominators in original cubic, not in the candidate's closed-form derivation.
  if(!eq(add(sub(mul(x2,x,R),times(x,3LL*D2)),{8LL*w.k.numerator,0LL}),{}))return false;
  if(!eq(times(sub(x2,{D2,0LL}),3LL),times(w.derivative[i],2LL)))return false;
  sum=add(sum,x);square=add(square,x2);
 }
 if(!eq(sum,{})||!eq(square,{6LL*D2,0LL})||
    !eq(mul(mul(w.root[0],w.root[1],R),w.root[2],R),{-8LL*w.k.numerator,0LL}))return false;
 // Check order witnesses explicitly: sign of sqrt(R) +/- 3p by squared comparison.
 if(!eq(w.gap[0],sub(w.root[1],w.root[0]))||
    !eq(w.gap[1],sub(w.root[2],w.root[1]))||
    !eq(w.gap[2],sub(w.root[2],w.root[0]))||
    !eq(w.gap[0],{3LL*p,1LL})||!eq(w.gap[1],{-3LL*p,1LL})||
    !eq(w.gap[2],{0LL,2LL})||R<9LL*p*p||
    ((R==9LL*p*p)!=repeated))return false;
 if(!eq(mul(w.gap[0],w.gap[1],R),{12LL*(d2-p*p),0LL}))return false;
 if(w.discriminant.numerator!=27LL*(4LL*d3*d3-w.k.numerator*w.k.numerator)||
    !eq(sub(add(w.derivative[0],w.derivative[2]),w.derivative[1]),
        {2LL*w.derivative_sum.numerator,0LL}))return false;
 if(repeated)return w.discriminant.numerator==0LL&&w.derivative_sum.numerator==9LL*d2;
 return w.discriminant.numerator>0LL&&w.derivative_sum.numerator>9LL*d2&&
    w.derivative_sum.numerator<=15LL*d2&&((p==0LL)==(w.derivative_sum.numerator==15LL*d2));
}
constexpr bool guards() noexcept {
 constexpr B::Ratio bad[]={{0LL,0LL},{0LL,-1LL},{0LL,513LL},{2LL,1LL},{-2LL,1LL},
 {9223372036854775807LL,1LL},{-9223372036854775807LL-1LL,1LL}};
 for(const auto& b:bad){const auto w=B::separate(b);if(w.status!=S::invalid_domain||
  w.beta.numerator!=b.numerator||w.beta.denominator!=b.denominator||w.k.denominator||w.radicand)return false;}
 return B::classify({-3LL,1LL})==S::one_real&&B::classify({3LL,1LL})==S::one_real&&
  B::classify({-2LL,1LL})==S::repeated&&B::classify({2LL,1LL})==S::repeated&&
  B::classify({0LL,1LL})==S::three_distinct&&B::classify({0LL,0LL})==S::invalid_domain&&
  B::classify({9223372036854775807LL,1LL})==S::invalid_domain&&
  B::classify({0LL,134217729LL})==S::invalid_domain;
}
bool census() noexcept {
 W inside=0LL,edge=0LL,scaled=0LL;
 for(W d=1LL;d<=256LL;++d)for(W p=-d;p<=d;++p){
  if(!check(p,d)||!check(2LL*p,2LL*d))return false;
  const auto a=B::separate({p,d}),b=B::separate({2LL*p,2LL*d});
  if(b.radicand!=4LL*a.radicand||b.k.numerator!=8LL*a.k.numerator||
     b.k.denominator!=8LL*a.k.denominator||b.derivative_sum.numerator!=4LL*a.derivative_sum.numerator||
     b.derivative_sum.denominator!=4LL*a.derivative_sum.denominator||
     b.discriminant.numerator!=64LL*a.discriminant.numerator||
     b.discriminant.denominator!=64LL*a.discriminant.denominator||b.status!=a.status)return false;
  if(a.status==S::repeated)++edge;else ++inside;++scaled;
 }
 return inside==65536LL&&edge==512LL&&scaled==66048LL;
}
bool parse(const char* s,W& out) noexcept {
 if(!s||!*s)return false;
 W i=0LL,v=0LL;const bool neg=s[0]=='-';if(neg)++i;
 if(s[i]<'0'||s[i]>'9'||(s[i]=='0'&&(neg||s[i+1LL]!=0)))return false;
 while(s[i]!=0){if(s[i]<'0'||s[i]>'9')return false;
  const W digit=static_cast<W>(s[i])-static_cast<W>('0');
  if(v>(B::LIMIT-digit)/10LL)return false;
  v=10LL*v+digit;++i;
 }
 out=neg?-v:v;return true;
}
static_assert(guards()&&check(0LL,1LL)&&check(1LL,1LL)&&check(-1LL,1LL)&&check(1LL,2LL));
}
int main(int argc,char** argv){
 if(!B::RELEASE_HOLD||B::NATIVE_QUALIFIED||B::INDEPENDENT_PENCE)return 30;
 if(argc==1)return guards()&&census()?0:1;
 // External beta p,d and expected distinct-root state: 2 repeated, 3 distinct.
 if(argc!=4||!argv)return 10;
 W p=0LL,d=0LL,expected=0LL;
 if(!parse(argv[1],p)||!parse(argv[2],d)||!parse(argv[3],expected)||(expected!=2LL&&expected!=3LL))return 11;
 const auto w=B::separate({p,d});
 if(w.status==S::invalid_domain)return 12;
 const auto want=expected==2LL?S::repeated:S::three_distinct;
 return w.status==want&&check(p,d)?0:20;
}
