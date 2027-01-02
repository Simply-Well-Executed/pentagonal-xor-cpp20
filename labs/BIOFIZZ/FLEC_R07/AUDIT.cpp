/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R07_AUDIT.hpp"
namespace A=GLONASS::BIOFIZZ::FLEC_R07::AUDIT;
int main(){
 A::EXPECTED e[A::MODULES]{};A::DIGEST h{};h.byte[0]=1;
 for(unsigned i=0;i<A::MODULES;++i)e[i]={i+1,1,h};
 for(unsigned mask=0;mask<=A::ALL;++mask){
  A::INPUT in{};A::LEDGER l{};
  for(unsigned j=0;j<A::GATES;++j)if(mask&(1u<<j))
   in.record[in.count++]={1,1,2,j+1,static_cast<A::GATE>(j),A::FINDING::RECORDED_MATCH,h,h};
  if(!A::reconcile(e,in,l)||l.module[0].missing!=(A::ALL^mask)||
   l.module[0].recorded!=mask||l.module[0].contradicted||
   l.structurally_complete!=unsigned(mask==A::ALL)||l.accepted||!l.release_hold)return 1;
 }
 A::INPUT in{};A::LEDGER l{};
 for(unsigned i=0;i<A::MODULES;++i)for(unsigned j=0;j<A::GATES;++j)
  in.record[in.count++]={i+1,1,2,i*A::GATES+j+1,static_cast<A::GATE>(j),A::FINDING::RECORDED_MATCH,h,h};
 if(!A::reconcile(e,in,l)||l.structurally_complete!=A::MODULES||l.accepted||!l.release_hold)return 2;
 in.record[0].finding=A::FINDING::RECORDED_CONTRADICTION;
 if(!A::reconcile(e,in,l)||l.structurally_complete!=4||l.module[0].contradicted!=1)return 3;
 in.record[1].gate=in.record[0].gate;
 if(A::reconcile(e,in,l)||l.module[0].contradicted!=1)return 4;
 return A::fixture()&&A::RELEASE_HOLD&&!A::LOT42_AUTHORIZED?0:5;
}
