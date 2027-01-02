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
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
using U=M::U;using W=M::W;using F=M::Wireless;
static_assert(sizeof(U)==8&&sizeof(W)==8);
template<class A,class B> struct Same { static constexpr bool value=false; };
template<class A> struct Same<A,A> { static constexpr bool value=true; };
static_assert(Same<M::Sensory,M::Starstar>::value);
static_assert(!Same<M::Taste,M::Flavor>::value);
static_assert(!Same<M::Taste,F>::value);
static_assert(!Same<M::Flavor,F>::value);
// Literal author expectations, not computed with the production lookup.
constexpr M::Sensory expected[3]={
 {F::n,{1337LL,100LL},666LL,M::Flavor::banana,M::Taste::sweet,false},
 {F::b,{4444LL,25LL},999LL,M::Flavor::coconut,M::Taste::savory,false},
 {F::g,{1111LL,25LL},1388LL,M::Flavor::toast,M::Taste::tangy,false}
};
constexpr U invalid[5]={0ULL,4ULL,5ULL,6ULL,~0ULL};
constexpr bool same(const M::Sensory& a,const M::Sensory& b) noexcept {
 return a.profile==b.profile&&a.coefficient.n==b.coefficient.n&&
 a.coefficient.d==b.coefficient.d&&a.arc_j==b.arc_j&&a.flavor==b.flavor&&
 a.taste==b.taste&&a.taste_confirmed==b.taste_confirmed;
}
// 32 seeded outputs per profile: four flavor tags x four taste tags x two flags.
// Zero is an intentionally noncanonical tag, not a new defined enum value.
constexpr bool seed_controls(U i) noexcept {
 if(i>=3ULL)return false;
 for(U f=0ULL;f<4ULL;++f)for(U t=0ULL;t<4ULL;++t)for(U c=0ULL;c<2ULL;++c){
  M::Sensory seed=expected[i];
  seed.flavor=static_cast<M::Flavor>(f);
  seed.taste=static_cast<M::Taste>(t);
  seed.taste_confirmed=c!=0ULL;
  for(U j=0ULL;j<3ULL;++j){
   M::Sensory out=seed;
   if(!M::starstar(expected[j].profile,out)||!same(out,expected[j]))return false;
  }
  for(U j=0ULL;j<5ULL;++j){
   M::Sensory out=seed;
   if(M::starstar(static_cast<F>(invalid[j]),out)||!same(out,seed))return false;
  }
 }
 return true;
}
constexpr bool defaults() noexcept {
 M::Sensory s{};
 const M::Sensory zero{};
 return !s.taste_confirmed&&!M::starstar(F{},s)&&same(s,zero);
}
static_assert(defaults());
static_assert(seed_controls(0ULL));
static_assert(seed_controls(1ULL));
static_assert(seed_controls(2ULL));
}
int main(){
 if(!M::RELEASE_HOLD||M::NATIVE_QUALIFIED||M::INDEPENDENT_PENCE)return 1;
 if(!defaults())return 2;
 // Force a runtime read for the start index; this is not emitted-ISA proof.
 volatile U start=0ULL;
 const U first=start%3ULL;
 for(U i=0ULL;i<3ULL;++i)
  if(!seed_controls((first+i)%3ULL))return 3;
 return 0;
}
