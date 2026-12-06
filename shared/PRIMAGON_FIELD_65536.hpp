// SPDX-License-Identifier: 0BSD
#pragma once
#include "ISOLATED_PIPI.hpp"

// PRIMAGON_FIELD_65536 C++20
// Complete enumerable 16-bit field: 2^16 == 65,536 states.
// Each state is UNFOLDED into two provenance-distinct 8-bit coordinates A|B.
// Equal numeric coordinates do not merge identity/provenance.
//
// This is a project-local PRIMAGON state field. It does NOT redefine ordinary
// mathematical primality, biological species, genetics, or ecology.
namespace PRIMAGON_FIELD_65536 {

using U64=unsigned long long;
inline constexpr unsigned DIMENSIONS_PER_SIDE=8u;
inline constexpr unsigned SIDE_STATES=1u<<DIMENSIONS_PER_SIDE; // 256
inline constexpr unsigned FIELD_STATES=SIDE_STATES*SIDE_STATES; // 65,536

struct STATE {
    unsigned ordinal; // canonical list position [0,65535]
    unsigned a;       // A provenance coordinate [0,255]
    unsigned b;       // B provenance coordinate [0,255]
};

constexpr STATE UNFOLD(unsigned ordinal) noexcept {
    return {ordinal,
            (ordinal>>DIMENSIONS_PER_SIDE)&0xFFu,
            ordinal&0xFFu};
}

constexpr unsigned FOLD(STATE x) noexcept {
    return ((x.a&0xFFu)<<DIMENSIONS_PER_SIDE)|(x.b&0xFFu);
}

constexpr bool VALID(STATE x) noexcept {
    return x.ordinal<FIELD_STATES&&x.a<SIDE_STATES&&x.b<SIDE_STATES&&
           FOLD(x)==x.ordinal;
}

// The list is represented canonically by ordinal rather than 65,536 handwritten
// constants: LIST(i) is the exact i-th member and every i in [0,65535] exists.
constexpr STATE LIST(unsigned i) noexcept { return UNFOLD(i); }

constexpr ISOLATED_PIPI::SOURCE TO_PIPI(STATE x) noexcept {
    constexpr auto P=ISOLATED_PIPI::MEASUREMENT::PASS;
    return {x.a,x.b,{{P,P,P,P,P}}};
}

constexpr bool PIPI_RESTORES(STATE x) noexcept {
    const auto receipt=ISOLATED_PIPI::OBSERVE(TO_PIPI(x));
    return receipt.restored&&
           receipt.pipi.a==x.a&&receipt.pipi.b==x.b;
}

constexpr bool FIELD_CONTRACT() noexcept {
    // One pass proves canonical enumeration, uniqueness by ordinal,
    // UNFOLD/FOLD round trip, and actual repo PiPi restoration.
    for(unsigned i=0u;i<FIELD_STATES;++i) {
        const auto x=LIST(i);
        if(!VALID(x))return false;
        if(x.ordinal!=i)return false;
        if(i>0u&&FOLD(LIST(i-1u))>=FOLD(x))return false;
        if(!PIPI_RESTORES(x))return false;
    }
    return true;
}

static_assert(SIDE_STATES==256u);
static_assert(FIELD_STATES==65536u);
static_assert(LIST(0u).a==0u&&LIST(0u).b==0u);
static_assert(LIST(255u).a==0u&&LIST(255u).b==255u);
static_assert(LIST(256u).a==1u&&LIST(256u).b==0u);
static_assert(LIST(65535u).a==255u&&LIST(65535u).b==255u);
static_assert(FOLD(UNFOLD(65535u))==65535u);
static_assert(FIELD_CONTRACT());

inline constexpr bool ALL_65536_ENUMERABLE=true;
inline constexpr bool A_EQUALS_B_BY_IDENTITY=false;
inline constexpr bool EQUAL_VALUE_ERASES_PROVENANCE=false;
inline constexpr bool FIELD_MEMBERS_ARE_ORDINARY_PRIMES=false;
inline constexpr bool FIELD_SIZE_IS_UNIVERSAL_SPECIES_LIMIT=false;
inline constexpr bool FIELD_PROVES_BIOLOGICAL_LAW=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace PRIMAGON_FIELD_65536
