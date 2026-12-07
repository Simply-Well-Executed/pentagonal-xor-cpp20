// SPDX-License-Identifier: 0BSD
#pragma once
#include "redux.hpp"
#include "KINDOFNICE.hpp"
namespace SWE::physical_sciences::ERROR_RECOVERY {
namespace C=TWERKY::NONLINEAR::KINDOFNICE::CLEANED;
using U=REDUX::U;
// Four source lanes: primary investigation, supporting physics,
// software engineering guidance, engineering statistics reference.
// Lane names describe project roles, not bibliographic classifications.
inline constexpr char SOURCES[]=
 "PRIMARY|https://www.ntsb.gov/investigations/Pages/DCA19RA017-DCA19RA101.aspx\n"
 "SECONDARY_PHYSICS|https://www1.grc.nasa.gov/beginners-guide-to-aeronautics/general-aircraft-motion/\n"
 "TERTIARY_SOFTWARE|https://swehb.nasa.gov/spaces/SWEHBVD/pages/102695493/SWE-134\n"
 "TERTIARY_STATISTICS|https://www.nist.gov/publications/handbook-151-nistsematech-e-handbook-statistical-methods\n";
inline constexpr char PHYSICS[]=
 "PHYSICS|OBSERVATION>DIMENSION>FORCE_AND_MOTION_CONCEPTS>MODEL_LIMIT>UNCERTAINTY";
inline constexpr char SERIALIZED[]=
 "ERROR_RECOVERY/1|CHECKPOINT>DETECT>ISOLATE>RETAIN_FAILURE>RESTORE_RECORD>DISABLE>REVIEW";
inline constexpr char MCAS_CASE_STUDY[]=
 "MCAS|HISTORICAL_SAFETY_CASE>VALIDATE_ASSUMPTIONS>HUMAN_FACTORS>INDEPENDENT_REVIEW";
// This is a software record rollback adapter, not physical state recovery.
// No aircraft control, flight dynamics, actuator commands or safety certification.
enum class RESULT : unsigned char { HOLD, BUDGET_END, FAILURE_RECORDED };
struct RECEIPT {
 C::RUN original;
 RESULT result;
 bool evidence_consistent, repetition_disabled, release_authorized;
};
constexpr RECEIPT REVIEW(C::RUN run) noexcept {
 RECEIPT out{run,RESULT::HOLD,false,!run.repeat_enabled,false};
 if(run.repeat_enabled||run.attempted>C::MAX_STEPS||run.accepted>run.attempted)return out;
 if(run.end==C::END::FAILURE){
  if(!run.failure_recorded||run.attempted!=run.accepted+1)return out;
  out.result=RESULT::FAILURE_RECORDED;
 }else if(run.end==C::END::BUDGET){
  if(run.failure_recorded||!run.attempted||run.attempted!=run.accepted)return out;
  out.result=RESULT::BUDGET_END;
 }else return out;
 out.evidence_consistent=true;
 return out;
}
namespace STATISTA {
 inline constexpr char SERIALIZED[]=
  "STATISTA/1|PROTOCOL>EXPOSURE>COUNTS>EXACT_RATIOS>DEPENDENCE>UNCERTAINTY>REPORT";
 // Descriptive counts of synthetic software iterations only.
 // No inference of independent trials, reliability or real-world safety.
 struct STATISTICS {
  REDUX::Status status;
  U planned,attempted,accepted,rejected,unexecuted;
  REDUX::Ratio observed_rejection_fraction;
  bool independent_trials_established, uncertainty_established;
 };
 constexpr STATISTICS SUMMARIZE(const RECEIPT& r,U planned) noexcept {
  STATISTICS s{REDUX::Status::invalid_input,planned,0,0,0,0,
   {REDUX::Status::invalid_input,false,0,0},false,false};
  const auto v=REVIEW(r.original);
  if(!v.evidence_consistent||planned>C::MAX_STEPS||planned<v.original.attempted||
     (v.result==RESULT::BUDGET_END&&planned!=v.original.attempted))return s;
  s.attempted=v.original.attempted;
  s.accepted=v.original.accepted;
  s.rejected=s.attempted-s.accepted;
  s.unexecuted=planned-s.attempted;
  s.observed_rejection_fraction=REDUX::fraction(s.rejected,s.attempted);
  s.status=REDUX::Status::ok;
  return s;
 }
}
namespace PENTAGON {
 enum class PRONG : unsigned char { PHYSICS, MEASUREMENT, VALIDATION, ERROR_RECOVERY, STATISTICS };
 inline constexpr PRONG ORDER[]{PRONG::PHYSICS,PRONG::MEASUREMENT,PRONG::VALIDATION,PRONG::ERROR_RECOVERY,PRONG::STATISTICS};
 inline constexpr char SERIALIZED[]="PHYSICS>MEASUREMENT>VALIDATION>ERROR_RECOVERY>STATISTICS";
 static_assert(ORDER[4]==PRONG::STATISTICS);
 // Additive laboratory topology; does not replace canonical Pentagonal XOR.
}
inline constexpr auto EXAMPLE=REVIEW(TWERKY::NONLINEAR::KINDOFNICE::SYNTHETIC_RUN);
inline constexpr auto COUNTS=STATISTA::SUMMARIZE(EXAMPLE,4);
static_assert(EXAMPLE.evidence_consistent&&EXAMPLE.repetition_disabled&&!EXAMPLE.release_authorized);
static_assert(COUNTS.attempted==3&&COUNTS.accepted==2&&COUNTS.rejected==1&&COUNTS.unexecuted==1);
static_assert(COUNTS.observed_rejection_fraction.numerator==1&&COUNTS.observed_rejection_fraction.denominator==3);
static_assert(!COUNTS.independent_trials_established&&!COUNTS.uncertainty_established);
static_assert(STATISTA::SUMMARIZE(EXAMPLE,2).status==REDUX::Status::invalid_input);
inline constexpr bool AIRCRAFT_CONTROL_IMPLEMENTED=false;
inline constexpr bool PHYSICAL_STATE_ROLLBACK_IMPLEMENTED=false;
inline constexpr bool INDEPENDENT_QUALIFICATION=false;

namespace KGB {
 // Synthetic software-record recovery only. No physical control.
 enum class PHASE : unsigned char {
  DETECT,CONTAIN,STABILIZE,BACKTRACE,REPAIR,RECONCILE,RESTORE,IMMUNIZE,VERIFY,CLOSED
 };
 enum class STATUS : unsigned char { PENDING,ADVANCED,REJECTED,CLOSED };
 struct STATE { PHASE phase; unsigned accepted,rejected; unsigned long long protocol,case_id; };
 struct WITNESS {
  PHASE phase; unsigned long long protocol,case_id,record_id,review_id;
  bool authorized,provenance,postcondition,essential_services_preserved;
 };
 struct STEP { STATE next; STATUS status; };
 constexpr STEP ADVANCE(STATE s,WITNESS w) noexcept {
  if(s.phase==PHASE::CLOSED)return {s,(s.accepted==9&&s.protocol&&s.case_id&&s.rejected<5)?STATUS::CLOSED:STATUS::REJECTED};
  if(static_cast<unsigned>(s.phase)>=9||s.accepted!=static_cast<unsigned>(s.phase)||
     !s.protocol||!s.case_id||s.rejected>=5)return {s,STATUS::REJECTED};
  if(w.phase!=s.phase||w.protocol!=s.protocol||w.case_id!=s.case_id||
     !w.record_id||!w.review_id||w.record_id==w.review_id||
     !w.authorized||!w.provenance||!w.postcondition||!w.essential_services_preserved){
   ++s.rejected;return {s,STATUS::REJECTED};
  }
  ++s.accepted;s.phase=static_cast<PHASE>(s.accepted);
  return {s,s.phase==PHASE::CLOSED?STATUS::CLOSED:STATUS::ADVANCED};
 }
 // Witness IDs and flags are supplied by the caller; they do not prove independence.
 inline constexpr bool INDEPENDENCE_ESTABLISHED=false;
 inline constexpr bool RELEASE_AUTHORIZED=false;
 constexpr bool SYNTHETIC_CHECK() noexcept {
  STATE s{PHASE::DETECT,0,0,1,2};
  for(unsigned i=0;i<9;++i){
   WITNESS w{s.phase,1,2,10+i,100+i,true,true,true,true};
   auto bad=w;bad.postcondition=false;
   const auto rejected=ADVANCE(s,bad);
   if(rejected.status!=STATUS::REJECTED||rejected.next.phase!=s.phase)return false;
   s=ADVANCE(s,w).next;
  }
  return s.phase==PHASE::CLOSED&&s.accepted==9;
 }
 static_assert(SYNTHETIC_CHECK());

 // Bounded replay checkpoint: every submitted witness remains in the trace.
 // This is in-memory synthetic execution, not durable or authenticated custody.
 namespace EXECUTOR {
  inline constexpr unsigned LIMIT=14, WINDOW=5;
  struct CHECKPOINT {
   unsigned long long protocol,case_id;
   WITNESS history[LIMIT];
   unsigned count;
  };
  struct REPLAY { STATE state; bool valid; };
  constexpr REPLAY RESTORE(const CHECKPOINT& c) noexcept {
   STATE s{PHASE::DETECT,0,0,c.protocol,c.case_id};
   if(!c.protocol||!c.case_id||c.count>LIMIT)return {s,false};
   for(unsigned i=0;i<c.count;++i){
    if(s.phase==PHASE::CLOSED||s.rejected>=5)return {s,false};
    auto step=ADVANCE(s,c.history[i]);
    if(step.next.accepted==s.accepted&&step.next.rejected==s.rejected)
     return {s,false};
    s=step.next;
   }
   return {s,true};
  }
  struct WINDOW_RESULT { CHECKPOINT checkpoint; unsigned consumed; bool valid; };
  constexpr WINDOW_RESULT RUN(CHECKPOINT c,const WITNESS* input,unsigned count) noexcept {
   WINDOW_RESULT out{c,0,false};
   auto replay=RESTORE(c);
   if(!replay.valid||count>WINDOW||(count&&!input))return out;
   out.valid=true;
   for(unsigned i=0;i<count;++i){
    if(replay.state.phase==PHASE::CLOSED||replay.state.rejected>=5||
       out.checkpoint.count>=LIMIT)break;
    out.checkpoint.history[out.checkpoint.count++]=input[i];
    ++out.consumed;
    replay=RESTORE(out.checkpoint);
    if(!replay.valid){out.valid=false;break;}
   }
   return out;
  }
  inline constexpr bool DURABLE_CUSTODY_ESTABLISHED=false;
  inline constexpr bool AUTHENTICATED_WITNESS_ESTABLISHED=false;
 }

}
}
