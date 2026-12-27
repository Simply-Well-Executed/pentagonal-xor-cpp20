/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_E_JIG_SNR_SEQUENCE_R25.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace J=SWE::ARRI_E_JIG_SNR_SEQUENCE_R25;
namespace D=J::D;namespace B=J::B;using S=J::Result;
constexpr D::Sample sample(unsigned i,D::U tick,D::I signal,D::I noise) noexcept {
 return {i,7,1,2,3,tick,i+1,4,true,signal,noise};
}
constexpr bool fixture() noexcept {
 J::Log l{};auto s=sample(0,10,-100000,-60000);
 if(J::logs(s,l)!=S::PASS||l.snr_mdb!=-40000||!l.Q.unit_consistent||
 l.Q.jig_calibrated||l.E[0].c!=7||l.E[1].c!=14||l.E[2].a!=24||
 l.D[2].signal!=-129960||l.D[2].noise!=-89960)return false;
 for(unsigned i=0;i<3;++i)
  if(l.B[i].snr_mdb!=-40000||l.C[i].snr_mdb!=-40000||l.D[i].snr_mdb!=-40000)return false;
 s.power_known=false;
 if(J::logs(s,l)!=S::HOLD||l.snr_mdb!=-40000)return false;
 return J::canonical_area_x1e17==2864498081537971875ULL;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 const J::I values[]={-300000,-100000,-80000,-60000,-40000,-1000,0,1000,40000,60000,80000,100000,300000};
 unsigned cells=0;
 for(auto a:values)for(auto b:values){
  J::Log l{};if(J::logs(sample(0,10,a,b),l)!=S::PASS)return 2;
  for(unsigned i=0;i<3;++i){
   if(l.B[i].snr_mdb!=a-b||l.C[i].snr_mdb!=a-b||l.D[i].snr_mdb!=a-b)return 3;
   cells+=3;
  }
 }
 if(cells!=1521)return 4;
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 5;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 6;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 J::Report r{};
 if(J::detail::compact(m,r.deduplex,r.compact)!=S::REJECTED)return 13;
 for(unsigned mask=0;mask<256;++mask){
  s.count=0;
  for(unsigned i=1;i<64;++i){
   unsigned a=i;while(m.record[a].depth>3)a=m.record[a].parent;
   const bool outside=m.record[a].depth==3&&(mask&(1u<<(a-8)));
   s.sample[s.count++]=sample(i,outside?21u:10u,-100000,-60000);
  }
  if(J::run(m,s,r)!=S::PASS||r.expanded.count!=63||r.mirror.count!=63||
   r.deduplex.count!=15||r.compact.count!=7||r.compact.projection.identities!=63||
   r.order[0]!=J::Stage::EXPANDED||r.order[1]!=J::Stage::DUPLOT||
   r.order[2]!=J::Stage::DEDUPLEX||r.order[3]!=J::Stage::COMPACT)return 7;
  for(unsigned i=1;i<64;++i)
   if(!r.log_known[i]||r.log[i].snr_mdb!=-40000||
    r.mirror.mark[i-1].point.x!=-r.expanded.mark[i-1].point.x)return 8;
 }
 // All outside: expansion still contains every identity, only then stub.
 for(unsigned i=0;i<s.count;++i)s.sample[i].tick=21;
 if(J::run(m,s,r)!=S::PASS||r.expanded.count!=63||
 r.deduplex.count!=1||r.compact.count!=1||r.compact.projection.stub[1].outside!=63)return 9;
 s.sample[1].requested=0;
 if(J::run(m,s,r)!=S::REJECTED||r.compact.count!=1)return 10;
 // Non-breadth-first append order is valid; owner IDs are not heap indices.
 B::Map sparse{};if(!B::initialize(7,1,1,-1,sparse)||
 B::children(sparse,3,1,-1)!=S::PASS||B::children(sparse,4,1,-1)!=S::PASS||
 B::children(sparse,2,1,-1)!=S::PASS)return 11;
 s.count=0;
 return J::run(sparse,s,r)==S::PASS&&r.expanded.count==9&&r.deduplex.count==9&&
 r.compact.count==7&&r.compact.projection.stub[4].identities==3?0:12;
}
