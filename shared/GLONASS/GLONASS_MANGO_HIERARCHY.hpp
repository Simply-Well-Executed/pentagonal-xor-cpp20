// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MANGO_KEEPERS.hpp"
namespace GLONASS::MANGO::HIERARCHY {
namespace K=KEEPERS;
enum class ROLE:unsigned { CLIENT=1,INTERMEDIATE,PRIMARY };
enum class LAYER:unsigned { PHYSICAL=1,DATALINK,NETWORK,TRANSPORT,SESSION,PRESENTATION,APPLICATION };
struct ENDPOINT { ROLE role{}; U id{}; };
constexpr bool SAME(ENDPOINT a,ENDPOINT b) noexcept{return a.role==b.role&&a.id==b.id;}
struct ROUTE { ENDPOINT source{},destination{};U region{},epoch{},session{},fence{}; };
constexpr bool VALID(const ROUTE& r) noexcept {
 if(!r.source.id||!r.destination.id||!r.region||!r.epoch||!r.session||!r.fence)return false;
 if(r.source.role==ROLE::CLIENT&&r.destination.role==ROLE::INTERMEDIATE)
  return r.destination.id==r.region;
 if(r.source.role==ROLE::INTERMEDIATE&&r.destination.role==ROLE::PRIMARY)
  return r.source.id==r.region;
 return false;
}
// Logical boundary evidence, supplied by external adapters; not TLS or PKI.
struct OSI {
 O::EVIDENCE layer[7]{O::EVIDENCE::PENDING,O::EVIDENCE::PENDING,O::EVIDENCE::PENDING,
 O::EVIDENCE::PENDING,O::EVIDENCE::PENDING,O::EVIDENCE::PENDING,O::EVIDENCE::PENDING};
};
constexpr STATUS QUALIFY(const OSI& o) noexcept {
 bool pending=false;
 for(auto s:o.layer){
  if(!O::KNOWN(s)||s==O::EVIDENCE::CONTRADICTED)return STATUS::REJECTED;
  if(s!=O::EVIDENCE::RECONCILED)pending=true;
 }
 return pending?STATUS::HOLD:STATUS::READY;
}
struct GRANT { U client{},region{},epoch{},session{},fence{}; };
struct CLIENT_EVENT { ROUTE route{}; U sequence{}; K::FRAME frame{}; OSI osi{}; };
struct UPSTREAM { ROUTE route{}; K::FRAME frame{}; OSI osi{}; };
struct ACK { U primary{},region{},epoch{},session{},fence{},revision{},receipt{}; K::FRAME frame{}; };
class INTERMEDIATE {
 U id_{},primary_{},epoch_{},session_{},fence_{};
 TIMELINE timeline_;
 GRANT grants_[32]{};
 U sequences_[32]{};
 unsigned count_{},forwarded_{},confirmed_{};
public:
 constexpr INTERMEDIATE(U region,U primary,U epoch,U session,U fence) noexcept:
 id_(region),primary_(primary),epoch_(epoch),session_(session),fence_(fence),timeline_(epoch){}
 INTERMEDIATE(const INTERMEDIATE&)=delete;
 INTERMEDIATE& operator=(const INTERMEDIATE&)=delete;
 constexpr const TIMELINE& HISTORY()const noexcept{return timeline_;}
 constexpr unsigned CONFIRMED()const noexcept{return confirmed_;}
 constexpr STATUS ASSIGN(GRANT g) noexcept {
  if(!id_||!primary_||!epoch_||!session_||!fence_||!g.client||!g.session||!g.fence||
     g.region!=id_||g.epoch!=epoch_)return STATUS::REJECTED;
  for(unsigned i=0;i<count_;++i)if(grants_[i].client==g.client)return STATUS::REJECTED;
  if(count_==32)return STATUS::HOLD;
  grants_[count_++]=g;return STATUS::READY;
 }
 constexpr STATUS RECEIVE(const CLIENT_EVENT& in) noexcept {
  auto r=in.route;
  if(!VALID(r)||r.source.role!=ROLE::CLIENT||!SAME(r.destination,{ROLE::INTERMEDIATE,id_})||
     r.region!=id_||r.epoch!=epoch_)return STATUS::REJECTED;
  unsigned i=0;while(i<count_&&grants_[i].client!=r.source.id)++i;
  if(i==count_||r.session!=grants_[i].session||r.fence!=grants_[i].fence||
     sequences_[i]==~U(0)||in.sequence!=sequences_[i]+1)return STATUS::REJECTED;
  K::EVENT e{};
  // Client may submit only its own PLANT witness; FUSION is regional authority.
  // Candidate PR field is not a player identity: explicit one-to-one grant
  // does not authenticate the contents. The external session adapter must bind them.
  if(!K::DECODE(in.frame,e)||e.season.epoch!=epoch_||e.season.operation!=OP::PLANT)
   return STATUS::REJECTED;
  auto s=QUALIFY(in.osi);if(s!=STATUS::READY)return s;
  s=K::REPLAY(timeline_,e);if(s==STATUS::READY)sequences_[i]=in.sequence;
  return s;
 }
 constexpr STATUS FUSE(U revision,U tick,U previous,U receipt,unsigned left,unsigned right) noexcept {
  unsigned n{};return timeline_.FUSION(epoch_,revision,tick,previous,receipt,left,right,n);
 }
 // Retry exact same unconfirmed revision. Local persistence is not implied.
 constexpr STATUS EXPORT(const OSI& osi,UPSTREAM& out) noexcept {
  auto s=QUALIFY(osi);if(s!=STATUS::READY)return s;
  if(confirmed_>=timeline_.COUNT())return STATUS::HOLD;
  ROUTE r{{ROLE::INTERMEDIATE,id_},{ROLE::PRIMARY,primary_},id_,epoch_,session_,fence_};
  if(!VALID(r))return STATUS::REJECTED;
  auto f=K::PREPARE(timeline_,confirmed_+1);if(!f.size)return STATUS::REJECTED;
  out={r,f,osi};forwarded_=confirmed_+1;return STATUS::READY;
 }
 constexpr STATUS ACCEPT(const ACK& a) noexcept {
  SEASON s{};
  if(a.primary!=primary_||a.region!=id_||a.epoch!=epoch_||a.session!=session_||a.fence!=fence_||
     a.revision!=confirmed_+1||a.revision!=forwarded_||
     !timeline_.READ_SEASON(unsigned(a.revision),s)||a.receipt!=s.receipt||
     !K::EQUAL(a.frame,K::PREPARE(timeline_,unsigned(a.revision))))return STATUS::REJECTED;
  confirmed_=unsigned(a.revision);return STATUS::READY;
 }
};
struct REGION { U id{},epoch{},session{},fence{}; };
class PRIMARY {
 struct SLOT {
  REGION grant{};
  K::FRAME frames[63]{};
  unsigned count{};
  U tick{},receipt{};
 };
 U id_{};
 SLOT slots_[64]{};
 unsigned count_{};
public:
 constexpr explicit PRIMARY(U id) noexcept:id_(id){}
 PRIMARY(const PRIMARY&)=delete;
 PRIMARY& operator=(const PRIMARY&)=delete;
 constexpr STATUS ASSIGN(REGION g) noexcept {
  if(!id_||!g.id||!g.epoch||!g.session||!g.fence)return STATUS::REJECTED;
  for(unsigned i=0;i<count_;++i)if(slots_[i].grant.id==g.id)return STATUS::REJECTED;
  if(count_==64)return STATUS::HOLD;
  slots_[count_++].grant=g;return STATUS::READY;
 }
 constexpr STATUS RECEIVE(const UPSTREAM& in,ACK& ack) noexcept {
  const auto& r=in.route;
  if(!VALID(r)||r.source.role!=ROLE::INTERMEDIATE||!SAME(r.destination,{ROLE::PRIMARY,id_}))
   return STATUS::REJECTED;
  unsigned i=0;while(i<count_&&slots_[i].grant.id!=r.region)++i;
  if(i==count_)return STATUS::REJECTED;
  auto& slot=slots_[i];const auto& g=slot.grant;
  if(r.epoch!=g.epoch||r.session!=g.session||r.fence!=g.fence)return STATUS::REJECTED;
  K::EVENT e{};if(!K::DECODE(in.frame,e)||e.season.epoch!=g.epoch)return STATUS::REJECTED;
  auto s=e.season;
  if(!s.revision||s.revision>63)return STATUS::REJECTED;
  auto q=QUALIFY(in.osi);if(q!=STATUS::READY)return q;
  // Idempotent retry only for exact bytes of an already accepted revision.
  if(s.revision<=slot.count){
   if(!K::EQUAL(slot.frames[unsigned(s.revision)-1],in.frame))return STATUS::REJECTED;
  }else{
   if(s.revision!=slot.count+1||s.previous_receipt!=slot.receipt||
      (slot.count&&s.tick<slot.tick))return STATUS::REJECTED;
   // Replay full regional prefix; never trust serialized readiness alone.
   TIMELINE replay(g.epoch);K::EVENT prior{};
   for(unsigned j=0;j<slot.count;++j)
    if(!K::DECODE(slot.frames[j],prior)||K::REPLAY(replay,prior)!=STATUS::READY)return STATUS::REJECTED;
   if(K::REPLAY(replay,e)!=STATUS::READY)return STATUS::REJECTED;
   slot.frames[slot.count++]=in.frame;slot.tick=s.tick;slot.receipt=s.receipt;
  }
  ack={id_,g.id,g.epoch,g.session,g.fence,s.revision,s.receipt,in.frame};
  return STATUS::READY;
 }
 constexpr bool READ(U region,unsigned revision,K::FRAME& out)const noexcept {
  for(unsigned i=0;i<count_;++i)if(slots_[i].grant.id==region){
   if(!revision||revision>slots_[i].count)return false;
   out=slots_[i].frames[revision-1];return true;
  }
  return false;
 }
};
}
