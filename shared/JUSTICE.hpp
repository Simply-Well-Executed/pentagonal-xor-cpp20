// SPDX-License-Identifier: 0BSD
#pragma once
#include "IDEA.hpp"

namespace SWE::justice {
using U=SWE::idea::U;
using COUNTRY=SWE::idea::JURISDICTION;
enum class SPECIALITY : unsigned char { INTERPERSONAL, BUSINESS, FAITH, ILLEGAL, LEGAL };
struct EDGE { COUNTRY from,to; SPECIALITY speciality; };
inline constexpr EDGE SPECIALITIES[5]={
    {COUNTRY::FRANCE,COUNTRY::CHINA,SPECIALITY::INTERPERSONAL},
    {COUNTRY::CHINA,COUNTRY::EGYPT,SPECIALITY::BUSINESS},
    {COUNTRY::EGYPT,COUNTRY::IRAN,SPECIALITY::FAITH},
    {COUNTRY::UNITED_KINGDOM,COUNTRY::IRAN,SPECIALITY::ILLEGAL},
    {COUNTRY::UNITED_KINGDOM,COUNTRY::FRANCE,SPECIALITY::LEGAL}
};
constexpr bool EDGE_VALID(EDGE e) noexcept {
    for(const auto& x:SPECIALITIES)
        if(x.from==e.from&&x.to==e.to&&x.speciality==e.speciality)return true;
    return false;
}
// Field/edge metaphor only. No nationality or belief implies a legal finding.
struct MAGNET { EDGE edge; U relation_id,scope_id,provenance_id; };
constexpr bool REVIEW(const MAGNET& m) noexcept {
    return EDGE_VALID(m.edge)&&m.relation_id&&m.scope_id&&m.provenance_id;
}
enum class ECONOMY : unsigned char { UNKNOWN, INFORMAL, UNDERGROUND, HOUSEHOLD, ILLEGAL };
struct SHADOW_ECONOMY { ECONOMY category; U definition_id,scope_id,source_id; };
constexpr bool REVIEW(const SHADOW_ECONOMY& s) noexcept {
    return s.category!=ECONOMY::UNKNOWN&&static_cast<unsigned>(s.category)<=4&&
           s.definition_id&&s.scope_id&&s.source_id;
}
enum class METRIC : unsigned char { UNKNOWN, FORCED_LABOUR_PROFIT, SHADOW_OUTPUT, SHADOW_GDP_SHARE };
struct DATA {
    U record_id,source_id,scope_id,period_id,unit_id;
    METRIC metric;
    U numerator,denominator;
    bool known;
};
enum class CORRECTION : unsigned char { HOLD, NUMERIC_REVIEW, SEMANTIC_REVIEW };
struct ERRATA { DATA original,corrected; U reason_id,author_id,reviewer_id,audit_id; };
constexpr bool VALID(DATA d) noexcept {
    return d.record_id&&d.source_id&&d.scope_id&&d.period_id&&d.unit_id&&
           d.metric!=METRIC::UNKNOWN&&static_cast<unsigned>(d.metric)<=3&&
           d.denominator&&d.known;
}
constexpr CORRECTION UNBIASED_DATA_CORRECTION_METHOD_GMP(const ERRATA& e) noexcept {
    const auto a=e.original,b=e.corrected;
    if(!VALID(a)||!VALID(b)||a.record_id==b.record_id||!e.reason_id||
       !e.author_id||!e.reviewer_id||e.author_id==e.reviewer_id||!e.audit_id)
        return CORRECTION::HOLD;
    return a.metric==b.metric&&a.scope_id==b.scope_id&&a.period_id==b.period_id&&a.unit_id==b.unit_id?
        CORRECTION::NUMERIC_REVIEW:CORRECTION::SEMANTIC_REVIEW;
}
inline constexpr U ILO_2024_FORCED_LABOUR_PROFIT_USD=236000000000ULL;
inline constexpr bool SHADOW_WORLD_TOTAL_KNOWN=false;
inline constexpr bool ORIGINAL_MUTATION_AUTHORIZED=false;
inline constexpr bool GMP_COMPLIANCE_ESTABLISHED=false;
struct JUSTICE {
    SWE::idea::FREEDOM freedom;
    SWE::idea::NUANCE nuance;
    MAGNET magnet[5];
};
constexpr bool REVIEW(const JUSTICE& j) noexcept {
    if(!SWE::idea::COVERED(j.freedom))return false;
    const auto& n=j.nuance;
    if(SWE::idea::ABEXTRACTIZING(n.theory,n.practice,n.policy,n.abstraction_id,
       n.counterevidence_id).status!=SWE::idea::STATUS::REVIEWABLE)return false;
    for(unsigned i=0;i<5;++i){
        if(!REVIEW(j.magnet[i])||j.magnet[i].edge.speciality!=SPECIALITIES[i].speciality)return false;
        for(unsigned k=0;k<i;++k)if(j.magnet[k].relation_id==j.magnet[i].relation_id)return false;
    }
    return true;
}
}
