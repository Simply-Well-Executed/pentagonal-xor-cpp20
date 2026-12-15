// SPDX-License-Identifier: 0BSD
#include "../shared/ALLISEE_LOT21_REPLICATED_STORE.hpp"
namespace O=GLONASS::ALLISEE::ODBD;
namespace J=O::LOT21;
namespace S=J::REPLICATED_STORE;
struct BACKEND {
 J::OBSERVED intent[3]{},result[3]{};
 bool fail_intent[3]{},fail_result[3]{};
 J::OBSERVED observe(O::U node,const J::RECORD&,J::KIND k) noexcept {
  if(node<1||node>3)return {J::PRESENCE::UNREADABLE,{}};
  return k==J::KIND::INTENT?intent[node-1]:result[node-1];
 }
 S::WRITE publish(O::U node,const J::RECORD& r) noexcept {
  if(node<1||node>3)return S::WRITE::FAILED;
  unsigned i=static_cast<unsigned>(node-1);
  auto& slot=r.kind==J::KIND::INTENT?intent[i]:result[i];
  if(slot.state!=J::PRESENCE::MISSING)return S::WRITE::EXISTS;
  if(r.kind==J::KIND::INTENT?fail_intent[i]:fail_result[i])return S::WRITE::FAILED;
  J::WIRE w{};if(!J::encode(r,w))return S::WRITE::FAILED;
  slot={J::PRESENCE::PRESENT,w};return S::WRITE::NEW;
 }
};
int main(){
 const O::U members[]={1,2,3};
 J::RECORD r{};r.kind=J::KIND::INTENT;
 r.intent={{1,2,3,4,5,6,O::FORMAT::PDF},0,15,{},true};r.printer[0]=L'A';
 auto done=r;done.kind=J::KIND::RESULT;
 done.receipt={r.intent.request,7,15,J::W::RESULT::ACCEPTED};
 BACKEND b{};b.fail_intent[2]=true;
 S::STORE<2,BACKEND> store(b,members);
 if(!store.persist_new(r)||store.intent_count()!=2||store.persist_new(r))return 1;
 if(!store.persist_new(done)||store.result_count()!=2||store.persist_new(done))return 2;
 S::STORE<2,BACKEND> restart(b,members);
 if(restart.persist_new(r))return 3;
 BACKEND primary{};primary.fail_intent[0]=true;
 S::STORE<2,BACKEND> p(primary,members);
 if(p.persist_new(r)||p.intent_count()||primary.intent[1].state!=J::PRESENCE::MISSING)return 4;
 BACKEND partial{};partial.fail_intent[1]=partial.fail_intent[2]=true;
 S::STORE<2,BACKEND> q(partial,members);
 if(q.persist_new(r)||q.intent_count()!=1||q.persist_new(done))return 5;
 S::STORE<2,BACKEND> q2(partial,members);
 if(q2.persist_new(r))return 6;
 BACKEND lost{};lost.fail_result[1]=lost.fail_result[2]=true;
 S::STORE<2,BACKEND> l(lost,members);
 if(!l.persist_new(r)||l.persist_new(done)||l.result_count()!=1)return 7;
 BACKEND unreadable{};unreadable.intent[2].state=J::PRESENCE::UNREADABLE;
 S::STORE<2,BACKEND> u(unreadable,members);
 if(u.persist_new(r)||u.intent_count())return 8;
 return S::AUTO_RETRY||S::AUTO_PROMOTION?9:0;
}
