/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_SHADOW_MITOSIS_R27.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace M=SWE::ARRI_SHADOW_MITOSIS_R27;namespace B=M::B;namespace D=M::D;using S=M::Result;
int main(){
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 1;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 M::Report r{};
 if(M::run(m,s,{1,4},r)!=S::HOLD||r.count)return 2;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 3;
 for(unsigned mode=0;mode<3;++mode){
  s.count=0;
  if(mode)for(unsigned i=1;i<64;++i)
   s.sample[s.count++]={i,7,1,2,3,mode==1?10u:21u,i,4,true,-100000,-60000};
  if(M::run(m,s,{1,4},r)!=S::PASS||r.count!=63||r.covered!=64||r.edges!=63||
   r.bond[0].source.local!=1||r.denominator!=4)return 4;
  for(unsigned i=0;i<63;++i){
   const auto& b=r.bond[i];const auto p=r.history.prior.expanded.mark[i].point;
   if(b.source.local!=i+1||b.source.source!=7||b.shadow.local!=64||
    b.shadow.kind!=M::R::Kind::SHADOW||b.share.n!=1||b.share.d!=252||
    b.sum.x+b.difference.x!=8*p.x||b.sum.y+b.difference.y!=8*p.y||
    b.sum.x-b.difference.x!=2*r.shadow_witness.x||
    b.sum.y-b.difference.y!=2*r.shadow_witness.y||
    (mode==2&&b.compact_owner!=1))return 5;
  }
 }
 if(M::run(m,s,{4,4},r)!=S::REJECTED||r.covered!=64)return 6;
 M::Cadence c{};return M::cadence(2,-1,1,4,c)==S::PASS&&c.shear==2?0:7;
}
