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
namespace {
using W=long long;
static_assert(sizeof(W)==8);
constexpr bool recurrence() noexcept {
 W previous=-2LL,current=8LL,factorial=1LL,p3=1LL,p1=1LL,equality=0LL;
 for(W n=1LL;n<=12LL;++n){
  // Up to 12!: 479001600; powers at most 3^12=531441.
  factorial*=n;p3*= -3LL;p1*= -1LL;
  const W b=n==1LL?previous:current;
  if(b!=p3-p1)return false;
  const W mag=b<0LL?-b:b;
  if(3LL*mag>13LL*factorial)return false;
  if(3LL*mag==13LL*factorial){if(n!=3LL)return false;++equality;}
  if(n>=2LL&&n<12LL){const W next=-4LL*current-3LL*previous;previous=current;current=next;}
 }
 return equality==1LL;
}
constexpr W branch_count(W q) noexcept {
 // a=q/4; left branch includes vertex, right excludes it.
 const W left=q>=-20LL&&q<=16LL?(q==-20LL?1LL:2LL):0LL;
 const W right=q>=12LL&&q<16LL?(q==12LL?1LL:2LL):0LL;
 return left+right;
}
constexpr bool trigonometry() noexcept {
 for(W q=-24LL;q<=20LL;++q){
  const W want=q==-20LL?1LL:((q>-20LL&&q<12LL)||q==16LL)?2LL:
   q==12LL?3LL:(q>12LL&&q<16LL)?4LL:0LL;
  if(branch_count(q)!=want)return false;
 }
 return true;
}
constexpr bool cubic() noexcept {
 // beta=p/100. k denominator 1000000, S denominator 10000.
 for(W p=-99LL;p<=99LL;++p){
  const W k=30000LL*p-p*p*p;
  const W s=150000LL-6LL*p*p;
  constexpr W two=2000000LL;
  if(k<=-two||k>=two||s<=90000LL||s>150000LL)return false;
  // Signs at x=-2,-1,1,2 respectively: -, +, -, +.
  if(k-two>=0LL||k+two<=0LL||k-two>=0LL||k+two<=0LL)return false;
  if((p==0LL)!=(s==150000LL))return false;
 }
 return true;
}
constexpr bool tensor() noexcept {
 // Exact squared real amplitudes, denominator four. For these specific
 // zero-supported matrices det^2=(b^2*c^2); not a general phase oracle.
 constexpr W weights[2][4]={{1LL,1LL,2LL,0LL},{0LL,2LL,2LL,0LL}};
 constexpr W expected_det_num[2]={2LL,4LL}; // denominator sixteen
 for(W i=0LL;i<2LL;++i){
  const W a=weights[i][0],b=weights[i][1],c=weights[i][2],d=weights[i][3];
  if(a+b+c+d!=4LL||a*d!=0LL||b*c!=expected_det_num[i])return false;
  if(b*c==0LL)return false;
 }
 return true;
}
constexpr bool all() noexcept {return recurrence()&&trigonometry()&&cubic()&&tensor();}
static_assert(all());
}
int main(){return all()?0:1;}
