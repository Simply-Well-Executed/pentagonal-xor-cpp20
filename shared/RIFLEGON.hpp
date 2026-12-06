// SPDX-License-Identifier: 0BSD
#pragma once
#include "RIFLING.hpp"
#include "PRIMES.hpp"

// RIFLEGON C++20
//
// Complete finite structural superstate of the current symbolic RIFLING model.
// Project-local ACOG names the complete set of 32 canonical reformations.
// This project meaning is deliberately separate from the real-world optical
// sight acronym ACOG and introduces no sighting/aiming behavior.
//
// Axes:
//   2 CYCLE policies
// x 4 RIFLING states
// x 2 left-slot occupancy states
// x 2 opaque right-suffix tokens
// = 32 canonical structural reformations == ACOG.
//
// No finite enumeration here proves or disproves P=NP.
namespace SWE::PHYSICS_LAB::RIFLEGON {

enum class COMPLEXITY_RESULT : unsigned char {
    UNDETERMINED,
    PROVED_EQUAL,
    PROVED_NOT_EQUAL
};

inline constexpr unsigned CYCLES=2u;
inline constexpr unsigned STATES=4u;
inline constexpr unsigned SLOT_STATES=2u;
inline constexpr unsigned SUFFIX_TOKENS=2u;
inline constexpr unsigned SUPERSTATE_SIZE=
    CYCLES*STATES*SLOT_STATES*SUFFIX_TOKENS;

struct FORMATION final {
    unsigned ordinal;
    RIFLING::CYCLE cycle;
    RIFLING::STATE state;
    bool left_slot_filled;
    SANITY_CHECKING::TOKEN right_suffix;
};

constexpr FORMATION UNFOLD(unsigned ordinal) noexcept {
    const unsigned suffix=ordinal%SUFFIX_TOKENS;
    ordinal/=SUFFIX_TOKENS;
    const unsigned slot=ordinal%SLOT_STATES;
    ordinal/=SLOT_STATES;
    const unsigned state=ordinal%STATES;
    ordinal/=STATES;
    const unsigned cycle=ordinal%CYCLES;
    return {
        (cycle*STATES*SLOT_STATES*SUFFIX_TOKENS)+
        (state*SLOT_STATES*SUFFIX_TOKENS)+
        (slot*SUFFIX_TOKENS)+suffix,
        cycle==0u?RIFLING::CYCLE::MANUAL:RIFLING::CYCLE::SELF_RESETTING,
        static_cast<RIFLING::STATE>(state),
        slot!=0u,
        suffix==0u?SANITY_CHECKING::TOKEN::P:SANITY_CHECKING::TOKEN::NP
    };
}

constexpr unsigned FOLD(FORMATION x) noexcept {
    const unsigned cycle=x.cycle==RIFLING::CYCLE::MANUAL?0u:1u;
    const unsigned state=static_cast<unsigned>(x.state);
    const unsigned slot=x.left_slot_filled?1u:0u;
    const unsigned suffix=x.right_suffix==SANITY_CHECKING::TOKEN::P?0u:1u;
    return (((cycle*STATES)+state)*SLOT_STATES+slot)*SUFFIX_TOKENS+suffix;
}

constexpr bool STRUCTURALLY_VALID(FORMATION x) noexcept {
    if(x.ordinal>=SUPERSTATE_SIZE||FOLD(x)!=x.ordinal)return false;
    if(!x.left_slot_filled)return false;
    if(x.right_suffix!=SANITY_CHECKING::TOKEN::NP)return false;
    return true;
}

constexpr bool IS_RIFLEGON(FORMATION x) noexcept {
    return STRUCTURALLY_VALID(x);
}

constexpr COMPLEXITY_RESULT P_EQUALS_NP(FORMATION) noexcept {
    return COMPLEXITY_RESULT::UNDETERMINED;
}

// ACOG is the complete 32-card superstate deck, not only the subset that
// satisfies IS_RIFLEGON(). Every reformation remains addressable by ordinal.
struct ACOG final {
    static constexpr unsigned SIZE=SUPERSTATE_SIZE;
    static constexpr FORMATION AT(unsigned ordinal) noexcept {
        return UNFOLD(ordinal);
    }
    static constexpr bool CONTAINS(FORMATION x) noexcept {
        return x.ordinal<SIZE&&FOLD(x)==x.ordinal;
    }
};

struct AUDIT final {
    unsigned enumerated;
    unsigned riflegons;
    unsigned holds;
    unsigned p_np_proofs;
    bool complete;
};

constexpr AUDIT EXPLORE_ALL() noexcept {
    AUDIT out{};
    out.complete=true;
    for(unsigned i=0u;i<ACOG::SIZE;++i) {
        const auto x=ACOG::AT(i);
        ++out.enumerated;
        if(!ACOG::CONTAINS(x)){out.complete=false;break;}
        if(IS_RIFLEGON(x))++out.riflegons;
        else ++out.holds;
        if(P_EQUALS_NP(x)!=COMPLEXITY_RESULT::UNDETERMINED)
            ++out.p_np_proofs;
    }
    return out;
}

constexpr auto SUPERSTATE_AUDIT=EXPLORE_ALL();
static_assert(ACOG::SIZE==32u);
static_assert(ACOG::AT(0u).ordinal==0u);
static_assert(ACOG::AT(31u).ordinal==31u);
static_assert(ACOG::CONTAINS(ACOG::AT(0u)));
static_assert(ACOG::CONTAINS(ACOG::AT(31u)));
static_assert(SUPERSTATE_AUDIT.complete);
static_assert(SUPERSTATE_AUDIT.enumerated==ACOG::SIZE);
static_assert(SUPERSTATE_AUDIT.riflegons==8u);
static_assert(SUPERSTATE_AUDIT.holds==24u);
static_assert(SUPERSTATE_AUDIT.p_np_proofs==0u);

inline constexpr bool ALL_STRUCTURAL_REFORMATIONS_ENUMERATED=true;
inline constexpr bool ALL_32_REFORMATIONS_ARE_ACOG=true;
inline constexpr bool ACOG_IS_COMPLETE_RIFLEGON_SUPERSTATE=true;
inline constexpr bool ACOG_IS_REAL_WORLD_OPTIC_MODEL=false;
inline constexpr bool RIFLEGON_IS_PROJECT_LOCAL=true;
inline constexpr bool RIFLEGON_IS_ORDINARY_PRIME=false;
inline constexpr bool RIFLEGON_EQUALS_PRIMAGON=false;
inline constexpr bool TOOLONGA_PAYLOAD_VALUES_ENUMERATED=false;
inline constexpr bool FINITE_SUPERSTATE_PROVES_P_EQUALS_NP=false;
inline constexpr bool FINITE_SUPERSTATE_PROVES_P_NOT_EQUALS_NP=false;
inline constexpr bool P_VS_NP_REMAINS_UNDETERMINED=true;
inline constexpr bool ENUMERATES_REAL_BALLISTIC_ROUNDS=false;
inline constexpr bool CLASSIFIES_BULLET_RADIUS=false;
inline constexpr bool PROVIDES_AMMUNITION_DESIGN=false;
inline constexpr bool PROVIDES_WEAPON_OPERATION_INSTRUCTIONS=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::PHYSICS_LAB::RIFLEGON
