// SPDX-License-Identifier: 0BSD
#include "../shared/ALLISEE_LOT21_COORDINATOR.hpp"
namespace O=GLONASS::ALLISEE::ODBD;
namespace J=O::LOT21;
struct STORE {
 J::OBSERVED intent{},result{};
 bool fail_intent=false,fail_result=false;
 bool persist_new(const J::RECORD& r) noexcept {
  auto& slot=r.kind==J::KIND::INTENT?intent:result;
  if(slot.state!=J::PRESENCE::MISSING||
     (r.kind==J::KIND::INTENT?fail_intent:fail_result))return false;
  J::WIRE wire{};if(!J::encode(r,wire))return false;
  slot={J::PRESENCE::PRESENT,wire};return true;
 }
};
struct SENDER {
 unsigned calls{};
 J::W::RESULT outcome=J::W::RESULT::ACCEPTED;
 J::W::RECEIPT send(J::R::ATTEMPT& a,const J::R::TARGET& t,const J::R::INTENT& i,
 J::W::HANDOFF& h,const J::L::DOCUMENT& d) noexcept {
  if(!a.claim(t,i,h,d))return {};
  ++calls;
  J::W::RECEIPT r{h.request,outcome==J::W::RESULT::REJECTED?0UL:9UL,
   outcome==J::W::RESULT::ACCEPTED?d.length:0UL,outcome};
  if(!J::W::record(h,r))return {};return r;
 }
};
int main(){
 J::L::DOCUMENT d{};d.length=3;d.bytes[0]='a';d.bytes[1]='b';d.bytes[2]='c';
 O::REQUEST q{1,2,3,4,5,6,O::FORMAT::PDF};
 J::R::INTENT i{q,0,3,{},true};
 if(!O::P::payload_hash(d.bytes,d.length,i.digest))return 1;
 J::W::HANDOFF h{q,0,3,true,false,{}};
 const auto initial_h=h;
 J::R::TARGET t{L"Fixture only",true,true};
 J::RECORD expected{};
 if(!J::prepare(t,i,h,d,expected))return 2;
 J::WIRE wire{};J::RECORD decoded{};
 if(!J::encode(expected,wire)||!J::decode(wire,decoded)||!J::same_intent(expected,decoded))return 3;
 for(unsigned n=0;n<J::SIZE;++n){auto corrupt=wire;corrupt.bytes[n]^=1;
  if(J::decode(corrupt,decoded))return 4;}
 STORE s{};SENDER sender{};
 s.fail_intent=true;
 if(J::execute(s,sender,t,i,h,d).state!=J::SUBMISSION::INTENT_NOT_COMMITTED||sender.calls)return 5;
 s.fail_intent=false;s.fail_result=true;
 if(J::execute(s,sender,t,i,h,d).state!=J::SUBMISSION::RESULT_NOT_COMMITTED||sender.calls!=1)return 6;
 if(J::recover(expected,s.intent,s.result)!=J::RECOVERY::RECONCILE)return 7;
 h=initial_h;s.fail_result=false;
 if(J::execute(s,sender,t,i,h,d).state!=J::SUBMISSION::INTENT_NOT_COMMITTED||sender.calls!=1)return 8;
 STORE fresh{};h=initial_h;
 if(J::execute(fresh,sender,t,i,h,d).state!=J::SUBMISSION::RECORDED||sender.calls!=2||
 J::recover(expected,fresh.intent,fresh.result)!=J::RECOVERY::ACCEPTED)return 9;
 auto wrong=expected;wrong.printer[0]=L'X';
 if(J::recover(wrong,fresh.intent,fresh.result)!=J::RECOVERY::CONTRADICTED)return 10;
 STORE uncertain{};h=initial_h;sender.outcome=J::W::RESULT::UNCERTAIN;
 if(J::execute(uncertain,sender,t,i,h,d).state!=J::SUBMISSION::RECORDED||
 J::recover(expected,uncertain.intent,uncertain.result)!=J::RECOVERY::RECONCILE)return 11;
 STORE denied{};h=initial_h;sender.outcome=J::W::RESULT::REJECTED;
 if(J::execute(denied,sender,t,i,h,d).state!=J::SUBMISSION::RECORDED||
 J::recover(expected,denied.intent,denied.result)!=J::RECOVERY::REJECTED)return 12;
 return 0;
}
