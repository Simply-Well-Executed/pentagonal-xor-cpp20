// SPDX-License-Identifier: 0BSD
#pragma once
#include "sdlc.hpp"
namespace SWE::SDLC_LAB {
struct COTS final {
    unsigned baseline_id;
    bool provenance, rights_reviewed, baseline_verified;
    constexpr bool ready() const noexcept {
        return baseline_id != 0 && provenance && rights_reviewed && baseline_verified;
    }
};
struct PROPER final {
    COTS baseline;
    unsigned requirement_id;
    bool specification, bounded_change, compatibility, regression, customer_acceptance;
    BEST_EFFORT effort;
    constexpr bool candidate() const noexcept {
        return baseline.ready() && requirement_id != 0 && specification &&
            bounded_change && compatibility && regression && customer_acceptance &&
            effort.release_candidate();
    }
};
struct GOTEMZ final {
    struct Input final { unsigned channel, level, maximum; };
    using Output = RETURNED;
    static constexpr Output MODEL(Input x) noexcept {
        return RADIO::CAST(x.channel,x.level,x.maximum);
    }
    template<class Executor>
    static constexpr bool VERIFY(Input x, Executor execute) noexcept {
        const auto expected=MODEL(x);
        if (!expected.VALID()) return false;
        const auto observed=execute(x);
        return observed.VALID() && observed.NUMERATOR==expected.NUMERATOR &&
            observed.DENOMINATOR==expected.DENOMINATOR;
    }
};
struct PYRAMID_EYE final {
    bool baseline, requirements, model, execution, independent_review;
    constexpr unsigned missing() const noexcept {
        return unsigned(!baseline) | (unsigned(!requirements)<<1) |
            (unsigned(!model)<<2) | (unsigned(!execution)<<3) |
            (unsigned(!independent_review)<<4);
    }
};
static_assert(!PROPER{}.candidate());
static_assert(PYRAMID_EYE{}.missing()==31);
static_assert(GOTEMZ::MODEL({255,3,5}).NUMERATOR==765);
static_assert(GOTEMZ::VERIFY({255,3,5},GOTEMZ::MODEL));
static_assert(!GOTEMZ::VERIFY({255,3,0},GOTEMZ::MODEL));
}
