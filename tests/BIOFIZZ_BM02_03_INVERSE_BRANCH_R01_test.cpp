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
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_03_INVERSE_BRANCH_R01.hpp"
namespace {
namespace B=SWE::BIOFIZZ::BM02_03_INVERSE_BRANCH_R01;
using W=B::W;using U=B::U;using S=B::Status;
// Independently expressed monotonic-arc range oracle (same author, not PENCE).
constexpr U oracle(W n,W d) noexcept {
 constexpr W ends[]={3LL,4LL,3LL,4LL,3LL,-5LL,3LL};
 U mask=0ULL;
 for(W i=0LL;i<6LL;++i){
  const W a=ends[i]*d,b=ends[i+1LL]*d;
  if(a<b?(n>=a&&n<b):(n<=a&&n>b))mask|=1ULL<<static_cast<U>(i);
 }
 return mask;
}
constexpr bool verify(W n,W d) noexcept {
 const auto w=B::solve({n,d});const U expected=oracle(n,d);
 const auto s=expected?S::solution_candidate:S::no_solution;
 W count=0LL;for(W i=0LL;i<6LL;++i)if(expected&(1ULL<<static_cast<U>(i)))++count;
 return w.status==s&&w.source.numerator==n&&w.source.denominator==d&&
  w.discriminant_numerator==4LL*d-n&&!(w.left&w.right)&&
  (w.left|w.right)==expected&&w.count==count;
}
constexpr bool endpoints() noexcept {
 constexpr W values[]={-6LL,-5LL,0LL,3LL,4LL,5LL};
 constexpr U left[]={0ULL,32ULL,48ULL,17ULL,10ULL,0ULL};
 constexpr U right[]={0ULL,0ULL,0ULL,4ULL,0ULL,0ULL};
 for(W i=0LL;i<6LL;++i){
  const auto w=B::solve({values[i],1LL});
  if(!verify(values[i],1LL)||w.left!=left[i]||w.right!=right[i])return false;
 }
 const auto v=B::solve({7LL,2LL});
 return v.left==9ULL&&v.right==6ULL&&v.count==4LL;
}
constexpr bool guards() noexcept {
 constexpr B::Ratio bad[]={{0LL,0LL},{1LL,-1LL},{1000001LL,1LL},{-1000001LL,1LL},
 {0LL,1000001LL},{9223372036854775807LL,1LL},{-9223372036854775807LL-1LL,1LL},
 {0LL,9223372036854775807LL}};
 for(const auto& x:bad){const auto w=B::solve(x);if(w.status!=S::invalid_domain||
  w.count||w.left||w.right||w.discriminant_numerator||
  w.source.numerator!=x.numerator||w.source.denominator!=x.denominator)return false;}
 return true;
}
bool census() noexcept {
 W counts[5]{},cases=0LL,scale=0LL,edge=0LL;
 for(W d=1LL;d<=128LL;++d)for(W n=-6LL*d;n<=5LL*d;++n){
  if(!verify(n,d))return false;
  const auto a=B::solve({n,d}),b=B::solve({2LL*n,2LL*d});
  if(a.left!=b.left||a.right!=b.right||a.count!=b.count||a.status!=b.status||
     2LL*a.discriminant_numerator!=b.discriminant_numerator)return false;
  ++counts[a.count];++cases;++scale;
 }
 constexpr W den[]={1LL,2LL,127LL,199999LL,200000LL};
 constexpr W critical[]={-5LL,3LL,4LL};
 for(W d:den)for(W x:critical)for(W delta=-1LL;delta<=1LL;++delta){
  const W n=x*d+delta;if(n < -B::LIMIT||n>B::LIMIT)continue;
  if(!verify(n,d))return false;++edge;
 }
 return cases==90944LL&&scale==90944LL&&edge==44LL&&counts[0]==16512LL&&counts[1]==128LL&&counts[2]==66048LL&&counts[3]==128LL&&counts[4]==8128LL;
}
// Runtime transport is canonical signed decimal, bounded before multiply.
bool parse(const char* s,W& out) noexcept {
 if(!s||!*s)return false;
 W i=0LL;const bool neg=s[0]=='-';if(neg)++i;
 if(s[i]<'0'||s[i]>'9'||(s[i]=='0'&&(neg||s[i+1LL]!=0)))return false;
 W v=0LL,digits=0LL;
 while(s[i]!=0){
  if(digits>=7LL||s[i]<'0'||s[i]>'9')return false;
  const W digit=static_cast<W>(s[i])-static_cast<W>('0');
  if(v>(B::LIMIT-digit)/10LL)return false;
  v=v*10LL+digit;++i;++digits;
 }
 out=neg?-v:v;return true;
}
static_assert(endpoints()&&guards());
}
int main(int argc,char** argv){
 if(!B::RELEASE_HOLD||B::NATIVE_QUALIFIED||B::INDEPENDENT_PENCE)return 30;
 if(argc==1)return endpoints()&&guards()&&census()?0:1;
 // External numerator, denominator and expected six-bit arc mask.
 if(argc!=4||!argv)return 10;
 W n=0LL,d=0LL,expected=0LL;
 if(!parse(argv[1],n)||!parse(argv[2],d)||!parse(argv[3],expected)||expected<0LL||expected>63LL)return 11;
 const auto w=B::solve({n,d});
 if(w.status==S::invalid_domain)return 12;
 return verify(n,d)&&(w.left|w.right)==static_cast<U>(expected)?0:20;
}
