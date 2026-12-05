// SPDX-License-Identifier: 0BSD
#pragma once
#include "THIRD.hpp"

namespace swe::discovery_learning {
enum class STAGE : unsigned char {
    CURIOSITY, PRACTICUM, DISCOVERY, ABSTRACTION,
    TRANSFER, IMPLEMENTATION, VALIDATION, CONTINUITY
};
enum class RESULT : unsigned char { UNKNOWN, PASS, FAIL };
enum class DECISION : unsigned char { HOLD, ADVANCE, COMPLETE, STOP };
using U64 = proportion::U64;
inline constexpr unsigned COUNT = 8;
struct WITNESS final {
    STAGE stage;
    U64 evidence_id;
    RESULT result;
};
struct RUN final {
    U64 run_id;
    U64 predecessor_id; // zero for a first run; preserve earlier records externally
    unsigned count;
    WITNESS evidence[COUNT];
    bool stopped;
};
[[nodiscard]] constexpr DECISION REVIEW(const RUN& r) noexcept {
    if (r.stopped) return DECISION::STOP;
    if (!r.run_id || r.run_id == r.predecessor_id || r.count > COUNT)
        return DECISION::HOLD;
    for (unsigned i=0; i<r.count; ++i) {
        const auto& w=r.evidence[i];
        if (static_cast<unsigned>(w.stage)!=i || !w.evidence_id ||
            w.result!=RESULT::PASS) return DECISION::HOLD;
    }
    return r.count==COUNT ? DECISION::COMPLETE : DECISION::ADVANCE;
}
// A complete trace establishes structural evidence coverage only. IDs do
// not authenticate sources, establish learner consent, or prove mastery.
// Corrections use a new run ID and preserve the original external record.
[[nodiscard]] constexpr proportion::CHIBI_GUIDE PRACTICUM(U64 height) noexcept {
    return proportion::CHIBI(height);
}
}
