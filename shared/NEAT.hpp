// SPDX-License-Identifier: 0BSD
#pragma once
#include "redux.hpp"

namespace SWE::neat {
using U=REDUX::U;
enum class CLAIM_KIND : unsigned char {
    UNKNOWN, DEFINITION, MATHEMATICAL, OBSERVATION, ASSOCIATION,
    CAUSAL, FORECAST, ANALOGY, NORMATIVE
};
enum class SOURCE_KIND : unsigned char {
    UNKNOWN, ORIGINAL_RESEARCH, STANDARD, ENCYCLOPEDIA, BLOG,
    TECHNICAL_GUIDE, PROJECT_RECORD, SYNTHETIC
};
enum class FINDING : unsigned char { UNKNOWN, SUPPORTS, LIMITS, CONTRADICTS };
enum class CHECK : unsigned char { UNKNOWN, PASS, FAIL, NOT_APPLICABLE };
enum class STATUS : unsigned char { HOLD, CONFLICT, EXPLORATORY, REVIEWABLE };
enum class BIAS : unsigned char {
    SELECTION, MEASUREMENT, CONFOUNDING, MISSINGNESS, PUBLICATION,
    DEPENDENCE, TEMPORAL_DRIFT, MODEL_SPECIFICATION, COUNT
};
enum class USE : unsigned char { UNKNOWN, METHOD, DESCRIPTIVE, INFERENTIAL };
struct SOURCE {
    U id, origin_family, claim_id, locator_id;
    SOURCE_KIND kind;
    FINDING finding;
    bool inspected, independently_assessed;
};
struct QUADITIONARY { SOURCE lane[4]; };
struct CHECK_RECEIPT { CHECK value; U evidence_id; };
struct NEAT {
    U claim_id, topic_id, revision_id, protocol_id;
    CLAIM_KIND kind;
    USE intended_use;
    QUADITIONARY topology;
    CHECK_RECEIPT bias[static_cast<unsigned>(BIAS::COUNT)];
    CHECK_RECEIPT scope, units, uncertainty, counterevidence, reproducibility;
    CHECK_RECEIPT inference_design, external_validity, human_impact, privacy;
    U population_id, sampling_frame_id, denominator_definition_id, time_window_id;
    bool about_people;
};
struct STANDARDIZATION {
    NEAT original;
    STATUS status;
    unsigned distinct_origin_families;
    bool strict_source_pattern;
};
constexpr bool KNOWN(CHECK_RECEIPT c,bool allow_na=false) noexcept {
    return c.evidence_id && (c.value==CHECK::PASS ||
                              (allow_na&&c.value==CHECK::NOT_APPLICABLE));
}
constexpr bool FAILURE(CHECK_RECEIPT c) noexcept {return c.value==CHECK::FAIL;}
constexpr bool EMPIRICAL(CLAIM_KIND k) noexcept {
    return k==CLAIM_KIND::OBSERVATION||k==CLAIM_KIND::ASSOCIATION||
           k==CLAIM_KIND::CAUSAL||k==CLAIM_KIND::FORECAST;
}
constexpr bool INFERENCE(CLAIM_KIND k) noexcept {
    return k==CLAIM_KIND::ASSOCIATION||k==CLAIM_KIND::CAUSAL||k==CLAIM_KIND::FORECAST;
}
constexpr STANDARDIZATION REVIEW(const NEAT& q) noexcept {
    STANDARDIZATION r{q,STATUS::HOLD,0,false};
    bool complete=true,conflict=false,support=false;
    for(unsigned i=0;i<4;++i) {
        const auto& s=q.topology.lane[i];
        bool distinct=true;
        if(!s.id||!s.origin_family||s.claim_id!=q.claim_id||!s.locator_id||
           s.kind==SOURCE_KIND::UNKNOWN||
           static_cast<unsigned>(s.kind)>static_cast<unsigned>(SOURCE_KIND::SYNTHETIC)||
           (s.finding!=FINDING::SUPPORTS&&s.finding!=FINDING::LIMITS&&
            s.finding!=FINDING::CONTRADICTS)||!s.inspected||!s.independently_assessed)
            complete=false;
        for(unsigned j=0;j<i;++j) {
            if(s.id==q.topology.lane[j].id)complete=false;
            if(s.origin_family==q.topology.lane[j].origin_family)distinct=false;
        }
        if(distinct&&s.origin_family)++r.distinct_origin_families;
        if(s.inspected&&s.claim_id==q.claim_id&&s.finding==FINDING::CONTRADICTS)conflict=true;
        if(s.inspected&&s.claim_id==q.claim_id&&s.finding==FINDING::SUPPORTS&&
           s.kind!=SOURCE_KIND::SYNTHETIC&&s.kind!=SOURCE_KIND::PROJECT_RECORD)support=true;
    }
    r.strict_source_pattern=q.topology.lane[0].kind==SOURCE_KIND::ORIGINAL_RESEARCH&&
        q.topology.lane[1].kind==SOURCE_KIND::ENCYCLOPEDIA&&
        q.topology.lane[2].kind==SOURCE_KIND::BLOG&&q.topology.lane[3].kind==SOURCE_KIND::BLOG;
    if(conflict){r.status=STATUS::CONFLICT;return r;}
    if(!q.claim_id||!q.topic_id||!q.revision_id||!q.protocol_id||
       q.kind==CLAIM_KIND::UNKNOWN||
       static_cast<unsigned>(q.kind)>static_cast<unsigned>(CLAIM_KIND::NORMATIVE)||
       (q.intended_use!=USE::METHOD&&q.intended_use!=USE::DESCRIPTIVE&&
        q.intended_use!=USE::INFERENTIAL))return r;
    if(q.kind==CLAIM_KIND::ANALOGY||q.kind==CLAIM_KIND::NORMATIVE) {
        r.status=STATUS::EXPLORATORY;return r;
    }
    if(!complete||!support)return r;
    const bool empirical=EMPIRICAL(q.kind);
    for(const auto& b:q.bias)if(!KNOWN(b,!empirical))return r;
    if(!KNOWN(q.scope)||!KNOWN(q.units)||!KNOWN(q.counterevidence)||
       !KNOWN(q.uncertainty,!empirical)||!KNOWN(q.reproducibility)||
       !KNOWN(q.inference_design,!INFERENCE(q.kind))||
       !KNOWN(q.external_validity,!empirical))return r;
    if(empirical&&(!q.population_id||!q.sampling_frame_id||
       !q.denominator_definition_id||!q.time_window_id))return r;
    if(q.about_people&&(!KNOWN(q.human_impact)||!KNOWN(q.privacy)))return r;
    if(!q.about_people&&(!KNOWN(q.human_impact,true)||!KNOWN(q.privacy,true)))return r;
    if(q.intended_use==USE::INFERENTIAL&&(!INFERENCE(q.kind)||
       r.distinct_origin_families<2))return r;
    if(INFERENCE(q.kind)&&q.intended_use!=USE::INFERENTIAL)return r;
    // Reviewable is a metadata gate only. Evidence claims need external audit.
    r.status=STATUS::REVIEWABLE;return r;
}
// Binary prevalence bounds with known eligible total and unknown outcomes.
// No random-missing assumption. Not a confidence interval.
struct COUNTS { U eligible, observed_positive, observed_negative, missing; };
struct BOUNDS { COUNTS original; REDUX::Ratio low, high; bool valid; };
constexpr BOUNDS MISSING_BOUNDS(COUNTS c) noexcept {
    constexpr REDUX::Ratio invalid{REDUX::Status::invalid_input,false,0,0};
    BOUNDS r{c,invalid,invalid,false};
    if(!c.eligible||c.observed_positive>c.eligible||
       c.observed_negative>c.eligible-c.observed_positive||
       c.missing!=c.eligible-c.observed_positive-c.observed_negative)return r;
    r.low=REDUX::fraction(c.observed_positive,c.eligible);
    r.high=REDUX::fraction(c.observed_positive+c.missing,c.eligible);
    r.valid=true;return r;
}
inline constexpr bool REVIEWABLE_ESTABLISHES_TRUTH=false;
inline constexpr bool AUTOMATIC_HUMAN_DECISION_AUTHORIZED=false;
inline constexpr bool MISSING_IS_ZERO=false;
inline constexpr bool SOURCE_COUNT_IS_INDEPENDENCE=false;
}
