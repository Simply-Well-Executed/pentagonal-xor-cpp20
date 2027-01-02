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
#include "../shared/BIOFIZZ/BIOFIZZ_TERSILE_PLANQS_R03.hpp"
namespace {
namespace P=SWE::BIOFIZZ::TERSILE_PLANQS_R03;
namespace A=P::A;namespace B=A::B;namespace X=A::X;
using W=P::W;using U=P::U;
constexpr bool check(W n,W d) noexcept {
 P::Distance r{};
 if(!P::evaluate({n,d},r)||r.source.n!=n||r.source.d!=d||
    r.metres.n!=n*1616255LL||r.metres.d!=d||r.metres.exponent10!=-41LL)return false;
 if(!n)return !r.energy.available&&r.energy.reciprocal_d==0LL;
 return r.energy.available&&r.energy.coefficient.n==198644585714892870LL&&
  r.energy.coefficient.d==3232510LL&&r.energy.coefficient.exponent10==-1LL&&
  r.energy.reciprocal_n==d&&r.energy.reciprocal_d==n;
}
constexpr X::RECORD stamp(U datum,U sec) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,0ULL},true};
}
constexpr bool controls() noexcept {
 if(!check(0LL,1LL)||!check(1LL,1LL)||!check(10LL,1LL)||!check(100LL,1LL)||
    !check(P::LIMIT,P::LIMIT)||!check(1LL,P::LIMIT))return false;
 P::Distance hold{};
 if(!P::evaluate({1LL,1LL},hold)||P::evaluate({-1LL,1LL},hold)||
    P::evaluate({1LL,0LL},hold)||P::evaluate({P::LIMIT+1LL,1LL},hold)||
    P::evaluate({1LL,P::LIMIT+1LL},hold)||hold.source.n!=1LL)return false;
 A::Journal j{};B::Input i{};i.cycle=1ULL;i.opening_mk=293150LL;i.closing_mk=294150LL;
 i.begin=stamp(1ULL,0ULL);i.end=stamp(2ULL,1ULL);
 i.config={10ULL,11ULL,9ULL,3ULL};i.epoch={i.begin.basis,{2026ULL,12U,30U},12ULL,13ULL};
 A::Trace tr{};tr.source=20ULL;tr.count=1ULL;tr.segments[0]={1300000LL,1000LL,21ULL};
 if(!A::append(j,i,tr))return false;
 P::Witness w{};
 if(!P::bind(j,0ULL,{1ULL,22ULL,{10LL,1LL},1227789LL},w)||
  w.tersile_distance.source.n!=10LL||w.power_design.residual_mw!=72211LL)return false;
 if(P::bind(j,0ULL,{2ULL,22ULL,{1LL,1LL},0LL},w)||
    P::bind(j,1ULL,{1ULL,22ULL,{1LL,1LL},0LL},w)||
    P::bind(j,0ULL,{1ULL,0ULL,{1LL,1LL},0LL},w)||w.source.planqs.n!=10LL)return false;
 return P::bind(j,0ULL,{1ULL,22ULL,{20LL,1LL},1227789LL},w)&&
   w.tersile_distance.source.n==20LL&&w.power_design.residual_mw==72211LL;
}
static_assert(controls());
}
int main(){
 if(!P::RELEASE_HOLD||P::NATIVE_QUALIFIED||P::PHYSICAL_QUALIFIED||P::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 for(W n=0LL;n<=1000LL;++n)for(W d=1LL;d<=16LL;++d)if(!check(n,d))return 2;
 return 0;
}
