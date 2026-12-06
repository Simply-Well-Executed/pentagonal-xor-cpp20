// SPDX-License-Identifier: 0BSD
#pragma once
#include "GROUNDING.hpp"
#include "REEL_POLITIQUE.hpp"
namespace TOGETHERNESS {
// A new assessment is a linked record, not a replacement of its predecessor.
// IDs are caller-assigned evidence record identifiers, not proof of authenticity.
using ID=unsigned long long;
struct OBSERVATION {
    ID record{}, predecessor{}, evidence_reference{};
    TIMELINE::TIME present{};
    REASONABLE::AXES axes{};
};
struct RECEIPT {
    const OBSERVATION original, addition;
    const REASONABLE::STATUS original_status, addition_status;
    const bool linked;
    const REASONABLE::STATUS result;
};
constexpr RECEIPT APPEND(OBSERVATION original,OBSERVATION addition) noexcept {
    const auto before=GROUNDING::RESTORE(original.axes);
    const auto after=GROUNDING::RESTORE(addition.axes);
    const bool linked=COMMON_LAW::ALL(
        [&]() noexcept {return original.record!=0 && addition.record!=0;},
        [&]() noexcept {return original.record!=addition.record;},
        [&]() noexcept {return addition.predecessor==original.record;},
        [&]() noexcept {return original.evidence_reference!=0 && addition.evidence_reference!=0;},
        [&]() noexcept {return original.evidence_reference!=addition.evidence_reference;},
        [&]() noexcept {return original.axes.TIME_KNOWN && addition.axes.TIME_KNOWN;},
        [&]() noexcept {return addition.present>=original.present;});
    return {original,addition,before,after,linked,
        linked?after:REASONABLE::STATUS::HOLD};
}
// Domain adapter keeps both original and added political observations and
// their observation boundaries. It never reclassifies the original in place.
struct POLITICAL_OBSERVATION {
    ID record{}, predecessor{}, evidence_reference{};
    TIMELINE::TIME present{};
    REEL_POLITIQUE::EVIDENCE evidence{};
};
struct POLITICAL_RECEIPT {
    const POLITICAL_OBSERVATION original, addition;
    const REEL_POLITIQUE::ROUTE original_route, addition_route;
    const bool linked;
    const REEL_POLITIQUE::ROUTE result;
};
constexpr POLITICAL_RECEIPT APPEND(POLITICAL_OBSERVATION original,
    POLITICAL_OBSERVATION addition) noexcept {
    const auto before=REEL_POLITIQUE::NORP(original.evidence,original.present);
    const auto after=REEL_POLITIQUE::NORP(addition.evidence,addition.present);
    const bool linked=COMMON_LAW::ALL(
        [&]() noexcept {return original.record!=0 && addition.record!=0;},
        [&]() noexcept {return original.record!=addition.record;},
        [&]() noexcept {return addition.predecessor==original.record;},
        [&]() noexcept {return original.evidence_reference!=0 && addition.evidence_reference!=0;},
        [&]() noexcept {return original.evidence_reference!=addition.evidence_reference;},
        [&]() noexcept {return original.evidence.CLOCK_QUALIFIED && addition.evidence.CLOCK_QUALIFIED;},
        [&]() noexcept {return addition.present>=original.present;},
        [&]() noexcept {return original.evidence.chamber==addition.evidence.chamber;});
    return {original,addition,before,after,linked,
        linked?after:REEL_POLITIQUE::ROUTE::HOLD};
}
}
