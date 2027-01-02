/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R07_SCHEDULER.hpp"
namespace S=GLONASS::BIOFIZZ::FLEC_R07::SCHEDULER;
namespace M=S::M;
int main(){
 unsigned cases=0;
 for(unsigned count=1;count<=S::CAP;++count)for(unsigned limit=1;limit<=S::CAP;++limit){
  S::INPUT x{};x.base_bytes=M::PAGE;x.count=count;x.worker_limit=limit;
  for(unsigned i=0;i<count;++i)x.job[i]={{i+1,i+1},M::PAGE,M::PAGE,M::PAGE,M::PAGE};
  S::PLAN g{},v{};
  if(!S::schedule(S::MODE::GOLDEN,x,g)||!S::schedule(S::MODE::VAMPIRE,x,v)||
     g.waves!=(count+limit-1)/limit||v.waves!=count||
     g.peak_pages!=1+4*(count<limit?count:limit)||v.peak_pages!=5)return 1;
  for(unsigned i=0;i<count;++i)if(g.dispatch[i].wave!=i/limit||g.dispatch[i].worker!=i%limit||
      v.dispatch[i].wave!=i||v.dispatch[i].worker)return 2;
  ++cases;
 }
 S::INPUT x{};x.base_bytes=M::CEILING-8*M::PAGE;x.count=3;x.worker_limit=8;
 for(unsigned i=0;i<3;++i)x.job[i]={{i+1,i+1},M::PAGE,M::PAGE,M::PAGE,M::PAGE};
 S::PLAN g{};
 if(!S::schedule(S::MODE::GOLDEN,x,g)||g.waves!=2||g.peak_pages!=M::MAX_PAGES)return 3;
 S::LEDGER a{},b{};a.count=b.count=3;
 for(unsigned i=0;i<3;++i){a.value[i]={g.dispatch[2-i].token,3-i,true};b.value[i]={g.dispatch[i].token,i+1,true};}
 for(unsigned mask=0;mask<8;++mask){
  for(unsigned i=0;i<3;++i)a.value[2-i].present=(mask&(1u<<i))!=0;
  S::COMPARISON c{};
  if(!S::reconcile(g,a,b,c)||c.missing!=(7u^mask)||c.contradicted||
     c.status!=(mask==7?S::STATUS::MATCH:S::STATUS::HAZARD))return 4;
 }
 S::COMPARISON c{};a.value[1].token=a.value[0].token;
 if(S::reconcile(g,a,b,c))return 5;
 x.job[1].token.generation=1;
 if(S::schedule(S::MODE::GOLDEN,x,g)||g.waves!=2)return 6;
 return cases==64&&S::fixture()&&S::RELEASE_HOLD?0:7;
}
