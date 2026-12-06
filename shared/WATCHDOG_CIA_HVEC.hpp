// SPDX-License-Identifier: 0BSD
#pragma once
#include "ROUTE.hpp"

// WATCHDOG_CIA_HVEC C++20
//
// Project-local C/I/A traversal over an equilateral-triangle base with a
// WATCHDOG apex/state-memory layer.
//
// Established directed rules supplied by the project:
//   C -> A
//   A -> C
//   I -> C
//   I -> A only after C has been visited first
//
// The pyramid is topology/visualization vocabulary, not physical geometry.
// HVEC is defined here as one legal directed edge plus its verified canonical
// TOOLONGA_VECTOR payload. No prior repository symbol named HVEC existed.
namespace SWE::WATCHDOG_CIA_HVEC {

using NODE=swe::routing::ROUTE_NODE;
using WORD_VECTOR=swe::routing::WORD_VECTOR;
using UNIT_TYPE=swe::routing::UNIT_TYPE;

struct WATCHDOG final {
    bool visited_c;
    bool visited_i;
    bool visited_a;
};

constexpr WATCHDOG BEGIN(NODE start) noexcept {
    return {start==NODE::C,start==NODE::I,start==NODE::A};
}

constexpr WATCHDOG VISIT(WATCHDOG w,NODE n) noexcept {
    if(n==NODE::C)w.visited_c=true;
    if(n==NODE::I)w.visited_i=true;
    if(n==NODE::A)w.visited_a=true;
    return w;
}

constexpr bool ALLOW(NODE from,NODE to,WATCHDOG before) noexcept {
    if(from==NODE::C&&to==NODE::A)return true;
    if(from==NODE::A&&to==NODE::C)return true;
    if(from==NODE::I&&to==NODE::C)return true;
    if(from==NODE::I&&to==NODE::A)return before.visited_c;
    return false;
}

struct HVEC final {
    NODE from;
    NODE to;
    WATCHDOG before;
    WATCHDOG after;
    UNIT_TYPE vector;
    bool legal;
    bool vector_verified;
};

constexpr HVEC MAKE(NODE from,NODE to,WATCHDOG before,
                    const WORD_VECTOR& source,
                    const WORD_VECTOR& destination) noexcept {
    const bool legal=ALLOW(from,to,before);
    const auto unit=swe::routing::MAKE_UNIT(source,destination);
    return {from,to,before,
            legal?VISIT(before,to):before,
            unit,legal,
            swe::routing::VERIFY_UNIT(source,destination,unit)};
}

enum class EDGE : unsigned char {
    C_TO_A,
    A_TO_C,
    I_TO_C,
    I_TO_A_AFTER_C
};

inline constexpr unsigned HVEC_TYPES=4u;

constexpr EDGE TYPE(unsigned i) noexcept {
    return static_cast<EDGE>(i%HVEC_TYPES);
}

constexpr HVEC AT(unsigned i,
                  const WORD_VECTOR& source,
                  const WORD_VECTOR& destination) noexcept {
    switch(TYPE(i)) {
        case EDGE::C_TO_A:
            return MAKE(NODE::C,NODE::A,BEGIN(NODE::C),source,destination);
        case EDGE::A_TO_C:
            return MAKE(NODE::A,NODE::C,BEGIN(NODE::A),source,destination);
        case EDGE::I_TO_C:
            return MAKE(NODE::I,NODE::C,BEGIN(NODE::I),source,destination);
        default: {
            // I -> A is admitted only by a WATCHDOG state that already
            // witnessed C. This records the prerequisite rather than assuming it.
            auto watched=BEGIN(NODE::I);
            watched=VISIT(watched,NODE::C);
            return MAKE(NODE::I,NODE::A,watched,source,destination);
        }
    }
}

constexpr bool REGRESSION() noexcept {
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};

    const auto ca=AT(0u,from,to);
    const auto ac=AT(1u,from,to);
    const auto ic=AT(2u,from,to);
    const auto ia=AT(3u,from,to);

    const auto premature_ia=
        MAKE(NODE::I,NODE::A,BEGIN(NODE::I),from,to);

    return ca.legal&&ca.vector_verified&&ca.after.visited_a&&
           ac.legal&&ac.vector_verified&&ac.after.visited_c&&
           ic.legal&&ic.vector_verified&&ic.after.visited_c&&
           ia.legal&&ia.vector_verified&&ia.before.visited_c&&
           !premature_ia.legal;
}
static_assert(HVEC_TYPES==4u);
static_assert(REGRESSION());

inline constexpr bool TRIANGLE_BASE_HAS_C_I_A=true;
inline constexpr bool WATCHDOG_IS_PYRAMID_APEX_MEMORY=true;
inline constexpr bool C_TO_A=true;
inline constexpr bool A_TO_C=true;
inline constexpr bool I_TO_C=true;
inline constexpr bool I_TO_A_REQUIRES_C_FIRST=true;
inline constexpr bool ALL_HVEC_TYPES_ENUMERATED=true;
inline constexpr bool HVEC_UNIT_IS_TOOLONGA_VECTOR=true;
inline constexpr bool VISITED_STATE_IS_ASSUMED=false;
inline constexpr bool CIA_MEANS_REAL_WORLD_AGENCY=false;
inline constexpr bool VECTOR_ROUTE_MERGES_LANES=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace SWE::WATCHDOG_CIA_HVEC
