// SPDX-License-Identifier: 0BSD
#pragma once
#include "FACTORIO.hpp"
namespace SWE::BATCHING {
using SOURCE=HUMANISM_COREAO::SOURCE;
inline constexpr SOURCE SOURCES[]{
 {1,"https://www.law.cornell.edu/cfr/text/21/210.3"},
 {1,"https://www.law.cornell.edu/cfr/text/21/211.100"},
 {1,"https://www.law.cornell.edu/cfr/text/21/211.188"},
 {2,"https://www.fda.gov/regulatory-information/search-fda-guidance-documents/process-validation-general-principles-and-practices"},
 {2,"https://www.fda.gov/regulatory-information/search-fda-guidance-documents/sterile-drug-products-produced-aseptic-processing-current-good-manufacturing-practice"},
 {2,"https://www.fda.gov/regulatory-information/search-fda-guidance-documents/q7a-good-manufacturing-practice-guidance-active-pharmaceutical-ingredients"},
 {3,"https://www.law.cornell.edu/cfr/text/21/211.192"},
 {3,"https://www.law.cornell.edu/cfr/text/21/211.165"},
 {3,"https://www.fda.gov/drugs/guidances-drugs/questions-and-answers-current-good-manufacturing-practice-regulations-production-and-process"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
inline constexpr char SERIALIZED[]="BATCHING/9:9:9:9|PLAN>IDENTIFY>ALLOCATE>EXECUTE>RECORD>RECONCILE>REVIEW>DISPOSITION>RETAIN";
inline constexpr const char* TOPOLOGY[4][9]{{"PLAN","DEMAND","CAPACITY","ORDER","IDENTITY","MATERIAL","SCHEDULE","STAFFING","READINESS"},
{"EXECUTE","STATION","SHIFT","LINE","BATCH","ROUTE","PROCESS","HANDOFF","RETAIN"},
{"CONTROL","MEASURE","SPECIFICATION","SAMPLING","TRACEABILITY","DEVIATION","INVESTIGATION","RECONCILE","REVIEW"},
{"DISPOSITION","ACCEPT","REJECT","HOLD","REWORK","RECORD","ARCHIVE","CONTINUITY","IMPROVE"}};
static_assert(sizeof(TOPOLOGY)/sizeof(TOPOLOGY[0])==4);
namespace GSA {
inline constexpr const char* TOPOLOGY[4][9]{{"ACQUISITION","REQUIREMENTS","MARKET_RESEARCH","SOLICITATION","EVALUATION","AWARD","CONTRACT","DELIVERY","ADMINISTRATION"},
{"INFRASTRUCTURE","PROPERTY","FACILITIES","LEASE","UTILITIES","ACCESSIBILITY","MAINTENANCE","SUSTAINABILITY","CONTINUITY"},
{"SHARED_SERVICES","TECHNOLOGY","DATA","IDENTITY","SECURITY","TRAVEL","SUPPLY","COORDINATION","SUPPORT"},
{"ASSURANCE","POLICY","RECORDS","QUALITY","ACCOUNTABILITY","OVERSIGHT","AUDIT","REVIEW","STEWARDSHIP"}};
static_assert(sizeof(TOPOLOGY)/sizeof(TOPOLOGY[0])==4);
// 36 concepts per registry; nine existing reference entries per registry.

inline constexpr SOURCE SOURCES[]{
 {1,"https://www.gsa.gov/about-gsa/mission-and-background"},
 {1,"https://www.gsa.gov/about-gsa/organization?topnav=about-gsa"},
 {1,"https://www.gsa.gov/policy-regulations/policy/federal-regulation-policy?topnav=policy-regulations"},
 {2,"https://www.gsa.gov/buy-through-us/products-and-services"},
 {2,"https://www.gsa.gov/buy-through-us/products-and-services/facilities-and-construction/facilities-purchase-and-lease"},
 {2,"https://www.gsa.gov/about-gsa/contact-us/request-a-speaker/office-of-governmentwide-policy"},
 {3,"https://www.gsa.gov/policy-regulations/policy/acquisition-policy/acquisition-regulations"},
 {3,"https://www.acquisition.gov/far/part-46"},
 {3,"https://origin-www.acquisition.gov/far/part-4"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
inline constexpr char SERIALIZED[]="GSA/9:9:9:9|ACQUISITION>INFRASTRUCTURE>SHARED_SERVICES>POLICY>ACCOUNTABILITY>QUALITY>RECORDS>STEWARDSHIP>REVIEW";
inline constexpr bool GSA_IS_PHARMACEUTICAL_REGULATOR=false;
}
inline constexpr unsigned PER_LINE=FACTORIO::BATCH;
inline constexpr unsigned LINES= BIOLOGY::CELL::COMPONENTS;
namespace TWERK {
 enum class SHIFT : unsigned char { MORNING, EVENING, OVERNIGHT };
 inline constexpr unsigned CAPACITY=PER_LINE*LINES;
}
namespace LOT {
 // Project-local daily aggregation, not a regulated drug lot.
 inline constexpr unsigned SHIFTS=3, CAPACITY=TWERK::CAPACITY*SHIFTS;
 struct COORDINATE { unsigned shift,line,batch; };
 constexpr unsigned ID(COORDINATE c) noexcept {
  if(c.shift>=SHIFTS||c.line>=LINES||c.batch>=PER_LINE)return 0;
  return 1+c.shift*TWERK::CAPACITY+c.line*PER_LINE+c.batch;
 }
 struct LOCATION { COORDINATE coordinate; bool valid; };
 constexpr LOCATION LOCATE(unsigned id) noexcept {
  if(!id||id>CAPACITY)return {{},false};
  unsigned n=id-1;
  return {{n/TWERK::CAPACITY,(n%TWERK::CAPACITY)/PER_LINE,n%PER_LINE},true};
 }
 constexpr bool ROUNDTRIP() noexcept {
  for(unsigned i=1;i<=CAPACITY;++i){auto r=LOCATE(i);if(!r.valid||ID(r.coordinate)!=i)return false;}
  return true;
 }
 static_assert(ROUNDTRIP());
 enum class STATE : unsigned char { PLANNED, ASSIGNED, ACCEPTED, REJECTED, RETAINED };
 struct LEDGER { STATE state[CAPACITY]; };
 struct COUNTS { unsigned planned,assigned,accepted,rejected,retained; bool valid; };
 constexpr COUNTS RECONCILE(const LEDGER& l) noexcept {
  COUNTS c{0,0,0,0,0,true};
  for(auto s:l.state)switch(s){
   case STATE::PLANNED:++c.planned;break;
   case STATE::ASSIGNED:++c.assigned;break;
   case STATE::ACCEPTED:++c.accepted;break;
   case STATE::REJECTED:++c.rejected;break;
   case STATE::RETAINED:++c.retained;break;
   default:c.valid=false;break;
  }
  return c;
 }
 inline constexpr LEDGER INITIAL{};
 static_assert(RECONCILE(INITIAL).planned==972);
 static_assert(RECONCILE(INITIAL).accepted==0);
}
static_assert(PER_LINE==36&&TWERK::CAPACITY==324&&LOT::CAPACITY==972);
static_assert(LOT::ID({2,8,35})==972);
inline constexpr bool PLANNED_CAPACITY_IS_ACTUAL_OUTPUT=false;
inline constexpr bool REGULATED_LOT_EQUIVALENCE=false;
inline constexpr bool GMP_RELEASE_AUTHORIZED=false;
}
