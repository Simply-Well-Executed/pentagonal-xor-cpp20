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
#include "../shared/BIOFIZZ/BIOFIZZ_CANDIDATE_F_APERTURE_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::CANDIDATE_F_APERTURE_R01;
using W=A::W;
constexpr bool same(const A::Witness& a,const A::Witness& b) noexcept {
 return a.point.slot==b.point.slot&&a.point.centered==b.point.centered&&
 a.point.ordinate==b.point.ordinate&&a.half_span==b.half_span&&
 a.ceiling==b.ceiling&&a.margin==b.margin&&a.inside==b.inside;
}
constexpr bool corpus(W first) noexcept {
 if(first<0LL||first>7LL)return false;
 constexpr W sq[15]={49LL,36LL,25LL,16LL,9LL,4LL,1LL,0LL,1LL,4LL,9LL,16LL,25LL,36LL,49LL};
 constexpr W caps[8]={0LL,1LL,4LL,9LL,16LL,25LL,36LL,49LL};
 W yes=0LL,no=0LL;
 for(W k=0LL;k<8LL;++k){
  const W r=(first+k)%8LL;
  W row=0LL;
  for(W x=1LL;x<=15LL;++x){
   A::Witness w{};
   const bool inside=x>=8LL-r&&x<=8LL+r;
   if(!A::evaluate(x,r,w)||w.point.slot!=x||w.point.centered!=x-8LL||
      w.point.ordinate!=sq[x-1LL]||w.half_span!=r||w.ceiling!=caps[r]||
      w.margin!=caps[r]-sq[x-1LL]||w.inside!=inside)return false;
   if(inside){++yes;++row;}else ++no;
  }
  if(row!=2LL*r+1LL)return false;
 }
 A::Witness w{};
 if(!A::evaluate(8LL,7LL,w))return false;
 const auto seed=w;
 return yes==64LL&&no==56LL&&
 !A::evaluate(0LL,7LL,w)&&same(w,seed)&&
 !A::evaluate(16LL,7LL,w)&&same(w,seed)&&
 !A::evaluate(8LL,-1LL,w)&&same(w,seed)&&
 !A::evaluate(8LL,8LL,w)&&same(w,seed);
}
static_assert(corpus(0LL));
static_assert(A::RELEASE_HOLD&&!A::NATIVE_QUALIFIED);
}
int main(){
 volatile W start=0LL;
 return corpus(start%8LL)?0:1;
}
