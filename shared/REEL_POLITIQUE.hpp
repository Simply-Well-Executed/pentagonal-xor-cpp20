// SPDX-License-Identifier: 0BSD
#pragma once
#include "REASONABLE.hpp"
namespace REEL_POLITIQUE {
enum class CHAMBER : unsigned char { UNKNOWN,HOUSE,SENATE };
enum class CLAIM : unsigned char {
    OBSERVATION, ATTRIBUTED_STATEMENT, RECORDED_SCHEDULE,
    CONDITIONAL_SCENARIO, PRIVATE_INTENTION, CERTAIN_FUTURE
};
enum class ROUTE : unsigned char { VALID,HOLD,DEADHOLE };
inline constexpr char CARRIAGE_RETURN_BANG[]="\r!";
// EVENT is the time of the asserted fact, not the target of a recorded schedule.
// No output of raw CR to a terminal; original evidence remains in custody.
struct QuadPi {
    bool VOTING{}, PROCEDURE{}, SPONSORSHIP{}, LEADERSHIP{};
};
struct EVIDENCE {
    CHAMBER chamber=CHAMBER::UNKNOWN;
    CLAIM claim=CLAIM::OBSERVATION;
    TIMELINE::TIME EVENT{};
    bool EVIDENCE_PRESENT{}, PROVENANCE{}, CLOCK_QUALIFIED{}, EVENT_TIME_KNOWN{};
};
constexpr ROUTE NORP(EVIDENCE e,TIMELINE::TIME present) noexcept {
    const bool logical_violation=e.claim==CLAIM::PRIVATE_INTENTION ||
        e.claim==CLAIM::CERTAIN_FUTURE || e.claim==CLAIM::CONDITIONAL_SCENARIO;
    const bool logical_known=logical_violation || e.claim==CLAIM::OBSERVATION ||
        e.claim==CLAIM::ATTRIBUTED_STATEMENT || e.claim==CLAIM::RECORDED_SCHEDULE;
    const bool time_known=e.CLOCK_QUALIFIED && e.EVENT_TIME_KNOWN;
    const auto status=REASONABLE::FOLD_4D({
        e.EVIDENCE_PRESENT && (e.chamber==CHAMBER::HOUSE || e.chamber==CHAMBER::SENATE),
        e.PROVENANCE,!logical_violation,!TIMELINE::BOOLEANS(e.EVENT,present),
        time_known,logical_known});
    return status==REASONABLE::STATUS::PSYCHOTIC ? ROUTE::DEADHOLE :
        status==REASONABLE::STATUS::VALID ? ROUTE::VALID : ROUTE::HOLD;
}
// VALID means admissible supplied evidence, not independently proven truth.
}
