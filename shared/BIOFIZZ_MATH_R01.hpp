/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// MATH is the forward-facing name for Candidate F author work.
// Standalone bounded arithmetic; no historical source or ABI substitution.
namespace SWE::BIOFIZZ::MATH_R01 {
using U=unsigned long long;using W=long long;
static_assert(sizeof(U)==8&&sizeof(W)==8);
// F11: decimal convolution, including cross terms when tens are nonzero.
struct Product {U a{},b{},value{};};
constexpr bool multiply3(U a,U b,Product& out) noexcept {
 if(a>999ULL||b>999ULL)return false;
 const U ah=a/100ULL,at=(a/10ULL)%10ULL,ao=a%10ULL;
 const U bh=b/100ULL,bt=(b/10ULL)%10ULL,bo=b%10ULL;
 const U c4=ah*bh,c3=ah*bt+at*bh,c2=ah*bo+at*bt+ao*bh;
 const U c1=at*bo+ao*bt,c0=ao*bo;
 const U value=((((c4*10ULL+c3)*10ULL+c2)*10ULL+c1)*10ULL+c0);
 out={a,b,value};return true;
}
// F12: exact rational unit-circle witness (x/r,y/r), no angle inference.
struct Circle {W x{},y{},radius{},sum_squares{},radius_squared{};bool on_circle{};};
constexpr bool circle(W x,W y,W r,Circle& out) noexcept {
 if(r<1LL||r>1000000LL||x< -1000000LL||x>1000000LL||
    y< -1000000LL||y>1000000LL)return false;
 const W s=x*x+y*y,rr=r*r;
 out={x,y,r,s,rr,s==rr};return true;
}
// F13: bounded integer floor root with exactness and remainder witness.
inline constexpr U RADICAND_MAX=1000000000000000000ULL;
struct Root {U radicand{},degree{},floor{},remainder{};bool exact{};};
constexpr bool root(U n,U degree,Root& out) noexcept {
 if(n>RADICAND_MAX||(degree!=2ULL&&degree!=3ULL))return false;
 U lo=0ULL,hi=degree==2ULL?1000000000ULL:1000000ULL;
 while(lo<hi){
  const U m=lo+(hi-lo+1ULL)/2ULL;
  const U p=degree==2ULL?m*m:m*m*m;
  if(p<=n)lo=m;else hi=m-1ULL;
 }
 const U p=degree==2ULL?lo*lo:lo*lo*lo;
 out={n,degree,lo,n-p,p==n};return true;
}
// F14: divide any unsigned 64-bit integer by five without doubling n.
struct Division {U dividend{},quotient{},remainder{};};
constexpr Division divide5(U n) noexcept {
 const U base=n/10ULL,tail=n-base*10ULL;
 const bool extra=tail>=5ULL;
 return {n,base*2ULL+(extra?1ULL:0ULL),tail-(extra?5ULL:0ULL)};
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
