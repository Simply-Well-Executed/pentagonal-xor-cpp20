/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_BIRD_CHILD_MAP_R18.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace B=SWE::ARRI_BIRD_CHILD_MAP_R18;
using S=B::Result;
constexpr bool fixtures() noexcept {
 B::Map m{};B::Curve c{};
 if(!B::initialize(1,2,-3,m)||m.count!=3||
 B::evaluate(m,1,0,1,c)!=S::PASS||c.y.n!=2||
 B::evaluate(m,2,0,1,c)!=S::PASS||c.y.n!=-3||
 B::evaluate(m,2,1,2,c)!=S::PASS||c.y.n!=-9||c.y.d!=4||
 B::evaluate(m,2,2,2,c)!=S::PASS||c.y.n||
 B::children(m,1,4,5)!=S::PASS||m.child[3].parent!=1||
 m.child[3].depth!=2||m.child[4].address!=1||
 B::children(m,1,4,5)!=S::HOLD||m.count!=5||
 B::evaluate(m,0,0,1,c)!=S::REJECTED||c.id!=2)return false;
 auto bad=m;bad.child[4].address=2;
 if(B::valid(bad)||B::children(bad,2,1,1)!=S::REJECTED)return false;
 return B::valid(m);
}
static_assert(fixtures());
int main(){
 if(!fixtures())return 1;
 B::Map m{};
 if(!B::initialize(1,1,1,m))return 2;
 for(unsigned i=1;i<31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 3;
 if(m.count!=63||B::children(m,31,1,1)!=S::HOLD||!B::valid(m))return 4;
 unsigned checks=0;
 for(B::I h=-5;h<=5;++h){
  if(!h)continue;
  if(!B::initialize(1,h,-h,m))return 5;
  for(B::U d=1;d<=32;++d)for(B::I n=-static_cast<B::I>(d);n<=static_cast<B::I>(d);++n){
   B::Curve c{};
   if(B::evaluate(m,1,n,d,c)!=S::PASS||c.y.n!=h*(static_cast<B::I>(d*d)-n*n)||
    c.y.d!=d*d||((n==static_cast<B::I>(d)||n==-static_cast<B::I>(d))&&c.y.n))return 6;
   ++checks;
  }
 }
 return checks==10880?0:7;
}
