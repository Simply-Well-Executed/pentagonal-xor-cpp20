/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::MATH_QUILT_R01 {
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
struct Ratio {W n{},d{};};
struct Power {Ratio base{};U exponent{};Ratio expanded{};bool expanded_available{};};
struct Quilt {Ratio signed_q{};Power jacket{},quilt{};bool inside{},seam{};};
inline constexpr W MAX_Q=4000000000000LL,MAX_D=100000000LL;
inline constexpr W MAX_SQUARE_ROOT=3037000499LL;
// Validated nonnegative operand. False leaves output unchanged.
constexpr bool square(W v,W& out) noexcept {
 if(v<0LL||v>MAX_SQUARE_ROOT)return false;
 out=v*v;return true;
}
// Retain exact factored powers even when expanded representation is too wide.
// Units and unreduced numerator/denominator originate in the supplied witness.
constexpr bool evaluate(Ratio q,Quilt& out) noexcept {
 if(q.n< -MAX_Q||q.n>MAX_Q||q.d<1LL||q.d>MAX_D)return false;
 Quilt w{};w.signed_q=q;w.inside=q.n<=0LL;w.seam=q.n==0LL;
 w.jacket.base=q;w.jacket.exponent=2ULL;w.quilt.base=q;w.quilt.exponent=4ULL;
 W n2=0LL,d2=0LL,n4=0LL,d4=0LL;
 const W mag=q.n<0LL?-q.n:q.n;
 if(square(mag,n2)&&square(q.d,d2)){
  w.jacket.expanded={n2,d2};w.jacket.expanded_available=true;
  if(square(n2,n4)&&square(d2,d4)){
   w.quilt.expanded={n4,d4};w.quilt.expanded_available=true;
  }
 }
 out=w;return true;
}
struct Aperture {W x{},y{},radius{};Quilt geometry{};};
// Independent circular receiving-plane experiment, integer coordinates.
constexpr bool aperture(W x,W y,W r,Aperture& out) noexcept {
 if(x< -100LL||x>100LL||y< -100LL||y>100LL||r<1LL||r>100LL)return false;
 Aperture a{x,y,r};
 if(!evaluate({x*x+y*y-r*r,1LL},a.geometry))return false;
 out=a;return true;
}
inline constexpr bool PHYSICAL_FM_DEFINED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
