/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// F6..F10 and fifteen-slot parabolic unfolding; isolated exploratory LAB.
namespace SWE::BIOFIZZ::CANDIDATE_F_PARABOLA_R01 {
using U=unsigned long long;using W=long long;
static_assert(sizeof(U)==8&&sizeof(W)==8);
// F6: only admit the digit-sum shortcut when its exact equality holds.
constexpr bool digit_sum_divide(U a,U b,U divisor,U& quotient) noexcept {
 if(a<1ULL||a>9ULL||b>9ULL||divisor<1ULL||divisor>9ULL)return false;
 const U sum=a+b;
 if(10ULL*a+b!=divisor*sum)return false;
 quotient=sum;return true;
}
// F7: semantic tags for the specific quiz context, not universal symbol meanings.
enum class Meaning:U { density=1ULL,friction=2ULL,angular_velocity=3ULL,
 change=4ULL,force=5ULL,velocity=6ULL,wavelength=7ULL };
constexpr bool quiz_symbol(U cp,Meaning& out) noexcept {
 switch(cp){
 case 0x03C1ULL:out=Meaning::density;return true;
 case 0x03BCULL:out=Meaning::friction;return true;
 case 0x03C9ULL:out=Meaning::angular_velocity;return true;
 case 0x0394ULL:out=Meaning::change;return true;
 case 0x46ULL:out=Meaning::force;return true;
 case 0x76ULL:out=Meaning::velocity;return true;
 case 0x03BBULL:out=Meaning::wavelength;return true;
 default:return false;
 }
}
// F8: positive integer subdomain of 2*x^x=18*x; no real root solver.
struct PowerWitness {U x{},power{},rhs{};bool root{};};
constexpr bool self_power(U x,PowerWitness& out) noexcept {
 if(x<1ULL||x>9ULL)return false;
 U p=1ULL;
 for(U i=1ULL;i<x;++i)p*=x;
 out={x,p,9ULL,p==9ULL};return true;
}
// F9: exact twice-energy witness (2E=k*d^2), unitless or coherent SI inputs.
struct EnergyWitness {W stiffness{},displacement{},twice_energy{};};
constexpr bool spring(W k,W d,EnergyWitness& out) noexcept {
 if(k<1LL||k>1000000LL||d< -1000000LL||d>1000000LL)return false;
 out={k,d,k*d*d};return true;
}
// F10: a single base-ten long-division step; remainder carried forward.
struct DigitWitness {U divisor{},prior_remainder{},digit{},quotient_digit{},remainder{};};
constexpr bool division_step(U divisor,U rem,U digit,DigitWitness& out) noexcept {
 if(divisor<1ULL||divisor>1000000000ULL||rem>=divisor||digit>9ULL)return false;
 const U n=10ULL*rem+digit;
 out={divisor,rem,digit,n/divisor,n%divisor};return true;
}
// Layout identity is the slot, never y alone; source witnesses remain separate.
struct Point {W slot{},centered{},ordinate{};};
constexpr bool unfold(W slot,Point& out) noexcept {
 if(slot<1LL||slot>15LL)return false;
 const W t=slot-8LL;
 out={slot,t,t*t};return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
