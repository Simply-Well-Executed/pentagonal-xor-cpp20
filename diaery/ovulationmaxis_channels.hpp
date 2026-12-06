/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_DIAERY_OVULATIONMAXIS_CHANNELS_HPP
#define SWE_DIAERY_OVULATIONMAXIS_CHANNELS_HPP
#include "ovulationmaxis.hpp"

namespace swe::diaery::glonass_073::elastic {
namespace L = longitudinal;
namespace O = ovulationmaxis;
enum class EVIDENCE : unsigned char { UNKNOWN, MEASURED, DERIVED, SYMBOLIC };
enum class KIND : unsigned char { ELECTRICAL, FORCE };
struct CHANNEL {
    O::TIMED_OBSERVATION observation;
    EVIDENCE evidence;
};
struct GEOMETRY {
    CHANNEL electrical;
    CHANNEL force;
};
// No inferred material properties or displacement in this revision.
struct WITNESS {
    O::WITNESS electrical, force;
    EVIDENCE stiffness, modulus, displacement;
};
constexpr bool valid(const CHANNEL& c, KIND k) noexcept {
    const auto u = c.observation.measurement.unit;
    return c.evidence == EVIDENCE::MEASURED &&
        ((k == KIND::ELECTRICAL && u == L::UNIT::MICROVOLT) ||
         (k == KIND::FORCE && u == L::UNIT::NEWTON)) &&
        L::valid(c.observation.measurement) &&
        O::relative(c.observation).valid;
}
constexpr O::WITNESS compare_channel(const CHANNEL& a, const CHANNEL& b,
                                      KIND k) noexcept {
    if (!valid(a,k) || !valid(b,k))
        return {{0,0,false},{0,0,false},O::ORDER::HOLD,L::RESULT::HOLD};
    return O::compare(a.observation,b.observation);
}
// Independent outputs: no cohort fusion, cross-unit arithmetic or geometry inference.
constexpr WITNESS compare(const GEOMETRY& a,const GEOMETRY& b) noexcept {
    return {compare_channel(a.electrical,b.electrical,KIND::ELECTRICAL),
            compare_channel(a.force,b.force,KIND::FORCE),
            EVIDENCE::UNKNOWN,EVIDENCE::UNKNOWN,EVIDENCE::UNKNOWN};
}
constexpr bool synthetic_regression() noexcept {
    const O::CYCLE c{1,1,1,1,1000,10,O::ORIGIN::OBSERVED,true,true};
    const L::OBSERVATION m{100,2,0,10,1,1,1,1,1,1,L::UNIT::MICROVOLT,true,true};
    const CHANNEL e{{m,c,990,2,1,true},EVIDENCE::MEASURED};
    auto f = e;
    f.observation.measurement.unit = L::UNIT::NEWTON;
    f.observation.measurement.subject = 2;
    f.observation.cycle.subject = 2;
    f.observation.measurement.source = 2;
    const GEOMETRY a{e,f};
    auto b = a;
    b.electrical.observation.measurement.acquisition = 2;
    b.electrical.observation.measurement.value = 105;
    b.electrical.observation.acquisition_seconds = 1010;
    b.force.observation.measurement.acquisition = 2;
    b.force.observation.acquisition_seconds = 1010;
    const auto w = compare(a,b);
    if (w.electrical.measurement != L::RESULT::SEPARATED ||
        w.force.measurement != L::RESULT::OVERLAP ||
        w.modulus != EVIDENCE::UNKNOWN || w.stiffness != EVIDENCE::UNKNOWN ||
        w.displacement != EVIDENCE::UNKNOWN ||
        compare(b,a).electrical.order != O::ORDER::AFTER) return false;
    b.electrical.observation.measurement.unit = L::UNIT::NEWTON;
    if (compare(a,b).electrical.measurement != L::RESULT::HOLD ||
        compare(a,b).force.measurement != L::RESULT::OVERLAP) return false;
    b.electrical = a.electrical;
    b.electrical.evidence = EVIDENCE::SYMBOLIC;
    if (compare(a,b).electrical.measurement != L::RESULT::HOLD) return false;
    b.force.observation.measurement.bounds_known = false;
    if (compare(a,b).force.measurement != L::RESULT::HOLD) return false;
    const GEOMETRY unknown{};
    return compare(unknown,unknown).modulus == EVIDENCE::UNKNOWN &&
        compare(unknown,unknown).electrical.measurement == L::RESULT::HOLD &&
        compare(unknown,unknown).force.measurement == L::RESULT::HOLD;
}
static_assert(synthetic_regression());
}
#endif
