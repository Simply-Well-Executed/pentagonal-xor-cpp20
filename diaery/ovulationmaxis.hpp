/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_DIAERY_OVULATIONMAXIS_HPP
#define SWE_DIAERY_OVULATIONMAXIS_HPP
#include "glonass_073_longitudinal.hpp"

namespace swe::diaery::glonass_073::ovulationmaxis {
namespace L = longitudinal;
constexpr unsigned SYMBOLIC_CYCLE_DAYS = L::SYMBOLIC_CYCLE_DAYS;
enum class ORIGIN : unsigned char { UNKNOWN, SYMBOLIC, ESTIMATED, OBSERVED };
enum class ORDER : unsigned char { HOLD, OVERLAP, BEFORE, AFTER };
struct CYCLE {
    unsigned subject, cycle, source, protocol;
    long long origin_seconds, origin_bound_seconds;
    ORIGIN origin;
    bool bounds_known, reviewed;
};
struct TIMED_OBSERVATION {
    L::OBSERVATION measurement;
    CYCLE cycle;
    long long acquisition_seconds, acquisition_bound_seconds;
    unsigned timing_source;
    bool timing_bounds_known;
};
struct TIME_INTERVAL {
    long long lower, upper;
    bool valid;
};
struct WITNESS {
    TIME_INTERVAL first, second;
    ORDER order;
    L::RESULT measurement;
};
// Bounded integer seconds on one documented common time axis.
// The symbolic 23-day interval is never used to assign observed phase.
constexpr bool bounded(long long x) noexcept {
    return x >= -L::LIMIT && x <= L::LIMIT;
}
constexpr bool bound(long long x) noexcept {
    return x >= 0 && x <= L::LIMIT;
}
constexpr TIME_INTERVAL relative(const TIMED_OBSERVATION& a) noexcept {
    const auto& c = a.cycle;
    if (!c.subject || !c.cycle || !c.source || !c.protocol ||
        c.subject != a.measurement.subject || !a.timing_source ||
        !c.bounds_known || !c.reviewed || !a.timing_bounds_known ||
        (c.origin != ORIGIN::ESTIMATED && c.origin != ORIGIN::OBSERVED) ||
        !bounded(c.origin_seconds) || !bounded(a.acquisition_seconds) ||
        !bound(c.origin_bound_seconds) || !bound(a.acquisition_bound_seconds))
        return {0,0,false};
    const auto t = a.acquisition_seconds - c.origin_seconds;
    const auto e = c.origin_bound_seconds + a.acquisition_bound_seconds;
    return {t-e,t+e,true};
}
constexpr WITNESS compare(const TIMED_OBSERVATION& a,
                          const TIMED_OBSERVATION& b) noexcept {
    const auto x = relative(a), y = relative(b);
    const auto& c = a.cycle;
    const auto& d = b.cycle;
    if (!x.valid || !y.valid || c.subject != d.subject ||
        c.cycle != d.cycle || c.source != d.source ||
        c.protocol != d.protocol || c.origin != d.origin ||
        c.origin_seconds != d.origin_seconds ||
        c.origin_bound_seconds != d.origin_bound_seconds)
        return {x,y,ORDER::HOLD,L::RESULT::HOLD};
    const auto m = L::compare(a.measurement,b.measurement);
    if (m == L::RESULT::HOLD)
        return {x,y,ORDER::HOLD,m};
    // Shared origin cancels for chronology within the same cycle.
    const auto al = a.acquisition_seconds-a.acquisition_bound_seconds;
    const auto ah = a.acquisition_seconds+a.acquisition_bound_seconds;
    const auto bl = b.acquisition_seconds-b.acquisition_bound_seconds;
    const auto bh = b.acquisition_seconds+b.acquisition_bound_seconds;
    return {x,y,ah < bl ? ORDER::BEFORE : bh < al ? ORDER::AFTER :
        ORDER::OVERLAP,m};
}
constexpr bool synthetic_regression() noexcept {
    const L::OBSERVATION m{100,2,1,10,1,1,1,1,1,1,L::UNIT::MM,true,true};
    const CYCLE c{1,1,1,1,1000,10,ORIGIN::OBSERVED,true,true};
    const TIMED_OBSERVATION a{m,c,990,2,1,true};
    auto b = a;
    b.measurement.acquisition = 2;
    b.measurement.value = 107;
    b.acquisition_seconds = 1010;
    const auto w = compare(a,b);
    if (!w.first.valid || w.first.lower != -22 || w.first.upper != 2 ||
        w.order != ORDER::BEFORE || w.measurement != L::RESULT::SEPARATED ||
        compare(b,a).order != ORDER::AFTER) return false;
    b.acquisition_seconds = 994;
    if (compare(a,b).order != ORDER::OVERLAP) return false;
    b.cycle.origin = ORIGIN::SYMBOLIC;
    if (compare(a,b).order != ORDER::HOLD) return false;
    b.cycle = c;
    b.cycle.cycle = 2;
    if (compare(a,b).measurement != L::RESULT::HOLD) return false;
    b.cycle = c;
    b.timing_bounds_known = false;
    if (compare(a,b).order != ORDER::HOLD) return false;
    b.timing_bounds_known = true;
    b.measurement.subject = 2;
    return compare(a,b).order == ORDER::HOLD;
}
static_assert(synthetic_regression());
}
#endif
