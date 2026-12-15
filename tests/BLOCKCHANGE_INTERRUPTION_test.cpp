// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_QJECTS.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
namespace A=P::ACCOUNTING;
// Synthetic retained media; failure may occur before or after a side effect.
struct STORE {
 unsigned cut{},calls{};
 P::OBSERVED intent{},commit{};
 P::BLOCK data{};
 bool available=false;
 bool persist_new(const P::RECORD& r,const P::WIRE& wire) noexcept {
  ++calls;
  if((calls==1&&cut==1)||(calls==3&&cut==5))return false;
  auto& dst=r.kind==P::KIND::INTENT?intent:commit;
  dst={P::PRESENCE::PRESENT,wire};
  return !((calls==1&&cut==2)||(calls==3&&cut==6));
 }
 bool write_flush_read(C::U,const P::BLOCK& b,P::BLOCK& out) noexcept {
  ++calls;
  if(cut==3)return false;
  data=b;available=true;
  if(cut==4){data.bytes[4095]^=1;return false;}
  out=data;return true;
 }
};
int main(){
 C::F::FRAME f{};C::H::Digest seal{};
 if(!C::F::encode({{4,3},8,12,34},f)||!C::F::digest(f.bytes,f.size,seal))return 1;
 P::RECORD r{P::KIND::INTENT,1,{{1,2,3,4},0,f.size,1,seal,C::STATE::WRITEBACK_PENDING}};
 const P::WRITEBACK outcomes[]={P::WRITEBACK::OBSERVED,P::WRITEBACK::INTENT_UNCERTAIN,
 P::WRITEBACK::INTENT_UNCERTAIN,P::WRITEBACK::DATA_UNCERTAIN,P::WRITEBACK::DATA_UNCERTAIN,
 P::WRITEBACK::COMMIT_UNCERTAIN,P::WRITEBACK::COMMIT_UNCERTAIN};
 for(unsigned cut=0;cut<7;++cut){
  STORE store{};store.cut=cut;
  P::SESSION<2> session{};
  if(session.append(store,r,f)!=outcomes[cut]||!session.reserved(0)||
     session.blocked()!=(cut!=0)||session.committed()!=(cut==0?1U:0U))return 2;
  if(cut){
   const auto calls=store.calls;
   auto next=r;next.sequence=2;next.page.offset=4096;next.page.key.object=3;
   if(session.append(store,next,f)!=P::WRITEBACK::HOLD||store.calls!=calls||
      session.reserved(4096))return 3;
  }
  P::BATCH_SCAN scan{};
  scan.observe(1,store.intent,store.commit,store.available?&store.data:nullptr);
  A::LEDGER ledger{};
  if(!A::derive(scan,true,ledger)||!ledger.account.conserved())return 4;
  const bool verified=cut==0||cut==6;
  if(scan.prefix!=C::U(verified)||ledger.account.accepted!=C::U(verified)||
     ledger.account.quarentines!=C::U(cut==1)||
     ledger.account.quagmires!=C::U(cut>=2&&cut<=5)||
     ledger.account.quandries!=0)return 5;
  if(scan.result(true)!=(verified?P::SCAN::CONSISTENT:P::SCAN::RECONCILE))return 6;
  // An observed commit after lost acknowledgement never unblocks the writer.
  if(cut==6&&!session.blocked())return 7;
 }
 return P::NATIVE_QUALIFIED||P::EVICTION_AUTHORIZED?8:0;
}
