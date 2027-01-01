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
#include "../shared/BIOFIZZ/BIOFIZZ_CRYPTOSTAR_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::CRYPTOSTAR_R01;namespace M=A::M;using U=M::U;
constexpr bool small() noexcept {
 M::Quadratic<1ULL> w{};
 for(U n=2ULL;n<=17ULL;++n)for(U x=0ULL;x<n;++x)for(U y=0ULL;y<n;++y)
 for(U bit=0ULL;bit<2ULL;++bit){
  if(!M::one_step<1ULL>({{{x}},{{y}}},{{n}},bit,w))return false;
  const U a=x*x%n,b=x*y%n,c=y*y%n;
  if(w.a.word[0]!=a||w.b.word[0]!=b||w.c.word[0]!=c||
    w.after.x.word[0]!=(bit?b:a)||w.after.y.word[0]!=(bit?c:b))return false;
 }
 if(!M::one_step<1ULL>({{{5ULL}},{{2ULL}}},{{23ULL}},1ULL,w))return false;
 return !M::one_step<1ULL>({{{5ULL}},{{2ULL}}},{{23ULL}},2ULL,w)&&
 !M::one_step<1ULL>({{{23ULL}},{{2ULL}}},{{23ULL}},1ULL,w)&&
 !M::one_step<1ULL>({{{0ULL}},{{0ULL}}},{{1ULL}},0ULL,w)&&w.after.x.word[0]==10ULL;
}
constexpr bool carry_anchors() noexcept {
 const auto a=M::add(M::MAX,1ULL);
 const auto b=M::subtract(0ULL,M::MAX,1ULL);
 const auto c=M::subtract(0ULL,0ULL,1ULL);
 return a.low==0ULL&&a.carry==1ULL&&b.low==0ULL&&b.borrow==1ULL&&c.low==M::MAX&&c.borrow==1ULL;
}
static_assert(carry_anchors());
bool full_width() noexcept {
 M::RSA4096 n{},x{},y{},all{},result{};
 for(U i=0ULL;i<M::LIMBS;++i)n.word[i]=x.word[i]=y.word[i]=all.word[i]=M::MAX;
 n.word[0]=M::MAX-158ULL;x.word[0]=n.word[0]-2ULL;y.word[0]=n.word[0]-3ULL;
 const auto p=M::product(all,all);
 for(U i=0ULL;i<128ULL;++i){
  const U e=i==0ULL?1ULL:i<64ULL?0ULL:i==64ULL?M::MAX-1ULL:M::MAX;
  if(p.word[i]!=e)return false;
 }
 M::Quadratic<M::LIMBS> w{};M::RSA4096 four{},six{},nine{};
 four.word[0]=4ULL;six.word[0]=6ULL;nine.word[0]=9ULL;
 for(U bit=0ULL;bit<2ULL;++bit){
  if(!M::one_step(M::Pair<M::LIMBS>{x,y},n,bit,w)||!M::equal(w.a,four)||
   !M::equal(w.b,six)||!M::equal(w.c,nine)||!M::equal(w.after.x,bit?six:four)||
   !M::equal(w.after.y,bit?nine:six))return false;
 }
 // Independent arbitrary-precision public exponent oracle, synthetic modulus
 // 2^4096-159, not asserted to be an RSA semiprime or a real key.
 const M::RSA4096 expected{{
 0xe624132e592535fULL,
 0xffbfba4472945ed6ULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL,
 0xffffffffffffffffULL
 }};
 if(!M::public65537(x,n,result)||!M::equal(result,expected))return false;
 if(M::public65537(n,n,result)||!M::equal(result,expected))return false;
 A::Request r{};r.operand_source=1ULL;r.modulus_source=2ULL;r.selector_source=3ULL;r.reference_source=4ULL;
 r.operands={x,y};r.modulus=n;r.bit=1ULL;r.reference={six,nine};
 A::Witness out{};
 for(U mask=0ULL;mask<16ULL;++mask){
  r.observed=mask;
  if(!A::evaluate(r,out)||out.arithmetic_available!=((mask&7ULL)==7ULL)||
   out.state!=(mask==15ULL?A::State::pass:A::State::hold)||out.authorized)return false;
 }
 r.reference={four,nine};
 if(!A::evaluate(r,out)||out.state!=A::State::fail||out.authorized)return false;
 r.selector_source=2ULL;return !A::evaluate(r,out)&&out.state==A::State::fail;
}
}
int main(){
 volatile U run=1ULL;if(run!=1ULL)return 1;
 if(!small())return 2;
 if(!full_width())return 3;
 return 0;
}
