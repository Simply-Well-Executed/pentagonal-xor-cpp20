// SPDX-License-Identifier: 0BSD
#pragma once
#include "STARS.hpp"

namespace SWE::idea {
using U=SWE::stars::U;
enum class STATUS : unsigned char { HOLD, CONFLICT, REVIEWABLE };
enum class FINDING : unsigned char { UNKNOWN, SUPPORTS, LIMITS, CONTRADICTS };
struct WITNESS { U source_id, claim_id, protocol_id; FINDING finding; };
struct COMMANDER_IN_CHEESE {
    U policy_id, revision_id, declared_bias_id, selection_rule_id;
};
struct NUANCE {
    WITNESS theory, practice;
    COMMANDER_IN_CHEESE policy;
    U abstraction_id, counterevidence_id;
    STATUS status;
};
constexpr NUANCE ABEXTRACTIZING(WITNESS t,WITNESS p,COMMANDER_IN_CHEESE c,
                                U abstraction,U counterevidence) noexcept {
    NUANCE n{t,p,c,abstraction,counterevidence,STATUS::HOLD};
    if(!t.source_id||!p.source_id||t.source_id==p.source_id||
       !t.claim_id||t.claim_id!=p.claim_id||!t.protocol_id||
       t.protocol_id!=p.protocol_id||!c.policy_id||!c.revision_id||
       !c.declared_bias_id||!c.selection_rule_id||!abstraction||
       (t.finding!=FINDING::SUPPORTS&&t.finding!=FINDING::LIMITS&&t.finding!=FINDING::CONTRADICTS)||
       (p.finding!=FINDING::SUPPORTS&&p.finding!=FINDING::LIMITS&&p.finding!=FINDING::CONTRADICTS))return n;
    if(t.finding==FINDING::CONTRADICTS||p.finding==FINDING::CONTRADICTS) {
        n.status=STATUS::CONFLICT;return n;
    }
    if(counterevidence)n.status=STATUS::REVIEWABLE;
    return n;
}
enum class JURISDICTION : unsigned char { FRANCE, CHINA, EGYPT, IRAN, UNITED_KINGDOM };
enum class DISCIPLINE : unsigned char { PSYCHOLOGY, ECONOMICS, POLITICAL_SCIENCE, MATERIALS_SCIENCE, ART };
struct ROUTE { U source[4]; };
constexpr bool COMPLETE(ROUTE r) noexcept {
    for(unsigned i=0;i<4;++i){
        if(!r.source[i])return false;
        for(unsigned j=0;j<i;++j)if(r.source[i]==r.source[j])return false;
    }
    return true;
}
struct FREEDOM { ROUTE jurisdiction[5]; U metric_id, population_id, period_id; };
struct SEXTANT { ROUTE discipline[5]; U calibration_id; };
constexpr bool COVERED(const ROUTE (&routes)[5]) noexcept {
    for(const auto& r:routes)if(!COMPLETE(r))return false;
    return true;
}
constexpr bool COVERED(const FREEDOM& f) noexcept {
    return COVERED(f.jurisdiction)&&f.metric_id&&f.population_id&&f.period_id;
}
constexpr bool COVERED(const SEXTANT& s) noexcept {
    return COVERED(s.discipline)&&s.calibration_id;
}
// One geometric sixth reference; not an extra discipline or astrological prediction.
inline constexpr unsigned SEXTANT_ARC_DEGREES=60;
inline constexpr unsigned PENTAGON_STEP_DEGREES=72;
enum class CULTURAL_ROUTE : unsigned char { UNKNOWN, MODS, GEEKS, BOTH, OTHER };
struct COUNTERCULTURE { U record_id; CULTURAL_ROUTE self_described; U provenance_id; };
enum class CHOICE : unsigned char { UNKNOWN, YES, NO, WITHDRAWN };
struct CLING {
    COUNTERCULTURE left,right;
    U shared_interest_id, scope_id;
    CHOICE left_choice,right_choice;
    bool exit_available;
};
constexpr bool CLUNG(const CLING& c) noexcept {
    return c.left.record_id&&c.right.record_id&&c.left.record_id!=c.right.record_id&&
           c.left.provenance_id&&c.right.provenance_id&&c.shared_interest_id&&c.scope_id&&
           c.left_choice==CHOICE::YES&&c.right_choice==CHOICE::YES&&c.exit_available;
}
// Connection is a separate edge; neither endpoint is changed or merged.
// No gender identity or attachment style inferred from culture or choice.
struct IDEA {
    SWE::stars::INPUT stars;
    NUANCE nuance;
    FREEDOM freedom;
    SEXTANT sextant;
    CLING connection;
    U hypothesis_id, counterexample_id;
};
constexpr STATUS REVIEW(const IDEA& i) noexcept {
    const auto stars=SWE::stars::REFLECT(i.stars);
    if(i.nuance.status==STATUS::CONFLICT||stars.status==SWE::psychoanalysis::STATUS::CONFLICT)return STATUS::CONFLICT;
    return stars.status==SWE::psychoanalysis::STATUS::PASS&&i.nuance.status==STATUS::REVIEWABLE&&COVERED(i.freedom)&&
           COVERED(i.sextant)&&CLUNG(i.connection)&&i.hypothesis_id&&i.counterexample_id?
           STATUS::REVIEWABLE:STATUS::HOLD;
}
inline constexpr bool HUMAN_RANK_AUTHORIZED=false;
inline constexpr bool IDENTITY_INFERENCE_AUTHORIZED=false;
inline constexpr bool EMPIRICAL_RELEASE_AUTHORIZED=false;
}
