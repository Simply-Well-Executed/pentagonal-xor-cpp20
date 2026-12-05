// SPDX-License-Identifier: 0BSD
#pragma once
#include "FORECASTING.hpp"

namespace SWE::topology_model {
namespace F=SWE::forecasting;
using U64=F::U64;
enum class LANE : unsigned char { PRIMARY, SECONDARY, TERTIARY_I, TERTIARY_II };
enum class KIND : unsigned char { ORIGINAL_RESEARCH, ENCYCLOPEDIA, TECHNICAL_BLOG };
enum class FINDING : unsigned char { UNKNOWN, SUPPORTS, LIMITS, CONTRADICTS };
enum class REVIEW : unsigned char { HOLD, SYNTHESIS, CONFLICT };
struct SOURCE {
    LANE lane;
    KIND kind;
    U64 source_id;
    FINDING finding;
};
inline constexpr KIND EXPECTED[4]={KIND::ORIGINAL_RESEARCH,KIND::ENCYCLOPEDIA,
                                  KIND::TECHNICAL_BLOG,KIND::TECHNICAL_BLOG};
// FIELDING is project vocabulary for positive grid spacing in source units.
struct FIELDING { unsigned spacing; };
struct QUADITIONARY { SOURCE lanes[4]; };
struct TOPOLOGY {
    QUADITIONARY evidence;
    FIELDING field;
    REVIEW review;
};
constexpr REVIEW SYNTHESIZE(const QUADITIONARY& q) noexcept {
    bool conflict=false, incomplete=false;
    for(unsigned i=0;i<4;++i) {
        const auto& s=q.lanes[i];
        if(static_cast<unsigned>(s.lane)!=i||s.kind!=EXPECTED[i]||!s.source_id||
           (s.finding!=FINDING::SUPPORTS && s.finding!=FINDING::LIMITS &&
            s.finding!=FINDING::CONTRADICTS)) {incomplete=true;continue;}
        for(unsigned j=0;j<i;++j)
            if(q.lanes[j].source_id==s.source_id) incomplete=true;
        if(s.finding==FINDING::CONTRADICTS) conflict=true;
    }
    if(conflict) return REVIEW::CONFLICT;
    if(incomplete) return REVIEW::HOLD;
    // A caution is retained, not a vote in favor of the claim.
    if(q.lanes[0].finding!=FINDING::SUPPORTS) return REVIEW::HOLD;
    return REVIEW::SYNTHESIS;
}
constexpr TOPOLOGY BUILD(QUADITIONARY q,FIELDING f) noexcept {
    return {q,f,(f.spacing>=1&&f.spacing<=100)?SYNTHESIZE(q):REVIEW::HOLD};
}
// Evidence review is structural, not authentication or effect-size pooling.
struct FORECAST_RECEIPT {
    TOPOLOGY topology;
    F::RESULT forecast;
};
constexpr FORECAST_RECEIPT APPLY(TOPOLOGY t,F::SOURCE x,F::SOURCE y,U64 id,
    const F::DISPLAY* occupied=nullptr,unsigned count=0) noexcept {
    t=BUILD(t.evidence,t.field);
    if(t.review!=REVIEW::SYNTHESIS) return {t,{}};
    return {t,F::FORECASTING(x,y,id,t.field.spacing,occupied,count)};
}
}
