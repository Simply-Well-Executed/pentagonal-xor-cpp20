/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_SHADOW_R26.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace R=SWE::ARRI_SHADOW_R26;namespace B=R::B;namespace D=R::D;using S=R::Result;
constexpr bool geometry() noexcept {
 R::Formation g{};
 if(R::formation(2,-1,1,4,g)!=S::PASS||g.shear!=2||R::area2(g.restored[0])!=32768)return false;
 if(R::formation(4,4,4,4,g)!=S::HOLD||g.shear!=2)return false;
 return R::formation(0,0,0,0,g)==S::REJECTED&&g.shear==2;
}
static_assert(geometry());
int main(){
 if(!geometry())return 1;
 R::Formation g{};
 unsigned cases=0;
 for(unsigned d=1;d<=32;++d){
  const auto q=static_cast<R::I>(d);
  for(R::I k=-q;k<=q;++k){
   if(R::formation(k,0,0,d,g)!=S::PASS||g.shear!=k)return 2;
   ++cases;
  }
 }
 if(cases!=1088)return 3;
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 4;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 R::Report r{};
 if(R::run(m,s,{1,4},r)!=S::HOLD||r.tree_count)return 5;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 6;
 s.sample[s.count++]={1,7,1,2,3,10,1,4,true,-100000,-60000};
 if(R::run(m,s,{1,4},r)!=S::PASS||r.source_count!=63||r.derived_count!=1||
 r.tree_count!=64||r.tree_edges!=63||r.cast_count!=62||r.visible!=8||r.hidden!=56||
 r.shadow.kind!=R::Kind::SHADOW||r.shadow.local!=64||r.parent.local!=1||
 r.position.d!=4||r.position.x!=0||r.position.y!=-512||
 r.prior.log[1].snr_mdb!=-40000)return 7;
 for(unsigned i=0;i<62;++i)
  if(r.cast[i].recipient.local!=i+2||r.cast[i].recipient.source!=7||
   r.cast[i].origin.kind!=R::Kind::SHADOW||r.cast[i].portion.n!=1||
   r.cast[i].portion.d!=248)return 8;
 if(R::run(m,s,{4,4},r)!=S::REJECTED||r.tree_count!=64)return 9;
 return 0;
}
