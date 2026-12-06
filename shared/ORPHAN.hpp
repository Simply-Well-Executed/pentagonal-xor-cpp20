// SPDX-License-Identifier: 0BSD
#pragma once
#include "ERROR_RECOVERY.hpp"
namespace SWE::physical_sciences::ORPHAN {
namespace R=ERROR_RECOVERY;
namespace C=R::C;
using U=REDUX::U;
namespace COREAO {
 struct SOURCE { unsigned lane; const char* url; };
 inline constexpr SOURCE SOURCES[]{
 {1,"https://kubernetes.io/docs/concepts/overview/working-with-objects/owners-dependents/"},
 {1,"https://kubernetes.io/docs/concepts/architecture/garbage-collection/"},
 {1,"https://airflow.apache.org/docs/apache-airflow/stable/concepts/tasks.html"},
 {2,"https://learn.microsoft.com/en-us/cpp/parallel/concrt/task-parallelism-concurrency-runtime?view=msvc-170"},
 {2,"https://learn.microsoft.com/dotnet/standard/parallel-programming/exception-handling-task-parallel-library"},
 {2,"https://learn.microsoft.com/dotnet/standard/parallel-programming/how-to-cancel-a-task-and-its-children"},
 {3,"https://swehb.nasa.gov/spaces/SWEHBVD/pages/171508207/HR-37%2B-%2BFault%2BRecovery"},
 {3,"https://swehb.nasa.gov/pages/viewpage.action?pageId=36143406"},
 {3,"https://swehb.nasa.gov/spaces/SWEHBVD/pages/102695703/8.02%2B-%2BSoftware%2BQuality"}
 };
 constexpr bool BLEND() noexcept {
  unsigned n[3]{};
  for(const auto& s:SOURCES){if(s.lane<1||s.lane>3)return false;++n[s.lane-1];}
  return n[0]==3&&n[1]==3&&n[2]==3;
 }
 static_assert(BLEND());
}
inline constexpr char SERIALIZED[]="ORPHAN/COREAO|PLAN>RECONCILE>UNDISPATCHED>RETAIN>CUSTODY>ADOPTION_REVIEW";
enum class STATE : unsigned char { UNKNOWN, ACCEPTED, REJECTED, UNDISPATCHED };
struct ITEM { unsigned ordinal; C::STEP original; STATE state; };
struct LEDGER {
 R::RECEIPT original;
 U protocol_id;
 unsigned count,unexecuted;
 ITEM item[C::MAX_STEPS];
 bool valid;
};
constexpr bool SAME_STEP(C::STEP a,C::STEP b) noexcept {
 return a.source==b.source&&a.environment.cx2==b.environment.cx2&&
 a.environment.cy2==b.environment.cy2&&a.environment.radius2_squared==b.environment.radius2_squared&&
 a.conduct.fair==b.conduct.fair&&a.conduct.kind==b.conduct.kind&&
 a.conduct.nice==b.conduct.nice&&a.conduct.consent==b.conduct.consent&&
 a.conduct.safe==b.conduct.safe&&a.conduct.withdrawn==b.conduct.withdrawn;
}
constexpr LEDGER RECONCILE(R::RECEIPT original,const C::STEP* plan,unsigned count,U protocol) noexcept {
 LEDGER l{original,protocol,0,0,{},false};
 const auto s=R::STATISTA::SUMMARIZE(original,count);
 if(!protocol||!plan||s.status!=REDUX::Status::ok)return l;
 for(unsigned i=0;i<count;++i){
  if(!plan[i].source)return l;
  for(unsigned j=0;j<i;++j)if(plan[i].source==plan[j].source)return l;
  if(i<s.attempted){
   const auto h=original.original.history[i].original;
   if(!SAME_STEP(plan[i],{h.environment,h.conduct,h.source_id}))return l;
  }
  l.item[i]={i+1,plan[i],i<s.accepted?STATE::ACCEPTED:
    i<s.attempted?STATE::REJECTED:STATE::UNDISPATCHED};
 }
 l.count=count;l.unexecuted=static_cast<unsigned>(s.unexecuted);l.valid=true;
 return l;
}
namespace ADOPTION_OF_STRANGE_THINGS {
 inline constexpr char SERIALIZED[]="ADOPTION_OF_STRANGE_THINGS/COREAO|IDENTIFY>OFFER_CUSTODY>ACCEPT>DEPENDENCY_REVIEW>NEW_PROTOCOL>HOLD";
 enum class STATUS : unsigned char { HOLD, CUSTODY_ACCEPTED };
 struct RECEIPT {
  ITEM original;
  U old_protocol,new_protocol,custodian;
  STATUS status;
  bool execution_authorized;
 };
 // Custody is bookkeeping, never implicit permission to run.
 constexpr RECEIPT ADOPT(const LEDGER& l,unsigned ordinal,U new_protocol,U custodian,bool accepts) noexcept {
  RECEIPT r{{},l.protocol_id,new_protocol,custodian,STATUS::HOLD,false};
  if(!l.valid||!ordinal||ordinal>l.count)return r;
  r.original=l.item[ordinal-1];
  if(r.original.state!=STATE::UNDISPATCHED||!new_protocol||
     new_protocol==l.protocol_id||!custodian||!accepts)return r;
  r.status=STATUS::CUSTODY_ACCEPTED;
  return r;
 }
}
inline constexpr auto EXAMPLE=RECONCILE(R::EXAMPLE,
 TWERKY::NONLINEAR::KINDOFNICE::SYNTHETIC_STEPS,4,1);
static_assert(EXAMPLE.valid&&EXAMPLE.count==4&&EXAMPLE.unexecuted==1);
static_assert(EXAMPLE.item[2].state==STATE::REJECTED);
static_assert(EXAMPLE.item[3].state==STATE::UNDISPATCHED&&EXAMPLE.item[3].original.source==5);
inline constexpr auto ADOPTED=ADOPTION_OF_STRANGE_THINGS::ADOPT(EXAMPLE,4,2,1,true);
static_assert(ADOPTED.status==ADOPTION_OF_STRANGE_THINGS::STATUS::CUSTODY_ACCEPTED&&!ADOPTED.execution_authorized);
static_assert(ADOPTION_OF_STRANGE_THINGS::ADOPT(EXAMPLE,3,2,1,true).status==ADOPTION_OF_STRANGE_THINGS::STATUS::HOLD);
static_assert(ADOPTION_OF_STRANGE_THINGS::ADOPT(EXAMPLE,4,1,1,true).status==ADOPTION_OF_STRANGE_THINGS::STATUS::HOLD);
static_assert(ADOPTION_OF_STRANGE_THINGS::ADOPT(EXAMPLE,4,2,1,false).status==ADOPTION_OF_STRANGE_THINGS::STATUS::HOLD);
inline constexpr bool ORIGINAL_EXPERIMENT_MUTATED=false;
inline constexpr bool AUTOMATIC_DISPATCH=false;
inline constexpr bool PARALLEL_EXECUTION_IMPLEMENTED=false;
inline constexpr bool INDEPENDENT_QUALIFICATION=false;
}
