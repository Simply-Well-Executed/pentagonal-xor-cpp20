// SPDX-License-Identifier: 0BSD
#pragma once
#include "RIFLING.hpp"
#include "PRIMES.hpp"

// RIFLEGON C++20
//
// Complete finite structural superstate of the current symbolic RIFLING model.
// This is project-local terminology analogous in separation, not definition,
// to PROJECT_PRIMAGON. It does NOT redefine ordinary mathematical primality.
//
// Axes:
//   2 CYCLE policies
// x 4 RIFLING states
// x 2 left-slot occupancy states
// x 2 opaque right-suffix tokens
// = 32 canonical structural reformations.
//
// TOOLONGA_VECTOR numeric payloads are deliberately not enumerated here: their
// value domain is much larger and is provenance-bearing data, not topology.
//
// No finite enumeration here proves or disproves P=NP. P and NP remain opaque
// project tokens and the complexity-theory question is UNDETERMINED.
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
    CYCLES*STATES*SLOT_STATES*SUFFIX_TOKENS; // 32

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
    if(x.ordinal>=SUPERSTATE_SIZE)return false;
    if(FOLD(x)!=x.ordinal)return false;
    // Current SANITY_CHECKING FIRE structure requires the left slot to have
    // received {P}. Empty-slot formations remain enumerable evidence but HOLD.
    if(!x.left_slot_filled)return false;
    // Current established FIRE expression preserves the {}NP suffix.
    if(x.right_suffix!=SANITY_CHECKING::TOKEN::NP)return false;
    return true;
}

// Project-local RIFLEGON predicate: a formation belongs to the complete
// superstate and satisfies the current symbolic RIFLING brace contract.
// This is not integer primality and not a statement about ammunition.
constexpr bool IS_RIFLEGON(FORMATION x) noexcept {
    return STRUCTURALLY_VALID(x);
}

constexpr COMPLEXITY_RESULT P_EQUALS_NP(FORMATION) noexcept {
    return COMPLEXITY_RESULT::UNDETERMINED;
}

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
    for(unsigned i=0u;i<SUPERSTATE_SIZE;++i) {
        const auto x=UNFOLD(i);
        ++out.enumerated;
        if(FOLD(x)!=i){out.complete=false;break;}
        if(IS_RIFLEGON(x))++out.riflegons;
        else ++out.holds;
        if(P_EQUALS_NP(x)!=COMPLEXITY_RESULT::UNDETERMINED)
            ++out.p_np_proofs;
    }
    return out;
}

constexpr auto SUPERSTATE_AUDIT=EXPLORE_ALL();
static_assert(SUPERSTATE_SIZE==32u);
static_assert(UNFOLD(0u).ordinal==0u);
static_assert(UNFOLD(31u).ordinal==31u);
static_assert(FOLD(UNFOLD(0u))==0u);
static_assert(FOLD(UNFOLD(31u))==31u);
static_assert(SUPERSTATE_AUDIT.complete);
static_assert(SUPERSTATE_AUDIT.enumerated==SUPERSTATE_SIZE);
static_assert(SUPERSTATE_AUDIT.riflegons==8u);
static_assert(SUPERSTATE_AUDIT.holds==24u);
static_assert(SUPERSTATE_AUDIT.p_np_proofs==0u);

inline constexpr bool ALL_STRUCTURAL_REFORMATIONS_ENUMERATED=true;
inline constexpr bool RIFLEGON_IS_PROJECT_LOCAL=true;
inline constexpr bool RIFLEGON_IS_ORDINARY_PRIME=false;
inline constexpr bool RIFLEGON_EQUALS_PRIMAGON=false;
inline constexpr bool TOOLONGA_PAYLOAD_VALUES_ENUMERATED=false;
inline constexpr bool FINITE_SUPERSTATE_PROVES_P_EQUALS_NP=false;
inline constexpr bool FINITE_SUPERSTATE_PROVES_P_NOT_EQUALS_NP=false;
inline constexpr bool P_VS_NP_REMAINS_UNDETERMINED=true;

// Safety and epistemic boundaries: RIFLEGON classifies symbolic formations,
// not real ammunition/calibers/projectiles or viable firearm dimensions.
inline constexpr bool ENUMERATES_REAL_BALLISTIC_ROUNDS=false;
inline constexpr bool CLASSIFIES_BULLET_RADIUS=false;
inline constexpr bool PROVIDES_AMMUNITION_DESIGN=false;
inline constexpr bool PROVIDES_WEAPON_OPERATION_INSTRUCTIONS=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::PHYSICS_LAB::RIFLEGON
