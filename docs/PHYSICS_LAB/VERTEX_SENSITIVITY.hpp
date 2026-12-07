// SPDX-License-Identifier: 0BSD
#pragma once
namespace VERTEX_SENSITIVITY {
using U=unsigned long long;
enum class Lab { logistic,tent,lorenz,henon,noise,forms };
struct Rational { U n,d; bool valid; };
constexpr U gcd(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
constexpr Rational reduce(U n,U d) noexcept {if(!d)return {};auto g=gcd(n,d);return {n/g,d/g,true};}
constexpr bool input(Rational x) noexcept {return x.valid&&x.d&&x.n<=x.d&&x.d<=1000000ULL;}
constexpr Rational logistic4(Rational x) noexcept {if(!input(x))return {};return reduce(4*x.n*(x.d-x.n),x.d*x.d);}
constexpr Rational tent1(Rational x) noexcept {if(!input(x))return {};return reduce(2*(x.n<=x.d-x.n?x.n:x.d-x.n),x.d);}
inline constexpr unsigned window_rows=9,window_cols=9;
static_assert(logistic4({1,4,true}).n==3&&logistic4({1,4,true}).d==4);
static_assert(tent1({3,4,true}).n==1&&tent1({3,4,true}).d==2);
static_assert(!logistic4({2,1,true}).valid);
// Exact single-step reference at r=4 and mu=1; bounded denominator rejects
// rather than truncates. Other parameters and four remaining labs HOLD.
inline constexpr bool physical_verified=false;
}
