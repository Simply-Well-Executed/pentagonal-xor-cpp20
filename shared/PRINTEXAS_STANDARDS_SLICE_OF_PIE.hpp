// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_STANDARDS.hpp"
namespace PRINTEXAS::STANDARDS::SLICE_OF_PIE {
// Exploratory KERNING / invagination of four circular segments.
// Mathematical shape, not an anatomical, medical or navigation model.
// Unit disk minus inscribed diamond. Boundary of diamond excluded;
// its zero-area boundary does not contribute to area integrals.
// I precedes interpretation. Historical GRIDMAP and pi sources unchanged.
inline constexpr U MAX_GRID=4194304, DECIMAL_SCALE=100000;
struct SOURCE {unsigned quadrant{};U x{},y{};};
struct FOLD {S u{},w{};};
constexpr bool grid(U n) noexcept {return n>=4&&n<=MAX_GRID&&n%2==0;}
constexpr bool retained(U n,SOURCE p) noexcept {
 return grid(n)&&p.quadrant<4&&p.x&&p.y&&p.x<=n&&p.y<=n&&
 p.x+p.y>n&&p.x*p.x+p.y*p.y<=n*n;
}
// Source quadrant is the explicit route (NE,NW,SW,SE in order).
// x,y are magnitudes; no quadrant or original coordinates discarded.
// t=x-y, v=x+y-n. Place the four caps in non-overlapping open quadrants
// of the folded frame, with curved edges facing the central opening.
// Output physical coordinate scale 1/(sqrt(2)*n) on both axes:
// absolute determinant 2 is cancelled by the squared scale factor.
// Integer FOLD coordinates are witnesses, not unscaled physical areas.
constexpr bool fold(U n,SOURCE p,FOLD& out) noexcept {
 if(!retained(n,p))return false;
 S k=S(n),t=S(p.x)-S(p.y),v=S(p.x+p.y-n);
 out={t+(p.quadrant%2?k:-k),p.quadrant<2?k-v:v-k};return true;
}
constexpr bool unfold(U n,FOLD p,SOURCE& out) noexcept {
 if(!grid(n))return false;const S k=S(n);
 if(!p.u||!p.w||p.u<=-2*k||p.u>=2*k||p.w<=-k||p.w>=k)return false;
 unsigned q=(p.w<0?2u:0u)+(p.u>0?1u:0u);
 S t=p.u-(q%2?k:-k),v=k-(p.w<0?-p.w:p.w);
 S a=k+v+t,b=k+v-t;
 if(a<=0||b<=0||a%2||b%2)return false;
 SOURCE s{q,U(a/2),U(b/2)};
 if(!retained(n,s))return false;
 FOLD check{};if(!fold(n,s,check)||check.u!=p.u||check.w!=p.w)return false;
 out=s;return true;
}
// Exact area identity: four caps = pi-2. For each cap integrate the
// decreasing quarter-circle height minus the straight diamond edge.
// Left ceilings and right floors bound the integral; the removed
// triangle has exact area 1/2. No pi constant, sqrt library or trig.
// The monotone integer height walks at most 2*n steps in total.
struct CERTIFICATE {U denominator{},cap_lo{},cap_hi{},pi_lo{},pi_hi{};};
constexpr bool enclose(U n,CERTIFICATE& out) noexcept {
 if(!grid(n))return false;
 U d=n*n,h=n,lower=0,upper=0;
 for(U x=0;x<=n;++x){
  const U r=d-x*x;
  while(h*h>r)--h;
  if(x)lower+=h;
  if(x<n)upper+=h+U(h*h!=r);
 }
 const U triangle=d/2;
 if(upper<triangle)return false;
 const U l=4*(lower>triangle?lower-triangle:0),u=4*(upper-triangle);
 if(l>u)return false;
 out={d,l,u,2*d+l,2*d+u};return true;
}
// Round a nonnegative rational to an integer, ties-to-odd.
// Caller must supply the already-scaled numerator.
constexpr bool round_odd(U numerator,U denominator,U& out) noexcept {
 if(!denominator)return false;
 U q=numerator/denominator,r=numerator%denominator;
 if(r>denominator-r||(r==denominator-r&&q%2==0))++q;
 out=q;return true;
}
struct RESULT {CERTIFICATE area{};U rounded{};};
constexpr bool compute(U n,RESULT& out) noexcept {
 CERTIFICATE a{};U l=0,h=0;
 if(!enclose(n,a)||a.pi_hi>~U{0}/DECIMAL_SCALE||
 !round_odd(a.pi_lo*DECIMAL_SCALE,a.denominator,l)||
 !round_odd(a.pi_hi*DECIMAL_SCALE,a.denominator,h)||l!=h)return false;
 out={a,l};return true;
}
// FASTPI is a proposed encoding. Only ordinary decimal interpretation
// is tested here. No release, flight or driving authorization.
constexpr bool validate(U n,U proposed,RESULT& out) noexcept {
 RESULT r{};if(!compute(n,r)||r.rounded!=proposed)return false;
 out=r;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
