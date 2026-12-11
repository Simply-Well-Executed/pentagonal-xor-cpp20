// SPDX-License-Identifier: 0BSD
#pragma once
#include "JUSTICE.hpp"
#include "FORENSICS_CIA_NINE.hpp"

namespace SWE::policework {
using U=SWE::justice::U;
namespace F=FORENSIC_SCIENCES;
namespace C=FORENSICS_CIA_NINE;
enum class STATUS : unsigned char { UNKNOWN, HOLD, REVIEWABLE };
struct BINGO_WINGS { SWE::justice::SPECIALITY speciality; U observation_id,provenance_id; };
struct POLICEWORK {
    BINGO_WINGS wing;
    C::CARD card;
    F::QUALITY quality;
    U claim_id,protocol_id,lawful_basis_id,counterevidence_review_id,independent_review_id;
};
constexpr bool COMPLETE_NINE(const C::CARD& c) noexcept {
    if(static_cast<unsigned>(c.domain)>static_cast<unsigned>(F::FORENSIC_DOMAIN::EVIDENCE_PRESENTATION)||
       static_cast<unsigned>(c.suit)>static_cast<unsigned>(C::SUIT::ANALYSIS))return false;
    for(unsigned i=0;i<9;++i)if(static_cast<unsigned>(c.tier[i])!=i+1)return false;
    return true;
}
constexpr STATUS REVIEW(const POLICEWORK& p) noexcept {
    if(!p.wing.observation_id)return STATUS::UNKNOWN;
    if(static_cast<unsigned>(p.wing.speciality)>4||!p.wing.provenance_id||
       !p.claim_id||!p.protocol_id||!p.lawful_basis_id||!p.counterevidence_review_id||
       !p.independent_review_id||!COMPLETE_NINE(p.card)||!p.quality.reliable_process())
        return STATUS::HOLD;
    return STATUS::REVIEWABLE;
}
inline constexpr bool PRESUMPTION_OF_GUILT=false;
inline constexpr bool AUTOMATED_ENFORCEMENT=false;
}
