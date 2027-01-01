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
#include "../shared/BIOFIZZ/BIOFIZZ_CANDIDATE_F_LEAF_R01.hpp"
namespace {
namespace M=SWE::BIOFIZZ::CANDIDATE_F_LEAF_R01;
using U=M::U;using W=M::W;using F=M::Wireless;
constexpr U tags[9]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,1ULL<<63ULL,~0ULL};
constexpr U route_oracle[9][9]={{},{0ULL,0ULL,4ULL,5ULL},{},{},{},{},{},{},{}};
constexpr M::Ratio ratio_oracle[9]={{},{1337LL,100LL},{1111LL,25LL},{4444LL,25LL},{},{},{},{},{}};
constexpr M::PhaseRoute seeds[3]={{},{F::n,F::g,F::a,false},
 {static_cast<F>(~0ULL),F::ac,F::n,true}};
constexpr M::Ratio ratio_seeds[3]={{},{-7LL,3LL},{9LL,-5LL}};
constexpr bool same(M::PhaseRoute a,M::PhaseRoute b) noexcept {
 return a.from==b.from&&a.to==b.to&&a.derived==b.derived&&a.numeric_defined==b.numeric_defined;
}
constexpr bool same(M::Ratio a,M::Ratio b) noexcept {return a.n==b.n&&a.d==b.d;}
constexpr bool corpus(U first) noexcept {
 if(first>=9ULL)return false;
 U route_yes=0ULL,route_no=0ULL,ratio_yes=0ULL,ratio_no=0ULL;
 for(U s=0ULL;s<3ULL;++s)for(U k=0ULL;k<9ULL;++k){
  const U i=(first+k)%9ULL;
  const F from=static_cast<F>(tags[i]);
  auto ratio=ratio_seeds[s];
  const bool expected_ratio=ratio_oracle[i].d!=0LL;
  if(M::coefficient(from,ratio)!=expected_ratio)return false;
  if(expected_ratio)++ratio_yes;else ++ratio_no;
  if(!same(ratio,expected_ratio?ratio_oracle[i]:ratio_seeds[s]))return false;
  for(U j=0ULL;j<9ULL;++j){
   const F to=static_cast<F>(tags[j]);
   const U expected=route_oracle[i][j];
   auto route=seeds[s];
   if(M::keysvinline(from,to,route)!=(expected!=0ULL))return false;
   if(expected){
    ++route_yes;
    if(!same(route,{from,to,static_cast<F>(expected),false}))return false;
   }else{
    ++route_no;
    if(!same(route,seeds[s]))return false;
   }
  }
 }
 return route_yes==6ULL&&route_no==237ULL&&ratio_yes==9ULL&&ratio_no==18ULL;
}
static_assert(corpus(0ULL));
static_assert(M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED);
}
int main(){
 volatile U start=0ULL;
 return corpus(start%9ULL)?0:1;
}
