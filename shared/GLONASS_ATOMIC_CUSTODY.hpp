// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_CENTRAL_AXIOM.hpp"
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R02.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R03.hpp"
namespace GLONASS::ATOMIC_CUSTODY {
namespace OCTOBER11_LADDERDI = ::GLONASS::OCTOBER11_LADDERDI;
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
namespace C=CENTRAL_AXIOM;
using C::U;
enum class LAYER:unsigned { PHYSICAL=1,DATA_LINK,NETWORK,TRANSPORT,SESSION,PRESENTATION,APPLICATION };
enum class RESULT:unsigned { HOLD=1,REJECTED,STAGED,ACKNOWLEDGED };
enum class BESTEFFORT_RECOVERY:unsigned { HOLD=1,PARTIAL,MATCHED,CONTRADICTION,UNRECOVERABLE };
struct RECORD {
 C::SUBJECT subject{};
 LAYER layer=LAYER::APPLICATION;
 U receipt{},previous_receipt{},sequence{};
 C::HALO halo{};
 C::PERMANENCE permanence{};
 BESTEFFORT_RECOVERY recovery=BESTEFFORT_RECOVERY::HOLD;
};
struct ACK {
 C::SUBJECT subject{};
 U receipt{},storage_record{},recovery_record{},backend_receipt{};
 bool awaits_backend_review=true;
};
constexpr bool LAYER_VALID(LAYER l) noexcept {
 auto n=static_cast<unsigned>(l);return n>=1&&n<=7;
}
constexpr bool SAME_RECORD(const RECORD& a,const RECORD& b) noexcept {
 return C::SAME(a.subject,b.subject)&&a.layer==b.layer&&a.receipt==b.receipt&&
 a.previous_receipt==b.previous_receipt&&a.sequence==b.sequence;
}
// Single-writer value-state journal. No disk IO, concurrency or authentication.
class JOURNAL {
 RECORD records_[64]{};
 unsigned count_{};
public:
 constexpr unsigned COUNT() const noexcept {return count_;}
 constexpr bool READ(unsigned index,RECORD& out) const noexcept {
  if(index>=count_)return false;
  out=records_[index];return true;
 }
 constexpr RESULT STAGE_LINKING(const RECORD& r,const ::GLONASS::OCTOBER11_LADDERDI_R03::TRACE& trace,const ::GLONASS::OCTOBER11_LADDERDI_R03::ROUTE& route) noexcept {
  namespace L=::GLONASS::OCTOBER11_LADDERDI_R03;
  unsigned word=0;
  if(route.subject!=r.receipt||route.revision!=r.sequence)return RESULT::REJECTED;
  auto s=L::recover(trace,route,word);
  if(s==L::STATUS::HOLD)return RESULT::HOLD;
  if(s!=L::STATUS::EXACT)return RESULT::REJECTED;
  return STAGE(r);
 }
 constexpr RESULT STAGE(const RECORD& r) noexcept {
  if(!C::VALID(r.subject)||!LAYER_VALID(r.layer)||!r.receipt||
     r.sequence!=static_cast<U>(count_)+1||
     r.previous_receipt!=(count_?records_[count_-1].receipt:0))return RESULT::REJECTED;
  if(count_==64)return RESULT::HOLD;
  for(unsigned i=0;i<count_;++i){
   const auto& old=records_[i];
   if(old.receipt==r.receipt)return RESULT::REJECTED;
   if(old.subject.domain==r.subject.domain&&old.subject.identity==r.subject.identity&&
      old.layer==r.layer&&old.subject.revision>=r.subject.revision)return RESULT::REJECTED;
  }
  auto q=C::QUALIFY(r.subject,r.halo,r.permanence);
  if(q.state==C::RESULT::REJECTED)return RESULT::REJECTED;
  if(q.state!=C::RESULT::QUALIFIED||r.recovery!=BESTEFFORT_RECOVERY::MATCHED)return RESULT::HOLD;
  records_[count_]=r;++count_;return RESULT::STAGED;
 }
 constexpr RESULT REVIEW(unsigned index,const ACK& a) const noexcept {
  if(index>=count_)return RESULT::REJECTED;
  const auto& r=records_[index];
  if(!C::SAME(r.subject,a.subject)||r.receipt!=a.receipt||
     r.permanence.storage_record!=a.storage_record||
     r.permanence.recovery_record!=a.recovery_record)return RESULT::REJECTED;
  if(a.awaits_backend_review||!a.backend_receipt)return RESULT::HOLD;
  // Only a structural match to externally supplied acknowledgement.
  return RESULT::ACKNOWLEDGED;
 }
};
constexpr bool FIXTURES() noexcept {
 JOURNAL j{};
 C::SUBJECT s{C::DOMAIN::OSI,1,1,1,1};
 RECORD r{s,LAYER::APPLICATION,10,0,1,
 {s,1,1,false,false,false},{s,2,2,1,2,false,false},BESTEFFORT_RECOVERY::PARTIAL};
 if(j.STAGE(r)!=RESULT::HOLD||j.COUNT()!=0)return false;
 r.recovery=BESTEFFORT_RECOVERY::MATCHED;
 if(j.STAGE(r)!=RESULT::STAGED||j.COUNT()!=1)return false;
 if(j.STAGE(r)!=RESULT::REJECTED||j.COUNT()!=1)return false;
 ACK a{s,10,1,2,3,true};
 if(j.REVIEW(0,a)!=RESULT::HOLD)return false;
 a.awaits_backend_review=false;
 if(j.REVIEW(0,a)!=RESULT::ACKNOWLEDGED)return false;
 a.subject.revision=2;
 if(j.REVIEW(0,a)!=RESULT::REJECTED)return false;
 RECORD out{};
 if(!j.READ(0,out)||!SAME_RECORD(r,out))return false;
 r.subject.revision=2;r.halo.subject=r.subject;r.permanence.subject=r.subject;
 r.receipt=11;r.sequence=2;r.previous_receipt=99;
 if(j.STAGE(r)!=RESULT::REJECTED||j.COUNT()!=1)return false;
 r.previous_receipt=10;
 return j.STAGE(r)==RESULT::STAGED&&j.COUNT()==2;
}
static_assert(FIXTURES());
}
