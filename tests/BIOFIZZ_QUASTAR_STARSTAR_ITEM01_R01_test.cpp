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
using U=M::U;using F=M::Wireless;
static_assert(sizeof(U)==8&&sizeof(M::W)==8);
// Independent literal expectations, not derived from starstar() or coefficient().
constexpr M::Starstar expected[3]={
 {F::n,{1337LL,100LL},666LL,M::Flavor::banana,M::Taste::sweet,false},
 {F::b,{4444LL,25LL},999LL,M::Flavor::coconut,M::Taste::savory,false},
 {F::g,{1111LL,25LL},1388LL,M::Flavor::toast,M::Taste::tangy,false}
};
constexpr bool same(const M::Starstar& a,const M::Starstar& b) noexcept {
 return a.profile==b.profile&&a.coefficient.n==b.coefficient.n&&
 a.coefficient.d==b.coefficient.d&&a.arc_j==b.arc_j&&a.flavor==b.flavor&&
 a.taste==b.taste&&a.taste_confirmed==b.taste_confirmed;
}
constexpr bool controls() noexcept {
 constexpr U invalid[5]={0ULL,4ULL,5ULL,6ULL,~0ULL};
 for(U i=0ULL;i<3ULL;++i){
  M::Starstar s{};
  if(!M::starstar(expected[i].profile,s)||!same(s,expected[i]))return false;
  for(U j=0ULL;j<3ULL;++j){
   s=expected[i];
   if(!M::starstar(expected[j].profile,s)||!same(s,expected[j]))return false;
  }
  for(U j=0ULL;j<5ULL;++j){
   s=expected[i];
   if(M::starstar(static_cast<F>(invalid[j]),s)||!same(s,expected[i]))return false;
  }
 }
 return true;
}
static_assert(controls());
}
int main(){
 return controls()&&M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE?0:1;
}
