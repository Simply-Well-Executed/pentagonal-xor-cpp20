/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Exact angular representation, not a floating-point approximation of pi.
namespace SWE::BIOFIZZ::MATH_OMEGA_R01 {
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
struct Ratio {W n{},d{};};
enum class Unit:U { degrees=1ULL,pi_multiple=2ULL,quart=3ULL };
inline constexpr Ratio RESTING_OMEGA{1LL,4LL}; // multiplier of pi
inline constexpr W GEOMETRIC_CYCLE=8LL,DOUBLE_CYCLE=16LL;
inline constexpr W MAX_N=1000000000000LL,MAX_D=1000000000LL;
// Private-contract helper: signed numerator magnitude <= 180*MAX_N,
// denominator positive <= 180*MAX_D.
constexpr Ratio reduced(W n,W d) noexcept {
 W a=n<0LL?-n:n,b=d;
 while(b!=0LL){const W r=a%b;a=b;b=r;}
 return {n/a,d/a};
}
constexpr Ratio phase(Ratio q,W period) noexcept {
 const W modulus=period*q.d;
 W n=q.n%modulus;if(n<0LL)n+=modulus;
 return reduced(n,q.d);
}
struct WorkingOmega {
 Unit unit{};Ratio source{},degrees{},pi_multiple{},quarts{},phase8{},phase16{};
};
constexpr bool working_omega(Unit unit,Ratio source,WorkingOmega& out) noexcept {
 if(source.n< -MAX_N||source.n>MAX_N||source.d<1LL||source.d>MAX_D)return false;
 const W n=source.n,d=source.d;WorkingOmega w{};
 w.unit=unit;w.source=source;
 switch(unit){
 case Unit::degrees:
  w.degrees=reduced(n,d);w.pi_multiple=reduced(n,180LL*d);w.quarts=reduced(n,45LL*d);break;
 case Unit::pi_multiple:
  w.degrees=reduced(180LL*n,d);w.pi_multiple=reduced(n,d);w.quarts=reduced(4LL*n,d);break;
 case Unit::quart:
  w.degrees=reduced(45LL*n,d);w.pi_multiple=reduced(n,4LL*d);w.quarts=reduced(n,d);break;
 default:return false;
 }
 w.phase8=phase(w.quarts,GEOMETRIC_CYCLE);w.phase16=phase(w.quarts,DOUBLE_CYCLE);
 out=w;return true;
}
// Exact values on the integer QUART grid only. Radical means sign*sqrt(2)/2.
// Undefined tangent (pole) is distinct from uncomputed off-grid values.
enum class Form:U { zero=0ULL,unit=1ULL,radical=2ULL };
struct ExactValue {W sign{};Form form{};};
enum class TrigState:U { off_grid=0ULL,exact=1ULL,pole=2ULL };
struct Trig {TrigState state{};ExactValue sine{},cosine{};W tangent{};};
constexpr bool trig(Unit unit,Ratio source,Trig& out) noexcept {
 WorkingOmega w{};if(!working_omega(unit,source,w))return false;
 Trig t{};
 if(w.phase8.d==1LL){
  constexpr ExactValue values[8]={{0LL,Form::zero},{1LL,Form::radical},{1LL,Form::unit},
   {1LL,Form::radical},{0LL,Form::zero},{-1LL,Form::radical},{-1LL,Form::unit},{-1LL,Form::radical}};
  const W k=w.phase8.n;t.sine=values[k];t.cosine=values[(k+2LL)%8LL];
  if(t.cosine.sign==0LL)t.state=TrigState::pole;
  else {t.state=TrigState::exact;t.tangent=t.sine.sign*t.cosine.sign;}
 }
 out=t;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
