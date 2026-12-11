// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MONKEY_PAW.hpp"
#include "THAIZARKEEPERS.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MONEYCYCLE {
namespace P=MONKEY_PAW;namespace G=MONKEY_GRIP;namespace T=G::T;
namespace K=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
namespace J=G::Q::J;namespace M=G::Q::M;
inline constexpr bool RELEASE_HOLD=true,NATIVE_MUTATION_ENABLED=false;
enum class STATUS { HOLD,REJECTED,MODEL_COMPLETE };
struct TAMPERSTAR { bool alarm{};U last_receipt{}; };
constexpr bool observe(TAMPERSTAR& t,bool tamper,U receipt) noexcept {
 if(!receipt||receipt<=t.last_receipt)return false;
 t.alarm=t.alarm||tamper;t.last_receipt=receipt;return true;
}
struct STATE { P::PAW paw{};TAMPERSTAR tamper{};U watermark{},last_session{};K::CLOCK clock{}; };
struct CONSOLE0 { U operator_id,session,manifest,epoch,first,count;K::CLOCK expiry;
 bool physical,independent_auth,explicit_choice; };
constexpr STATUS eligible(const STATE& s,const CONSOLE0& c,const G::LEDGER& ledger,
 K::CLOCK now) noexcept {
 if(!c.operator_id||!c.session||c.session<=s.last_session||c.manifest!=ledger.manifest||
 c.epoch!=ledger.epoch||!c.count||c.first>=ledger.next||c.count>ledger.next-c.first||
 !K::VALID(now)||!K::VALID(c.expiry)||K::LESS(now,s.clock)||!K::LESS(now,c.expiry))
 return STATUS::REJECTED;
 if(!c.physical||!c.independent_auth||!c.explicit_choice)return STATUS::HOLD;
 return STATUS::MODEL_COMPLETE;
}
// BREAKGLASS recovers an exact canonical object only; no credentials,
// policy override, physical writes, or emergency authority transfer.
template<class Catalog,class Open,class Witness,class Frames>
constexpr STATUS recover(STATE& s,const CONSOLE0& c,const T::HEAD& root,
 const G::LEDGER& target,U primary,U observer,Catalog& catalog,Open& open,
 Witness& witness,Frames& frames,const J::EVIDENCE& evidence,K::CLOCK now,
 U begin,U end,G::LEDGER& out) noexcept {
 auto admission=eligible(s,c,target,now);
 if(admission==STATUS::REJECTED)return admission;
 if(begin<=s.watermark||begin<=s.paw.last_receipt||begin<=s.tamper.last_receipt||
 begin<=target.watermark||end<=begin)return STATUS::REJECTED;
 G::LEDGER candidate{};
 auto r=G::recover(root,target.manifest,target.objects,target.next,target.watermark,
 catalog,open,witness,primary,observer,candidate);
 if(r==G::STATUS::REJECTED)return STATUS::REJECTED;
 if(r!=G::STATUS::MATCH)return STATUS::HOLD;
 if(!G::A::K::same_head(candidate.head,target.head))return STATUS::REJECTED;
 // Independently verify each catalog object's folded transaction frames.
 for(U i=0;i<target.objects;++i){
  G::JOURNAL a{},b{};auto n=catalog(i,a,b);
  if(n>1)return STATUS::REJECTED;if(!n)return STATUS::HOLD;
  G::RECORD record{};
  if(!G::journal_same(a,b)||!G::journal_decode(a,record))return STATUS::REJECTED;
  auto ref=[&](unsigned at,unsigned char* p,unsigned count) constexpr noexcept {
   return witness(i,at,p,count);
  };
  G::OBJECT obj{};auto decoded=G::decode_stream(ref,static_cast<unsigned>(record.object_size),obj);
  if(decoded==G::STATUS::REJECTED)return STATUS::REJECTED;
  if(decoded!=G::STATUS::MATCH)return STATUS::HOLD;
  if(!G::P::same_key(obj.value.key,record.key))return STATUS::REJECTED;
  for(U j=0;j<obj.value.key.count;++j){
   auto& w=obj.value.segment.rows[j].entry.primary;G::V::REQUEST req{};bool zero=false;
   if(!G::Q::decode(w,req,zero))return STATUS::REJECTED;
   auto provider=[&](unsigned k,M::FRAME& f) constexpr noexcept {return frames(record.key.first+j,k,f);};
   unsigned blocks=(w.size+63)/64;
   auto v=G::Q::verify_transport(w,req.tx.before.genome.axis.source,req.tx.revision,blocks,provider,evidence);
   M::FRAME extra{};if(provider(blocks,extra)||v==J::STATUS::REJECTED)return STATUS::REJECTED;
   if(v!=J::STATUS::PASS)admission=STATUS::HOLD;
  }
 }
 if(admission!=STATUS::MODEL_COMPLETE)return STATUS::HOLD;
 // The verified whole catalog is a read-only recovery projection.
 // Scope limits intended subsequent use; no native mutation is authorized.
 s.watermark=end;s.last_session=c.session;s.clock=now;out=candidate;
 return STATUS::MODEL_COMPLETE;
}
constexpr bool fixtures() noexcept {
 STATE s{};if(s.paw.mode!=P::MODE::OPEN||!observe(s.tamper,true,1)||
 !observe(s.tamper,false,2)||!s.tamper.alarm)return false;
 G::LEDGER l{};l.manifest=9;l.epoch=8;l.next=2;
 CONSOLE0 c{1,1,9,8,0,2,{2,0},true,true,true};
 if(eligible(s,c,l,{1,0})!=STATUS::MODEL_COMPLETE)return false;
 c.physical=false;if(eligible(s,c,l,{1,0})!=STATUS::HOLD)return false;
 c.physical=true;c.count=3;if(eligible(s,c,l,{1,0})!=STATUS::REJECTED)return false;
 c.count=2;return eligible(s,c,l,{2,0})==STATUS::REJECTED;
}
}
