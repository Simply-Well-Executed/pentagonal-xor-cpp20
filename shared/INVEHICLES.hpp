// SPDX-License-Identifier: 0BSD
#pragma once
#include "ACADEMIC_INTEGRITY.hpp"
namespace SWE::invehicles {
using U=REDUX::U;
enum class INVESTMENT_DOMAIN : unsigned char {
 NEUROPLASTICITY, EDUCATION, ACCESSIBILITY, RESEARCH,
 INFRASTRUCTURE, FINANCE, RECOVERY, PREVENTION, COUNT
};
// PRIORATATING is a project-defined English label; banking etymology unverified.
// The /1 suffix denotes allocation priority. Wire revision is independent.
namespace PRIORATATING {
 inline constexpr unsigned PRIORITY=1;
 inline constexpr unsigned WIRE_REVISION=1;
 inline constexpr bool HUMAN_WORTH_IS_RANKED=false;
 inline constexpr bool UNMET_NEEDS_ARE_PRIORITIZED=true;
 inline constexpr char REVIEW_ORDER[]=
  "NEED>URGENCY>ACCESSIBILITY>ALLOCATION>REASSESSMENT";
 inline constexpr bool AUTOMATIC_ALLOCATION_AUTHORIZED=false;
}
static_assert(PRIORATATING::PRIORITY==1);
// Canonical ASCII wire format v1: domain|investment|outcome|difficulty|return.
// Order is a dependency proposal, not a ranking of people or a mandatory
// sequence of care. Access, autonomy and safety apply to every operation.
inline constexpr char ORDER[]=
 "INVEHICLES/1|ACCESSIBILITY>PREVENTION>RECOVERY>NEUROPLASTICITY>EDUCATION>RESEARCH>INFRASTRUCTURE>FINANCE";
inline constexpr INVESTMENT_DOMAIN OPERATIONS[]{
 INVESTMENT_DOMAIN::ACCESSIBILITY,INVESTMENT_DOMAIN::PREVENTION,INVESTMENT_DOMAIN::RECOVERY,
 INVESTMENT_DOMAIN::NEUROPLASTICITY,INVESTMENT_DOMAIN::EDUCATION,INVESTMENT_DOMAIN::RESEARCH,
 INVESTMENT_DOMAIN::INFRASTRUCTURE,INVESTMENT_DOMAIN::FINANCE
};
inline constexpr char SERIALIZED[]=
 "INVEHICLES/1\n"
 "ACCESSIBILITY|accommodation|access and independence|environmental barriers|access improvement\n"
 "PREVENTION|protective resources|reduced harm|hazard exposure|risk reduction\n"
 "RECOVERY|rest and support|restored capacity|fatigue|functional restoration\n"
 "NEUROPLASTICITY|rehabilitation|functional capability|learning barriers|retained functional gain\n"
 "EDUCATION|instruction|knowledge and skills|task complexity|retention and transfer\n"
 "RESEARCH|experimentation|validated knowledge|uncertainty|reproducibility\n"
 "INFRASTRUCTURE|construction|operational capacity|physical constraints|useful capacity\n"
 "FINANCE|capital|financial assets|risk and cost|net financial return\n";
struct SPAN { const char* data; unsigned size; };
constexpr SPAN FIND(INVESTMENT_DOMAIN d) noexcept {
 unsigned row=0;
 while(row<static_cast<unsigned>(INVESTMENT_DOMAIN::COUNT)&&OPERATIONS[row]!=d)++row;
 if(row==static_cast<unsigned>(INVESTMENT_DOMAIN::COUNT))return {};
 const char* p=SERIALIZED;
 while(*p&&*p!='\n')++p;
 if(*p)++p;
 for(unsigned i=0;i<row;++i){
  while(*p&&*p!='\n')++p;
  if(*p)++p;
 }
 unsigned n=0;while(p[n]&&p[n]!='\n')++n;
 return {p,n};
}
constexpr bool VALID_SERIALIZATION() noexcept {
 unsigned seen=0;
 for(auto d:OPERATIONS){
  const unsigned i=static_cast<unsigned>(d);
  if(i>=static_cast<unsigned>(INVESTMENT_DOMAIN::COUNT)||(seen&(1u<<i)))return false;
  seen|=1u<<i;
  const auto r=FIND(d);unsigned separators=0;
  if(!r.data||!r.size)return false;
  for(unsigned j=0;j<r.size;++j){
   if(r.data[j]=='|'){
    if(!j||j+1==r.size||r.data[j-1]=='|')return false;
    ++separators;
   }
  }
  if(separators!=4)return false;
 }
 return seen==255u;
}
namespace NEUROPLASTICITY { inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::NEUROPLASTICITY); }
namespace EDUCATION { inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::EDUCATION); }
namespace ACCESSIBILITY { inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::ACCESSIBILITY); }
namespace RESEARCH { inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::RESEARCH); }
namespace INFRASTRUCTURE { inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::INFRASTRUCTURE); }
namespace FINANCE {
 inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::FINANCE);
 constexpr REDUX::Ratio ROI(U cost,U proceeds) noexcept {
  return proceeds<cost?REDUX::fraction(cost-proceeds,cost,true):
                        REDUX::fraction(proceeds-cost,cost);
 }
}
namespace RECOVERY { inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::RECOVERY); }
namespace PREVENTION { inline constexpr auto topology=FIND(INVESTMENT_DOMAIN::PREVENTION); }

enum class ROUTE : unsigned char {
 HOLD, REVIEW, ADAPT, RECOVER, CONTINUE, STOP
};
enum class CONSENT : unsigned char { UNKNOWN, YES, NO, WITHDRAWN };
enum class SIGNAL : unsigned char { UNKNOWN, NO, YES };
struct VECTOR {
 INVESTMENT_DOMAIN domain;
 U observation_id, protocol_id, outcome_unit_id;
 U baseline, observed, retained;
 SIGNAL plateau, fatigue, safety;
 CONSENT consent;
};
struct RECEIPT {
 VECTOR original;
 ROUTE proposed;
 REDUX::Ratio observed_change, retained_change;
 bool release_authorized;
};
// Descriptive signed relative change, not human valuation or causal inference.
constexpr REDUX::Ratio CHANGE(U baseline,U next) noexcept {
 return next<baseline?REDUX::fraction(baseline-next,baseline,true):
                      REDUX::fraction(next-baseline,baseline);
}
constexpr RECEIPT REVIEW(const VECTOR& v,
 const academic_integrity::MARK& mark) noexcept {
 RECEIPT r{v,ROUTE::HOLD,CHANGE(v.baseline,v.observed),
           CHANGE(v.baseline,v.retained),false};
 if(v.consent==CONSENT::NO||v.consent==CONSENT::WITHDRAWN){
  r.proposed=ROUTE::STOP;return r;
 }
 if(v.safety==SIGNAL::NO){r.proposed=ROUTE::STOP;return r;}
 if(!FIND(v.domain).data||!v.observation_id||!v.protocol_id||
    !v.outcome_unit_id||v.consent!=CONSENT::YES||
    v.safety!=SIGNAL::YES)return r;
 // Human or physical intervention decisions require external qualified review.
 if(v.fatigue==SIGNAL::YES){r.proposed=ROUTE::RECOVER;return r;}
 if(v.fatigue!=SIGNAL::NO||!v.baseline||
    mark.claim.protocol_id!=v.protocol_id||
    !academic_integrity::CHEEK(mark))return r;
 if(v.plateau==SIGNAL::YES||v.observed<=v.baseline||
    v.retained<v.baseline){r.proposed=ROUTE::ADAPT;return r;}
 if(v.plateau!=SIGNAL::NO){r.proposed=ROUTE::REVIEW;return r;}
 r.proposed=ROUTE::CONTINUE;return r;
}
namespace NEUROPLASTICITY {
 struct PLAN { U initial, validity_additional, validation_additional; };
 struct COUNT { bool valid; U validity_total, cumulative; };
 constexpr COUNT ACCOUNT(PLAN p) noexcept {
  if(!p.initial||p.validity_additional>REDUX::limit-p.initial)return {};
  const U first=p.initial+p.validity_additional;
  if(p.validation_additional>REDUX::limit-first)return {};
  return {true,first,first+p.validation_additional};
 }
 inline constexpr PLAN HYPOTHETICAL{1,999,99999};
 inline constexpr auto TOTAL=ACCOUNT(HYPOTHETICAL);
 inline constexpr bool INDEPENDENT_PARTICIPANTS_INFERRED=false;
 inline constexpr bool PRESCRIBED_DOSE=false;
 inline constexpr bool EMPIRICAL_VALIDATION=false;
 static_assert(TOTAL.valid&&TOTAL.validity_total==1000&&TOTAL.cumulative==100999);
 static_assert(!ACCOUNT({REDUX::limit,1,0}).valid);
 static_assert(!ACCOUNT({1,0,REDUX::limit}).valid);
}
static_assert(VALID_SERIALIZATION());
static_assert(sizeof(OPERATIONS)/sizeof(OPERATIONS[0])==static_cast<unsigned>(INVESTMENT_DOMAIN::COUNT));
static_assert(!FIND(INVESTMENT_DOMAIN::COUNT).data);
static_assert(FINANCE::ROI(100,125).numerator==1&&FINANCE::ROI(100,125).denominator==4);
static_assert(FINANCE::ROI(100,75).negative);
static_assert(FINANCE::ROI(0,75).status==REDUX::Status::zero_baseline);
static_assert(REVIEW({},{}).proposed==ROUTE::HOLD);
inline constexpr bool HUMAN_WORTH_IS_FINANCIAL_ASSET=false;
inline constexpr bool AUTOMATIC_INTERVENTION_AUTHORIZED=false;
}
