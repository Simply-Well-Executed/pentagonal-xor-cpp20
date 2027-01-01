// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_ATOMIC_CUSTODY.hpp"
namespace GLONASS::PIPELINE::THAILONGA {
namespace C=GLONASS::CENTRAL_AXIOM;
namespace O=GLONASS::ATOMIC_CUSTODY;
using C::U;
using LAYER=O::LAYER;
enum class STATE:unsigned { EMPTY,IN_FLIGHT,CAUGHT,RECLAIMED };
enum class RESULT:unsigned { HOLD=1,REJECTED,THROWN,CAUGHT,RECLAIMED };
enum class ROUTE:unsigned { NORMAL=1,OFFLOAD };
struct FOOTBALL {
 C::SUBJECT subject{};
 U transfer{},source{},destination{},queue{},fence{};
 LAYER from=LAYER::APPLICATION,to=LAYER::PHYSICAL;
 ROUTE route=ROUTE::NORMAL;
 bool preserve_provenance=true;
};
constexpr bool SAME(const FOOTBALL& a,const FOOTBALL& b) noexcept {
 return C::SAME(a.subject,b.subject)&&a.transfer==b.transfer&&a.source==b.source&&
 a.destination==b.destination&&a.queue==b.queue&&a.fence==b.fence&&
 a.from==b.from&&a.to==b.to&&a.route==b.route&&a.preserve_provenance==b.preserve_provenance;
}
constexpr bool VALID(const FOOTBALL& f) noexcept {
 if(!C::VALID(f.subject)||f.subject.domain!=C::DOMAIN::OSI||!f.transfer||
 !f.source||!f.destination||f.source==f.destination||!f.queue||!f.fence||
 !f.preserve_provenance||!O::LAYER_VALID(f.from)||!O::LAYER_VALID(f.to)||f.from==f.to)return false;
 unsigned a=static_cast<unsigned>(f.from),b=static_cast<unsigned>(f.to);
 return f.route==ROUTE::OFFLOAD||(f.route==ROUTE::NORMAL&&(a+1==b||b+1==a));
}
struct LAYER_EVIDENCE {
 LAYER layer=LAYER::APPLICATION;
 C::HALO halo{};
 C::PERMANENCE permanence{};
};
struct QUALIFICATION {
 FOOTBALL descriptor{};
 LAYER_EVIDENCE layer[7]{};
 bool awaits_route_review=true;
};
constexpr RESULT QUALIFY(const FOOTBALL& f,const QUALIFICATION& q) noexcept {
 if(!VALID(f)||!SAME(f,q.descriptor))return RESULT::REJECTED;
 if(q.awaits_route_review)return RESULT::HOLD;
 for(unsigned i=0;i<7;++i){
  const auto& e=q.layer[i];
  if(static_cast<unsigned>(e.layer)!=i+1)return RESULT::REJECTED;
  auto r=C::QUALIFY(f.subject,e.halo,e.permanence);
  if(r.state==C::RESULT::REJECTED)return RESULT::REJECTED;
  if(r.state!=C::RESULT::QUALIFIED)return RESULT::HOLD;
  for(unsigned j=0;j<i;++j){
   const auto& p=q.layer[j];
   if(e.halo.receipt==p.halo.receipt||e.halo.receipt==p.permanence.receipt||
      e.permanence.receipt==p.halo.receipt||e.permanence.receipt==p.permanence.receipt)
    return RESULT::REJECTED;
  }
 }
 return RESULT::THROWN; // structural eligibility only; no submission yet
}
struct ACK {
 FOOTBALL descriptor{};
 U completion_receipt{},completed_fence{};
 bool awaits_backend_review=true;
};
struct ENTRY {
 FOOTBALL descriptor{};
 QUALIFICATION qualification{};
 ACK completion{};
 STATE state=STATE::EMPTY;
};
// Bounded single-writer model. No actual device submission, DMA or thread safety.
class PIPE {
 ENTRY entries_[16]{};
 unsigned count_{};
public:
 constexpr PIPE() noexcept=default;
 PIPE(const PIPE&)=delete;
 PIPE& operator=(const PIPE&)=delete;
 constexpr unsigned COUNT() const noexcept{return count_;}
 constexpr bool READ(unsigned i,ENTRY& out) const noexcept {
  if(i>=count_)return false;
  out=entries_[i];return true;
 }
 constexpr RESULT THROW(const FOOTBALL& f,const QUALIFICATION& q) noexcept {
  auto r=QUALIFY(f,q);if(r!=RESULT::THROWN)return r;
  for(unsigned i=0;i<count_;++i){
   const auto& old=entries_[i].descriptor;
   if(old.transfer==f.transfer)return RESULT::REJECTED;
   if(old.queue==f.queue&&(old.destination!=f.destination||old.fence>=f.fence))return RESULT::REJECTED;
  }
  if(count_==16)return RESULT::HOLD;
  entries_[count_++]={f,q,{},STATE::IN_FLIGHT};return RESULT::THROWN;
 }
 constexpr RESULT CATCH(const ACK& a) noexcept {
  for(unsigned i=0;i<count_;++i){
   auto& e=entries_[i];
   if(e.descriptor.transfer!=a.descriptor.transfer)continue;
   if(e.state!=STATE::IN_FLIGHT||!SAME(e.descriptor,a.descriptor))return RESULT::REJECTED;
   if(a.awaits_backend_review||!a.completion_receipt||a.completed_fence<e.descriptor.fence)return RESULT::HOLD;
   for(unsigned j=0;j<count_;++j)
    if(entries_[j].completion.completion_receipt==a.completion_receipt)return RESULT::REJECTED;
   e.completion=a;e.state=STATE::CAUGHT;return RESULT::CAUGHT;
  }
  return RESULT::REJECTED;
 }
 constexpr RESULT RECLAIM(U transfer,U completion_receipt) noexcept {
  for(unsigned i=0;i<count_;++i){
   auto& e=entries_[i];
   if(e.descriptor.transfer!=transfer)continue;
   if(e.state==STATE::IN_FLIGHT)return RESULT::HOLD;
   if(e.state!=STATE::CAUGHT||!completion_receipt||e.completion.completion_receipt!=completion_receipt)return RESULT::REJECTED;
   e.state=STATE::RECLAIMED;return RESULT::RECLAIMED;
  }
  return RESULT::REJECTED;
 }
};
}
