// SPDX-License-Identifier: 0BSD
#pragma once
#include "toolong_q62_core.hpp"
#include "precision_rounding_policy_001.hpp"

// PIHAODA C++20
//
// Project-wide Pi authority adapter.
//
// Canonical source stays swe::toolong_q62::pi. PIHAODA does not invent a new
// Pi literal and does not claim finite 64-bit arithmetic makes irrational Pi
// exact. Static assertions are METHOD ACTORS: compile-time witnesses that the
// declared source, exact limb arithmetic, head/tail reconstruction, rounding
// policy, and expected representation remain mutually consistent.
namespace swe::pihaoda {

using u64=unsigned long long;
using namespace precision_rounding_policy_001;

inline constexpr u64 SOURCE_Q62=toolong_q62::pi.source_word;
inline constexpr u64 SCALE_17=toolong_q62::multiplier;
inline constexpr u64 EXPECTED_17=toolong_q62::pi.expected_integer;

struct WITNESS final {
    u64 source_q62;
    Product128 exact_numerator;
    u64 lower_neighbor;
    u64 remainder;
    u64 rounded;
    bool exactly_half;
    bool valid;
};

[[nodiscard]] constexpr WITNESS ACT() noexcept {
    const auto r=round_first_nearest_odd(SOURCE_Q62,SCALE_17);
    return {SOURCE_Q62,r.exact_numerator,r.lower_neighbor,r.remainder,
            r.rounded,r.exactly_half,r.valid};
}

inline constexpr WITNESS PI=ACT();

// Existing Q62 record is truncation/floor of the exact scaled rational.
// PIHAODA additionally exposes the repository's mandatory one-time nearest,
// ties-to-odd rendering. They are intentionally distinct witnesses.
static_assert(sizeof(u64)==8u);
static_assert(SOURCE_Q62==14488038916154245685ULL);
static_assert(EXPECTED_17==314159265358979323ULL);
static_assert(toolong_q62::multiply_shift62(SOURCE_Q62)==EXPECTED_17);
static_assert(PI.valid);
static_assert(PI.lower_neighbor==EXPECTED_17);
static_assert(PI.remainder<Q62_DENOMINATOR);
static_assert(PI.rounded==314159265358979324ULL);
static_assert(!PI.exactly_half);

// Policy boundary.
inline constexpr bool STATIC_ASSERTS_ARE_METHOD_ACTORS=true;
inline constexpr bool CANONICAL_PI_SOURCE_IS_Q62=true;
inline constexpr bool EXACT_PRODUCT_RETAINS_128_BITS_USING_64_BIT_LIMBS=true;
inline constexpr bool ROUND_ONCE_NEAREST_TIES_TO_ODD=true;
inline constexpr bool TRUNCATED_SOURCE_WITNESS_IS_PRESERVED=true;
inline constexpr bool ROUNDED_VIEW_REPLACES_SOURCE_RECORD=false;
inline constexpr bool FINITE_64_BIT_PI_IS_EXACT=false;
inline constexpr bool PROCESSOR_WIDTH_ALONE_DETERMINES_BEST_PI=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace swe::pihaoda
