// SPDX-License-Identifier: 0BSD
#pragma once
#include "ACADEMIC_INTEGRITY.hpp"
namespace SWE::invehicles {
using U=REDUX::U;
enum class DOMAIN : unsigned char {
 NEUROPLASTICITY, EDUCATION, ACCESSIBILITY, RESEARCH,
 INFRASTRUCTURE, FINANCE, RECOVERY, PREVENTION, COUNT
};
struct TOPOLOGY {
 DOMAIN domain;
 const char* investment;
 const char* developed_outcome;
 const char* difficulty;
 const char* return_measure;
};
inline constexpr TOPOLOGY TOPOLOGIES[]{
 {DOMAIN::NEUROPLASTICITY,"rehabilitation","functional capability","learning barriers","retained functional gain"},
 {DOMAIN::EDUCATION,"instruction","knowledge and skills","task complexity","retention and transfer"},
 {DOMAIN::ACCESSIBILITY,"accommodation","access and independence","environmental barriers","access improvement"},
 {DOMAIN::RESEARCH,"experimentation","validated knowledge","uncertainty","reproducibility"},
 {DOMAIN::INFRASTRUCTURE,"construction","operational capacity","physical constraints","useful capacity"},
 {DOMAIN::FINANCE,"capital","financial assets","risk and cost","net financial return"},
 {DOMAIN::RECOVERY,"rest and support","restored capacity","fatigue","functional restoration"},
 {DOMAIN::PREVENTION,"protective resources","reduced harm","hazard exposure","risk reduction"}
};
constexpr const TOPOLOGY* FIND(DOMAIN d) noexcept {
 const auto i=static_cast<unsigned>(d);
 return i<static_cast<unsigned>(DOMAIN::COUNT)?&TOPOLOGIES[i]:nullptr;
}
namespace NEUROPLASTICITY { inline constexpr auto topology=TOPOLOGIES[0]; }
namespace EDUCATION { inline constexpr auto topology=TOPOLOGIES[1]; }
namespace ACCESSIBILITY { inline constexpr auto topology=TOPOLOGIES[2]; }
namespace RESEARCH { inline constexpr auto topology=TOPOLOGIES[3]; }
namespace INFRASTRUCTURE { inline constexpr auto topology=TOPOLOGIES[4]; }
namespace FINANCE {
 inline constexpr auto topology=TOPOLOGIES[5];
 // Same currency, valuation date basis, and scope required.
 constexpr REDUX::Ratio ROI(U cost,U proceeds) noexcept {
  return proceeds<cost?REDUX::fraction(cost-proceeds,cost,true):
                        REDUX::fraction(proceeds-cost,cost);
 }
}
namespace RECOVERY { inline constexpr auto topology=TOPOLOGIES[6]; }
namespace PREVENTION { inline constexpr auto topology=TOPOLOGIES[7]; }

enum class ROUTE : unsigned char {
 HOLD, REVIEW, ADAPT, RECOVER, CONTINUE, STOP
};
enum class CONSENT : unsigned char { UNKNOWN, YES, NO, WITHDRAWN };
enum class SIGNAL : unsigned char { UNKNOWN, NO, YES };
struct VECTOR {
 DOMAIN domain;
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
 if(!FIND(v.domain)||!v.observation_id||!v.protocol_id||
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
static_assert(sizeof(TOPOLOGIES)/sizeof(TOPOLOGIES[0])==static_cast<unsigned>(DOMAIN::COUNT));
static_assert(!FIND(DOMAIN::COUNT));
static_assert(FINANCE::ROI(100,125).numerator==1&&FINANCE::ROI(100,125).denominator==4);
static_assert(FINANCE::ROI(100,75).negative);
static_assert(FINANCE::ROI(0,75).status==REDUX::Status::zero_baseline);
static_assert(REVIEW({},{}).proposed==ROUTE::HOLD);
inline constexpr bool HUMAN_WORTH_IS_FINANCIAL_ASSET=false;
inline constexpr bool AUTOMATIC_INTERVENTION_AUTHORIZED=false;
}
