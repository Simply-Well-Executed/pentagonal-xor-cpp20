/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_BIRD_TWIN_WEIGHT_MAP_R19.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace B=SWE::ARRI_BIRD_TWIN_WEIGHT_MAP_R19;
using S=B::Result;
constexpr bool fixture() noexcept {
 B::Map m{};B::Curve c{};
 if(!B::initialize(7,2,-2,1,m)||m.count!=4||
 m.record[0].kind!=B::Kind::MAP||m.record[1].kind!=B::Kind::ROOT||
 B::evaluate(m,2,1,1,c)!=S::PASS||c.value.n!=-6||c.value.d!=4||
 c.tree_id!=1||c.height!=2||c.weight!=-2||
 B::evaluate(m,3,1,1,c)!=S::PASS||c.value.n!=3||c.value.d!=4||
 B::evaluate(m,0,0,1,c)!=S::REJECTED||c.index!=3||
 B::evaluate(m,3,3,1,c)!=S::REJECTED||c.index!=3)return false;
 auto bad=m;bad.record[3].height=3;
 if(B::valid(bad)||B::children(bad,2,1,1,1)!=S::REJECTED)return false;
 if(B::children(m,2,5,1,-1)!=S::PASS||m.record[4].height!=5||
 m.record[5].height!=5||m.record[2].height!=2||
 B::children(m,2,5,1,-1)!=S::HOLD||m.count!=6)return false;
 return B::valid(m);
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 B::Map m{};
 if(!B::initialize(1,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,1,-1)!=S::PASS)return 3;
 if(m.count!=64||m.record[63].depth!=5||!B::valid(m)||
 B::children(m,32,1,1,1)!=S::HOLD)return 4;
 unsigned checks=0;
 for(B::U h=1;h<=5;++h)for(B::I w=-5;w<=5;++w){
  if(!w)continue;
  if(!B::initialize(1,h,w,-w,m))return 5;
  for(B::U d=1;d<=16;++d){
   const B::I q=static_cast<B::I>(h*d);
   for(B::I n=-q;n<=q;++n){
    B::Curve c{};
    if(B::evaluate(m,2,n,d,c)!=S::PASS||
     c.value.n!=w*(q-n)*(q+n)||c.value.d!=static_cast<B::U>(q*q)||
     ((n==q||n==-q)&&c.value.n))return 6;
    ++checks;
   }
  }
 }
 return checks==41600?0:7;
}
