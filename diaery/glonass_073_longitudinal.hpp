/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_DIAERY_GLONASS_073_LONGITUDINAL_HPP
#define SWE_DIAERY_GLONASS_073_LONGITUDINAL_HPP

namespace swe::diaery::glonass_073::longitudinal {
constexpr unsigned SYMBOLIC_CYCLE_DAYS = 23u;
constexpr long long LIMIT = 1000000000000LL;
enum class UNIT : unsigned char { UNKNOWN, MM, NEWTON, NEWTON_PER_MM, KPA, MICROVOLT };
enum class RESULT : unsigned char { HOLD, OVERLAP, SEPARATED };
struct OBSERVATION {
    long long value, measurement_bound, registration_bound;
    unsigned long long denominator;
    unsigned subject, protocol, landmark, acquisition, frame, source;
    UNIT unit;
    bool bounds_known, independently_reviewed;
};
constexpr bool valid(const OBSERVATION& a) noexcept {
    return a.value >= -LIMIT && a.value <= LIMIT &&
        a.measurement_bound >= 0 && a.measurement_bound <= LIMIT &&
        a.registration_bound >= 0 && a.registration_bound <= LIMIT &&
        a.denominator > 0 && a.denominator <= static_cast<unsigned long long>(LIMIT) &&
        a.subject && a.protocol && a.landmark && a.acquisition && a.frame && a.source &&
        a.unit > UNIT::UNKNOWN && a.unit <= UNIT::MICROVOLT &&
        a.bounds_known && a.independently_reviewed &&
        (a.unit == UNIT::MM || a.registration_bound == 0);
}
// Same scale and unit only. Bounds are supplied absolute error bounds,
// not standard deviations. No arithmetic exceeds 6*LIMIT.
constexpr RESULT compare(const OBSERVATION& a, const OBSERVATION& b) noexcept {
    if (!valid(a) || !valid(b) || a.subject != b.subject ||
        a.protocol != b.protocol || a.landmark != b.landmark ||
        a.frame != b.frame || a.acquisition == b.acquisition ||
        a.unit != b.unit || a.denominator != b.denominator)
        return RESULT::HOLD;
    const auto x = a.measurement_bound + a.registration_bound;
    const auto y = b.measurement_bound + b.registration_bound;
    return (a.value + x < b.value - y || b.value + y < a.value - x)
        ? RESULT::SEPARATED : RESULT::OVERLAP;
}
constexpr bool synthetic_regression() noexcept {
    const OBSERVATION a{100, 2, 1, 10, 1, 1, 1, 1, 1, 1, UNIT::MM, true, true};
    auto b = a;
    b.acquisition = 2;
    b.value = 106;
    if (compare(a,b) != RESULT::OVERLAP) return false;
    b.value = 107;
    if (compare(a,b) != RESULT::SEPARATED ||
        compare(b,a) != RESULT::SEPARATED) return false;
    b.subject = 2;
    if (compare(a,b) != RESULT::HOLD) return false;
    b.subject = 1;
    b.measurement_bound = -1;
    if (compare(a,b) != RESULT::HOLD) return false;
    b.measurement_bound = 2;
    b.denominator = 0;
    if (compare(a,b) != RESULT::HOLD) return false;
    b.denominator = 10;
    b.bounds_known = false;
    return compare(a,b) == RESULT::HOLD &&
        compare(a,a) == RESULT::HOLD;
}
static_assert(synthetic_regression());
}
#endif
