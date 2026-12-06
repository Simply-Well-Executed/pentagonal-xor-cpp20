// SPDX-License-Identifier: 0BSD
#pragma once
#include "STANDARDIZATION.hpp"

namespace SWE::tidy {
namespace N=SWE::neat;
using U=N::U;
enum class STAGE : unsigned char {
    QUESTION, MEASUREMENT, DESCRIPTION, INFERENCE, COMPARISON,
    MODELING, COMMUNICATION, COUNT
};
enum class SCALE : unsigned char { UNKNOWN, NOMINAL, ORDINAL, QUANTITATIVE };
enum class AIM : unsigned char { UNKNOWN, DESCRIBE, ESTIMATE, COMPARE, RELATE, PREDICT };
enum class DESIGN : unsigned char { UNKNOWN, SINGLE_SAMPLE, INDEPENDENT, PAIRED, REPEATED, CLUSTERED, TIME_SERIES };
enum class FAMILY : unsigned char {
    HOLD, DESCRIPTIVE, ESTIMATION, FREQUENCY, INDEPENDENT_DIFFERENCE,
    PAIRED_DIFFERENCE, MULTIGROUP_DIFFERENCE, RELATIONSHIP, PREDICTION, SPECIALIST_REVIEW
};
enum class STATUS : unsigned char { HOLD, CONFLICT, EXPLORATORY, PLAN_REVIEWABLE };
struct DESIGN_RECORD {
    U question_id, data_definition_id, sampling_unit_id, analysis_unit_id;
    U response_id, explanatory_id, estimand_id, protocol_id;
    U groups;
    SCALE response_scale;
    AIM aim;
    DESIGN design;
};
constexpr FAMILY ROUTE(DESIGN_RECORD d) noexcept {
    if(!d.question_id||!d.data_definition_id||!d.sampling_unit_id||
       !d.analysis_unit_id||!d.response_id||!d.estimand_id||!d.protocol_id||
       d.response_scale==SCALE::UNKNOWN||
       static_cast<unsigned>(d.response_scale)>static_cast<unsigned>(SCALE::QUANTITATIVE)||
       d.aim==AIM::UNKNOWN||static_cast<unsigned>(d.aim)>static_cast<unsigned>(AIM::PREDICT)||
       d.design==DESIGN::UNKNOWN||static_cast<unsigned>(d.design)>static_cast<unsigned>(DESIGN::TIME_SERIES))
        return FAMILY::HOLD;
    if(d.aim==AIM::DESCRIBE)return FAMILY::DESCRIPTIVE;
    if(d.design==DESIGN::CLUSTERED||d.design==DESIGN::REPEATED||
       d.design==DESIGN::TIME_SERIES||d.sampling_unit_id!=d.analysis_unit_id)
        return FAMILY::SPECIALIST_REVIEW;
    if(d.aim==AIM::ESTIMATE)return FAMILY::ESTIMATION;
    if(d.aim==AIM::COMPARE) {
        if(d.groups<2||!d.explanatory_id||d.design==DESIGN::SINGLE_SAMPLE)return FAMILY::HOLD;
        if(d.design==DESIGN::PAIRED) {
            if(d.groups!=2||d.response_scale==SCALE::NOMINAL)return FAMILY::SPECIALIST_REVIEW;
            return FAMILY::PAIRED_DIFFERENCE;
        }
        if(d.design!=DESIGN::INDEPENDENT)return FAMILY::SPECIALIST_REVIEW;
        if(d.response_scale==SCALE::NOMINAL)return FAMILY::FREQUENCY;
        return d.groups==2?FAMILY::INDEPENDENT_DIFFERENCE:FAMILY::MULTIGROUP_DIFFERENCE;
    }
    if(!d.explanatory_id)return FAMILY::HOLD;
    if(d.design==DESIGN::PAIRED)return FAMILY::SPECIALIST_REVIEW;
    return d.aim==AIM::PREDICT?FAMILY::PREDICTION:FAMILY::RELATIONSHIP;
}
struct SCAFFOLD {
    N::NEAT knowledge;
    DESIGN_RECORD design;
    N::CHECK_RECEIPT stage[static_cast<unsigned>(STAGE::COUNT)];
    N::CHECK_RECEIPT sample_size_plan, dependence_review, method_assumptions,
        effect_and_uncertainty_plan, multiplicity_plan, diagnostics_plan;
    U analysis_plan_id, reporting_plan_id;
    bool prespecified;
};
struct TIDY {
    SCAFFOLD original;
    N::STANDARDIZATION neat;
    FAMILY family;
    STATUS status;
    unsigned missing_stage_mask;
};
constexpr bool REQUIRED(STAGE s,AIM a) noexcept {
    if(s==STAGE::INFERENCE)return a!=AIM::DESCRIBE;
    if(s==STAGE::COMPARISON)return a==AIM::COMPARE;
    if(s==STAGE::MODELING)return a==AIM::RELATE||a==AIM::PREDICT;
    return true;
}
constexpr TIDY REVIEW(const SCAFFOLD& s) noexcept {
    const auto neat=N::REVIEW(s.knowledge);
    TIDY r{s,neat,ROUTE(s.design),STATUS::HOLD,0};
    for(unsigned i=0;i<static_cast<unsigned>(STAGE::COUNT);++i)
        if(!N::KNOWN(s.stage[i],!REQUIRED(static_cast<STAGE>(i),s.design.aim)))
            r.missing_stage_mask|=1u<<i;
    if(neat.status==N::STATUS::CONFLICT){r.status=STATUS::CONFLICT;return r;}
    if(neat.status==N::STATUS::EXPLORATORY){r.status=STATUS::EXPLORATORY;return r;}
    if(neat.status!=N::STATUS::REVIEWABLE||r.missing_stage_mask||
       r.family==FAMILY::HOLD||r.family==FAMILY::SPECIALIST_REVIEW||
       !s.analysis_plan_id||!s.reporting_plan_id||
       s.design.protocol_id!=s.knowledge.protocol_id)return r;
    if(s.design.aim==AIM::DESCRIBE) {
        if(s.knowledge.intended_use!=N::USE::DESCRIPTIVE)return r;
    } else {
        if(!s.prespecified||!N::KNOWN(s.sample_size_plan)||
           !N::KNOWN(s.dependence_review)||!N::KNOWN(s.method_assumptions)||
           !N::KNOWN(s.effect_and_uncertainty_plan)||!N::KNOWN(s.multiplicity_plan)||
           !N::KNOWN(s.diagnostics_plan))return r;
        if(s.design.aim!=AIM::ESTIMATE&&s.knowledge.intended_use!=N::USE::INFERENTIAL)return r;
    }
    r.status=STATUS::PLAN_REVIEWABLE;return r;
}
// A route is a candidate method family, not a selected test or result.
// No statistical tests are executed and no population conclusion is inferred.
inline constexpr bool TEST_EXECUTED=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
