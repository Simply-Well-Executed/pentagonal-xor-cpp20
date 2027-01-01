/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::OMEGA_THETA_LAB_R01 {
using W=long long;
static_assert(sizeof(W)==8);
inline constexpr W LIMIT=64LL;
inline constexpr W OMEGA=0x03C9LL, THETA_LOCAL=0x028DLL;
inline constexpr W GREEK_THETA=0x03B8LL, SI_OHM=0x03A9LL;
enum class Profile:W { reciprocal_unit_inverse_square=1LL };
enum class Form:W { passive, grouped_active, literal_c_active, unparenthesized_rhs };
struct Ratio { W n{},d{}; }; // d=0 means unavailable, never a numeric zero.
struct Witness {
 W m{},x{},b{},mx_left{},mx_right{},b_squared{},base{},factor{},passive{};
 Ratio c_grouped{},active_grouped{},c_literal{},active_literal{},rhs_literal{};
 bool valid{};
};
// Only called with bounded products below; retain exact unreduced fractions.
constexpr Ratio ratio(W n,W d) noexcept {
 if(d==0LL)return {};
 // Reject the only signed values whose negation could overflow.
 if(d<0LL){
  constexpr W min=-9223372036854775807LL-1LL;
  if(n==min||d==min)return {};
  return {-n,-d};
 }
 return {n,d};
}
constexpr bool bounded(W x) noexcept { return x>=-LIMIT&&x<=LIMIT; }
// Deliberately explicit profile: x^2 is the reciprocal of 1/x^2 on x!=0.
// This is dimensionless LAB arithmetic, NOT an electrical resistance estimator.
constexpr bool evaluate(W m,W x,W b,Profile p,Witness& out) noexcept {
 if(p!=Profile::reciprocal_unit_inverse_square||!bounded(m)||!bounded(x)||
    !bounded(b)||x==0LL)return false;
 Witness w{};
 w.m=m;w.x=x;w.b=b;
 w.mx_left=m*x;w.mx_right=m*x;w.b_squared=b*b;
 w.base=w.mx_left+w.mx_right+w.b_squared;
 w.factor=x*x;w.passive=w.base*w.factor;
 // Candidate grouping: C=P/(mx+mx+b^2); active=mx*C.
 w.c_grouped=ratio(w.passive,w.base);
 if(w.c_grouped.d!=0LL)
  w.active_grouped=ratio(w.mx_left*w.passive,w.base);
 // Preserve the user's separate statement C=P as another witness.
 w.c_literal={w.passive,1LL};
 w.active_literal={w.mx_left*w.passive,1LL};
 // Conventional precedence of the written RHS P/mx+mx+b^2.
 if(w.mx_left!=0LL)
  w.rhs_literal=ratio(w.passive+(w.mx_right+w.b_squared)*w.mx_left,w.mx_left);
 w.valid=true;out=w;return true;
}
// Explicit glyph and grouping required; reject Greek theta and SI ohm aliases.
constexpr bool select(const Witness& w,W cp,Form f,Ratio& out) noexcept {
 if(!w.valid)return false;
 Ratio r{};
 if(cp==OMEGA&&f==Form::passive)r={w.passive,1LL};
 else if(cp==THETA_LOCAL){
  switch(f){
   case Form::grouped_active:r=w.active_grouped;break;
   case Form::literal_c_active:r=w.active_literal;break;
   case Form::unparenthesized_rhs:r=w.rhs_literal;break;
   default:return false;
  }
 }else return false;
 if(r.d<=0LL)return false;
 out=r;return true;
}
inline constexpr bool PHYSICAL_QUALIFIED=false,NATIVE_QUALIFIED=false,
 INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
