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
#include "../shared/BIOFIZZ/BIOFIZZ_OMEGA_THETA_LAB_R01.hpp"
namespace {
namespace B=SWE::BIOFIZZ::OMEGA_THETA_LAB_R01;
using W=B::W;using F=B::Form;using P=B::Profile;using R=B::Ratio;
constexpr bool same(R a,R b) noexcept{return a.n==b.n&&a.d==b.d;}
constexpr bool check(W m,W x,W b) noexcept {
 B::Witness w{};
 if(!B::evaluate(m,x,b,P::reciprocal_unit_inverse_square,w))return false;
 const W mx=m*x,D=2LL*m*x+b*b,S=x*x,V=D*S;
 if(!w.valid||w.m!=m||w.x!=x||w.b!=b||w.mx_left!=mx||w.mx_right!=mx||
    w.b_squared!=b*b||w.base!=D||w.factor!=S||w.passive!=V||
    !same(w.c_literal,{V,1LL})||!same(w.active_literal,{mx*V,1LL}))return false;
 R q{7LL,3LL};
 if(!B::select(w,B::OMEGA,F::passive,q)||!same(q,{V,1LL}))return false;
 if(!B::select(w,B::THETA_LOCAL,F::literal_c_active,q)||!same(q,{mx*V,1LL}))return false;
 q={7LL,3LL};
 if(D==0LL){
  if(w.c_grouped.d||w.active_grouped.d||B::select(w,B::THETA_LOCAL,F::grouped_active,q)||
     !same(q,{7LL,3LL}))return false;
 }else{
  if(w.c_grouped.d<=0LL||w.active_grouped.d<=0LL||
     w.c_grouped.n!=S*w.c_grouped.d||w.active_grouped.n!=mx*S*w.active_grouped.d||
     !B::select(w,B::THETA_LOCAL,F::grouped_active,q)||!same(q,w.active_grouped))return false;
 }
 q={7LL,3LL};
 if(mx==0LL){
  if(w.rhs_literal.d||B::select(w,B::THETA_LOCAL,F::unparenthesized_rhs,q)||
     !same(q,{7LL,3LL}))return false;
 }else if(w.rhs_literal.d<=0LL||
   w.rhs_literal.n*mx!=(V+(mx+b*b)*mx)*w.rhs_literal.d||
   !B::select(w,B::THETA_LOCAL,F::unparenthesized_rhs,q)||!same(q,w.rhs_literal))return false;
 q={7LL,3LL};
 return !B::select(w,B::GREEK_THETA,F::grouped_active,q)&&
  !B::select(w,B::SI_OHM,F::passive,q)&&!B::select(w,B::OMEGA,F::grouped_active,q)&&
  !B::select(w,B::THETA_LOCAL,F::passive,q)&&!B::select(w,0x2127LL,F::grouped_active,q)&&
  !B::select(w,B::THETA_LOCAL,static_cast<F>(99LL),q)&&same(q,{7LL,3LL});
}
constexpr bool controls() noexcept {
 B::Witness w{};w.m=99LL;
 const auto p=P::reciprocal_unit_inverse_square;
 if(B::evaluate(0LL,0LL,0LL,p,w)||B::evaluate(65LL,1LL,0LL,p,w)||
    B::evaluate(1LL,-65LL,0LL,p,w)||B::evaluate(1LL,1LL,65LL,p,w)||
    B::evaluate(-9223372036854775807LL-1LL,1LL,1LL,p,w)||
    B::evaluate(1LL,1LL,1LL,static_cast<P>(0LL),w)||w.m!=99LL||w.valid)return false;
 R q{7LL,3LL};
 if(B::select(w,B::OMEGA,F::passive,q)||!same(q,{7LL,3LL}))return false;
 if(!B::evaluate(2LL,3LL,4LL,p,w))return false;
 return w.base==28LL&&w.passive==252LL&&same(w.c_grouped,{252LL,28LL})&&
  same(w.active_grouped,{1512LL,28LL})&&same(w.active_literal,{1512LL,1LL})&&
  same(w.rhs_literal,{384LL,6LL})&&check(-2LL,1LL,2LL)&&check(0LL,3LL,4LL);
}
static_assert(controls()&&check(2LL,3LL,4LL)&&check(64LL,64LL,64LL)&&
 check(-64LL,64LL,64LL)&&check(64LL,-64LL,-64LL));
}
int main(){
 if(!B::RELEASE_HOLD||B::NATIVE_QUALIFIED||B::PHYSICAL_QUALIFIED||B::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 W valid=0LL,zero_base=0LL,zero_mx=0LL;
 for(W m=-8LL;m<=8LL;++m)for(W x=-8LL;x<=8LL;++x)for(W b=-8LL;b<=8LL;++b){
  if(x==0LL){B::Witness w{};if(B::evaluate(m,x,b,P::reciprocal_unit_inverse_square,w))return 2;continue;}
  if(!check(m,x,b))return 3;
  ++valid;if(2LL*m*x+b*b==0LL)++zero_base;if(m*x==0LL)++zero_mx;
 }
 return valid==4624LL&&zero_base==56LL&&zero_mx==272LL?0:4;
}
