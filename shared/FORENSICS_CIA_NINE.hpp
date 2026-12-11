// SPDX-License-Identifier: 0BSD
#pragma once
#include "FORENSIC_SCIENCES.hpp"
#include "DIGITAL_FORENSICS.hpp"

// FORENSICS_CIA_NINE C++20
//
// Project organization: C I A == CLASSIFICATION / INVESTIGATION / ANALYSIS.
// This is NOT a claim that forensic science universally has nine tiers and
// NOT a reference to, endorsement by, or model of the U.S. CIA.
//
// Each CARD has exactly nine ordered tiers. The order is a project traversal
// synthesized from multilingual forensic sources. DIGITAL_FORENSICS receives
// a specialized nine-stage path matching French informatique-legale terms:
// collect, identify, describe, secure, extract, authenticate, analyze,
// interpret, explain.
namespace FORENSICS_CIA_NINE {

enum class SUIT : unsigned char {
    CLASSIFICATION,
    INVESTIGATION,
    ANALYSIS
};

enum class TIER : unsigned char {
    CLASSIFY=1,
    COLLECT=2,
    IDENTIFY=3,
    DESCRIBE=4,
    SECURE=5,
    EXTRACT_AUTHENTICATE=6,
    ANALYZE=7,
    INTERPRET=8,
    EXPLAIN_REPORT=9
};

struct CARD {
    FORENSIC_SCIENCES::FORENSIC_DOMAIN domain;
    SUIT suit;
    TIER tier[9];
};

constexpr CARD STACK(FORENSIC_SCIENCES::FORENSIC_DOMAIN domain,SUIT suit) noexcept {
    return {domain,suit,{
        TIER::CLASSIFY,
        TIER::COLLECT,
        TIER::IDENTIFY,
        TIER::DESCRIBE,
        TIER::SECURE,
        TIER::EXTRACT_AUTHENTICATE,
        TIER::ANALYZE,
        TIER::INTERPRET,
        TIER::EXPLAIN_REPORT
    }};
}
// All nine tiers are checked by NINE below; endpoint-only validation is insufficient.

constexpr bool NINE(const CARD& card) noexcept {
    for(unsigned i=0;i<9;++i)
        if(unsigned(card.tier[i])!=i+1u)return false;
    return true;
}

// The digital card maps the prior project vocabulary onto the evidence path.
// TWITCHING/FINGERPRINTS are observations within the path, not proof of actor.
struct DIGITAL_CARD {
    CARD card;
    bool twitching_observed;
    bool fingerprints_preserved;
    bool reverse_etching_candidate_only;
};

constexpr DIGITAL_CARD DIGITAL(SUIT suit) noexcept {
    return {STACK(FORENSIC_SCIENCES::FORENSIC_DOMAIN::DIGITAL_FORENSICS,suit),
            true,true,true};
}

// Three suits x the established umbrella domains. Every tree has the same
// auditable nine-tier traversal; domain-specific science remains in DOMAIN.
inline constexpr unsigned SUITS=3u;
inline constexpr unsigned TIERS=9u;

constexpr bool REGRESSION() noexcept {
    constexpr auto c=DIGITAL(SUIT::CLASSIFICATION);
    constexpr auto i=DIGITAL(SUIT::INVESTIGATION);
    constexpr auto a=DIGITAL(SUIT::ANALYSIS);
    return NINE(c.card)&&NINE(i.card)&&NINE(a.card)&&
           c.fingerprints_preserved&&
           i.reverse_etching_candidate_only&&
           a.card.domain==FORENSIC_SCIENCES::FORENSIC_DOMAIN::DIGITAL_FORENSICS;
}
static_assert(REGRESSION());
constexpr bool REJECT_ALL_TIER_MUTATIONS() noexcept {
    for(unsigned i=0;i<9;++i){
        auto c=STACK(FORENSIC_SCIENCES::FORENSIC_DOMAIN::CORE_SCIENCE,SUIT::ANALYSIS);
        c.tier[i]=static_cast<TIER>(0);
        if(NINE(c))return false;
    }
    return true;
}
static_assert(REJECT_ALL_TIER_MUTATIONS());

inline constexpr bool CIA_MEANS_CLASSIFICATION_INVESTIGATION_ANALYSIS=true;
inline constexpr bool CIA_MEANS_US_AGENCY=false;
inline constexpr bool NINE_TIERS_ARE_PROJECT_TAXONOMY=true;
inline constexpr bool NINE_TIERS_ARE_UNIVERSAL_FORENSIC_STANDARD=false;
inline constexpr bool MULTILINGUAL_EN_FR_ZH_SYNTHESIS=true;
inline constexpr bool TRACE_EQUALS_PROOF=false;
inline constexpr bool FINGERPRINT_EQUALS_PERSON=false;
inline constexpr bool CANDIDATE_ROUTE_EQUALS_ATTRIBUTION=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace FORENSICS_CIA_NINE
