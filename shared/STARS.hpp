// SPDX-License-Identifier: 0BSD
#pragma once
#include "PSYCHOANALYSIS.hpp"

namespace SWE::stars {
namespace A=SWE::psychoanalysis;
using U=A::U;
enum class LEAGUE : unsigned char { SUPPORT, BOTTOM_CARRY, JUNGLE, TOP, MID };
enum class DOTA : unsigned char { CARRY=1, MID=2, OFFLANE=3, SOFT_SUPPORT=4, HARD_SUPPORT=5 };
enum class NUANCE : unsigned char {
    SUPPORT_VS_HARD_SUPPORT, ADC_VS_FARM_PRIORITY, JUNGLE_VS_ROAMING_SUPPORT,
    TOP_VS_OFFLANE, MID_VS_MID_NOT_CLASS
};
struct PERSPECTIVE {
    A::FACULTY faculty;
    LEAGUE league;
    DOTA dota;
    NUANCE nuance;
    bool exact_equivalence;
};
// YANG is a functional analogy, not a mapping of player identity or rank.
inline constexpr PERSPECTIVE YANG[5]={
    {A::FACULTY::STANDARDIZATION,LEAGUE::SUPPORT,DOTA::HARD_SUPPORT,NUANCE::SUPPORT_VS_HARD_SUPPORT,false},
    {A::FACULTY::NEAT,LEAGUE::BOTTOM_CARRY,DOTA::CARRY,NUANCE::ADC_VS_FARM_PRIORITY,false},
    {A::FACULTY::TIDY,LEAGUE::JUNGLE,DOTA::SOFT_SUPPORT,NUANCE::JUNGLE_VS_ROAMING_SUPPORT,false},
    {A::FACULTY::SCAFFOLD,LEAGUE::TOP,DOTA::OFFLANE,NUANCE::TOP_VS_OFFLANE,false},
    {A::FACULTY::KUNTING,LEAGUE::MID,DOTA::MID,NUANCE::MID_VS_MID_NOT_CLASS,false}
};
constexpr bool VALID_MAP() noexcept {
    unsigned league=0,dota=0;
    for(unsigned i=0;i<5;++i) {
        const auto p=YANG[i];
        const auto l=static_cast<unsigned>(p.league),d=static_cast<unsigned>(p.dota);
        if(static_cast<unsigned>(p.faculty)!=i||l>=5||d<1||d>5||
           (league&(1u<<l))||(dota&(1u<<d))||p.exact_equivalence)return false;
        league|=1u<<l;dota|=1u<<d;
    }
    return league==31u&&dota==62u;
}
static_assert(VALID_MAP());
struct INPUT {
    A::PENTAGON pentagon;
    A::RECEIPT league_review, nuance_review;
    U revision_id, protocol_id;
};
struct STARS {
    INPUT original;
    A::AXOM axom;
    bool xor6, xor7;
    unsigned unresolved;
    A::STATUS status;
};
constexpr STARS REFLECT(INPUT i) noexcept {
    const auto a=A::REFLECT(i.pentagon,i.revision_id,i.protocol_id);
    const auto l=i.league_review,n=i.nuance_review;
    bool lu=true,nu=n.evidence_id!=l.evidence_id;
    for(const auto& r:i.pentagon.vertex) {
        if(l.evidence_id==r.evidence_id)lu=false;
        if(n.evidence_id==r.evidence_id)nu=false;
    }
    const bool lb=lu&&A::ACTIVE(l,i.revision_id,i.protocol_id);
    const bool nb=nu&&A::ACTIVE(n,i.revision_id,i.protocol_id);
    const bool x6=a.parity^lb;
    const unsigned missing=a.unresolved+unsigned(!lb)+unsigned(!nb);
    const bool conflict=a.status==A::STATUS::CONFLICT||
                        l.status==A::STATUS::CONFLICT||n.status==A::STATUS::CONFLICT;
    return {i,a,x6,bool(x6^nb),missing,
        conflict?A::STATUS::CONFLICT:missing?A::STATUS::HOLD:A::STATUS::PASS};
}
// Bits are admission indicators; zero is not a negative scientific finding.
// No identity/personality prediction, clinical assessment or statistical release.
inline constexpr bool RELEASE_AUTHORIZED=false;
}
