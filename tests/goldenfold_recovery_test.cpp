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
int main(){return proofing()?0:1;}
