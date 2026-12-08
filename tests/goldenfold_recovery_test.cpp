// SPDX-License-Identifier: 0BSD
#include "../shared/FACTORIO.hpp"
#include "../shared/ERROR_RECOVERY.hpp"
namespace F=SWE::FACTORIO::STATION;
namespace K=SWE::physical_sciences::ERROR_RECOVERY::KGB;
constexpr bool fixture(unsigned cursor) noexcept {
 const auto f=F::FIXTURE_FOR(cursor);
 if(!f.valid)return false;
 K::STATE s{K::PHASE::DETECT,0,0,1,f.id};
 for(unsigned i=0;i<9;++i){
  K::WITNESS w{s.phase,1,f.id,10+i,100+i,true,true,true,true};
  if(f.composite ? i%3==0 : i+1==f.phase){
   auto bad=w;
   switch(f.composite?i+1:f.fault){
    case 1: bad.protocol=0;break;
    case 2: bad.authorized=false;break;
    case 3: bad.provenance=false;break;
    case 4: bad.case_id=0;break;
    case 5: bad.phase=K::PHASE::CLOSED;break;
    case 6: bad.essential_services_preserved=false;break;
    case 7: bad.postcondition=false;break;
    case 8: bad.record_id=0;break;
    case 9: bad.review_id=bad.record_id;break;
   }
   const auto rejected=K::ADVANCE(s,bad);
   if(rejected.status!=K::STATUS::REJECTED||
      rejected.next.phase!=s.phase||
      rejected.next.rejected!=s.rejected+1)return false;
   s=rejected.next;
  }
  const auto step=K::ADVANCE(s,w);
  if(step.next.accepted!=i+1)return false;
  s=step.next;
 }
 return s.phase==K::PHASE::CLOSED&&s.rejected==(f.composite?3u:1u);
}
constexpr bool proofing() noexcept {
 F::LEDGER ledger{};
 unsigned cursor=0;
 while(cursor<F::PROOFING){
  auto w=F::TRIM(cursor,F::CAPACITY);
  if(!w.count)return false;
  for(unsigned j=0;j<w.count;++j)
   ledger.result[cursor+j]=fixture(cursor+j)?F::RESULT::PASS:F::RESULT::FAIL;
  cursor+=w.count;
 }
 return ledger.qualified();
}
static_assert(proofing());
constexpr bool checkpoint_regression() noexcept {
 namespace E=K::EXECUTOR;
 E::CHECKPOINT c{1,2,{},0};
 K::WITNESS w[9]{};
 for(unsigned i=0;i<9;++i)
  w[i]={static_cast<K::PHASE>(i),1,2,10+i,100+i,true,true,true,true};
 if(E::RUN(c,w,6).valid)return false;
 auto first=E::RUN(c,w,5);
 if(!first.valid||first.consumed!=5)return false;
 auto resumed=E::RUN(first.checkpoint,w+5,4);
 if(!resumed.valid||resumed.consumed!=4)return false;
 auto closed=E::RESTORE(resumed.checkpoint);
 if(!closed.valid||closed.state.phase!=K::PHASE::CLOSED)return false;
 if(E::RUN(resumed.checkpoint,w,1).consumed!=0)return false;
 K::WITNESS bad[5]{};
 auto blocked=E::RUN(c,bad,5);
 if(!blocked.valid||blocked.consumed!=5)return false;
 if(E::RUN(blocked.checkpoint,w,1).consumed!=0)return false;
 auto invalid=E::RESTORE(blocked.checkpoint);
 if(!invalid.valid||invalid.state.rejected!=5)return false;
 auto tampered=resumed.checkpoint;
 tampered.count=15;
 if(E::RESTORE(tampered).valid)return false;
 return K::ADVANCE({K::PHASE::CLOSED,0,0,1,2},w[0]).status==K::STATUS::REJECTED;
}
static_assert(checkpoint_regression());
int main(){return proofing()&&checkpoint_regression()?0:1;}
