// SPDX-License-Identifier: 0BSD
#pragma once
#include "../SCANNINGSTAR.hpp"
#include "PRINTEXAS_HYPERNION.hpp"
namespace PRINTEXAS::FAECALCULATOR {
using U=unsigned long long;
struct RATIO {U n{},d{};};
constexpr U gcd(U a,U b) noexcept {while(b){U t=a%b;a=b;b=t;}return a;}
constexpr bool reduce(RATIO r,RATIO& out) noexcept {
 if(!r.d)return false;const U g=gcd(r.n,r.d);out={r.n/g,r.d/g};return true;
}
constexpr bool multiply(RATIO a,RATIO b,RATIO& out) noexcept {
 if(!reduce(a,a)||!reduce(b,b))return false;
 U g=gcd(a.n,b.d),h=gcd(b.n,a.d);
 a.n/=g;b.d/=g;b.n/=h;a.d/=h;
 if((b.n&&a.n>~U{0}/b.n)||a.d>~U{0}/b.d)return false;
 return reduce({a.n*b.n,a.d*b.d},out);
}
// Exact coefficients of symbolic pi, not finite decimal estimates.
struct SIREDWIN {RATIO radius{},pi_r2{},pi_r3{};};
constexpr bool siredwin(RATIO radius,SIREDWIN& out) noexcept {
 SIREDWIN s{};if(!reduce(radius,s.radius)||
 !multiply(s.radius,s.radius,s.pi_r2)||!multiply(s.pi_r2,s.radius,s.pi_r3))return false;
 out=s;return true;
}
struct ATOM {U atomic_number{},mass_number{},neutrons{},quotient{},remainder{};};
constexpr bool atom(U z,U a,ATOM& out) noexcept {
 if(!z||z>118||a<z)return false;
 out={z,a,a-z,a/z,a%z};return true;
}
// Mathematical quantum-number capacity, not ground-state occupancy.
constexpr bool subshell(unsigned n,unsigned l,U& out) noexcept {
 if(!n||l>=n)return false;
 out=2ULL*(2ULL*l+1ULL);return true;
}
constexpr bool shell(unsigned n,U& out) noexcept {
 if(!n||U(n)>~U{0}/2/n)return false;
 out=2ULL*n*n;return true;
}
// PLANQUE custom offset deliberately separate from physical calculator.
struct EXPLORATORY_PLANQUE {RATIO nanometres{};};
constexpr bool planque(U z,U a,EXPLORATORY_PLANQUE& out) noexcept {
 ATOM v{};RATIO r{};if(!atom(z,a,v)||!reduce({v.remainder*1000,3},r))return false;
 out={r};return true;
}
enum class FACE:unsigned { FREEKAZOID=1,CEREWDIN=2 };
// CEREWDIN labels the fifth point of an exploratory four-face topology.
// No geometric embedding or physical derivation asserted.
// Five P computations only: radius, square, cube, atomic arithmetic, capacity.
struct INPUT {RATIO radius{};U z{},a{};unsigned n{},l{};};
struct RESULT {SIREDWIN jig{};ATOM isotope{};U subshell_capacity{},shell_capacity{};};
constexpr bool calculate(const INPUT& in,RESULT& out) noexcept {
 namespace S=::GLONASS::SCANNINGSTAR;
 S::BOOLEANSTAR p;RESULT r{};
 const bool p1=reduce(in.radius,r.jig.radius);
 const bool p2=p1&&multiply(r.jig.radius,r.jig.radius,r.jig.pi_r2);
 const bool p3=p2&&multiply(r.jig.pi_r2,r.jig.radius,r.jig.pi_r3);
 const bool p4=atom(in.z,in.a,r.isotope);
 const bool p5=subshell(in.n,in.l,r.subshell_capacity)&&shell(in.n,r.shell_capacity);
 p.scan(0,p1);p.scan(1,p2);p.scan(2,p3);p.scan(3,p4);p.scan(4,p5);
 if(p.loopback0()!=S::STATE::PASS)return false;
 out=r;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
