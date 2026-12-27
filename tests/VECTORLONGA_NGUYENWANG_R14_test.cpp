/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/VECTORLONGA_NGUYENWANG_R14.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace W=SWE::VECTORLONGA_NGUYENWANG_R14;
namespace N=W::N;namespace M=W::M;
using S=W::Status;
constexpr bool fixtures() noexcept {
 N::SliceInput in{1,2,3,4,{{1,1},{2,1},{3,1}},{2,1},{{2,1},{3,1},{4,1}}};
 W::Report p{};
 if(W::evaluate(in,p)!=S::PASS||p.anchor!=2||p.down!=1||p.up!=5||
 p.chosen!=1||p.next_positive!=0||p.move!=W::Move::DECREASE_D||
 p.outcome!=W::Outcome::ZERO_BOUNDARY||
 !M::same(p.source.cell[1].purple,{0,1})||!M::same(p.source.cell[5].purple,{0,1})||
 !M::same(p.source.cell[0].purple,{1,1}))return false;
 // Both routes strictly positive after a larger numeric step.
 in.B[1]={3,1};in.B[2]={4,1};in.D[1]={2,1};in.D[0]={1,1};
 if(W::evaluate(in,p)!=S::PASS||p.chosen!=1||p.next_positive!=1||
 p.outcome!=W::Outcome::POSITIVE_BOUNDARY)return false;
 // Fractional step on D stays negative; unique negative is lost.
 in.D[1]={7,2};
 if(W::evaluate(in,p)!=S::HOLD||p.chosen!=W::none||p.source.negative!=2)return false;
 in.D[1]={2,1};in.C={3,1};
 if(W::evaluate(in,p)!=S::HOLD||p.source.negative||p.anchor!=W::none)return false;
 in.B[1]=in.B[0];
 if(W::evaluate(in,p)!=S::REJECTED||p.source.negative)return false;
 return true;
}
static_assert(fixtures());
int main(){
 if(!fixtures())return 1;
 unsigned cases=0,eligible=0;
 for(W::I b0=-3;b0<=3;++b0)for(W::I b1=b0+1;b1<=3;++b1)for(W::I b2=b1+1;b2<=3;++b2)
 for(W::I d0=-3;d0<=3;++d0)for(W::I d1=d0+1;d1<=3;++d1)for(W::I d2=d1+1;d2<=3;++d2)
 for(W::I c=-3;c<=3;++c){
  N::SliceInput in{1,2,3,4,{{b0,1},{b1,1},{b2,1}},{c,1},{{d0,1},{d1,1},{d2,1}}};
  unsigned count=0,anchor=W::none;
  for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)
   if(in.B[i].n+c-in.D[j].n<0){++count;anchor=3*i+j;}
  const bool ready=count==1&&b0+c-d2==-1;
  W::Report p{};const auto s=W::evaluate(in,p);++cases;
  if((s==S::PASS)!=ready)return 2;
  if(ready){++eligible;if(anchor!=2||p.anchor!=anchor||p.chosen!=1||p.move!=W::Move::DECREASE_D)return 3;}
  else if(s!=S::HOLD||p.chosen!=W::none)return 4;
 }
 return cases==8575&&eligible==700?0:5;
}
