// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAILONGA_KREBS.hpp"

namespace SWE::RESPIRATION_LAB {
using U64 = unsigned long long;
namespace KREBS = SWE::THAILONGA_KREBS;

enum class RESPIRATION : unsigned char { INHALE, EXERT, EXHALE, RECOVER, STOPPED };
// Abstract software lifecycle; not a breathing prescription.
[[nodiscard]] constexpr RESPIRATION BREATHE(
    RESPIRATION phase, bool ready, bool stop) noexcept {
    if (stop || phase==RESPIRATION::STOPPED) return RESPIRATION::STOPPED;
    if (!ready) return phase;
    switch (phase) {
        case RESPIRATION::INHALE: return RESPIRATION::EXERT;
        case RESPIRATION::EXERT: return RESPIRATION::EXHALE;
        case RESPIRATION::EXHALE: return RESPIRATION::RECOVER;
        case RESPIRATION::RECOVER: return RESPIRATION::INHALE;
        default: return RESPIRATION::STOPPED;
    }
}

enum class OXYGEN_STAGE : unsigned char {
    ATMOSPHERE, ALVEOLI, BLOOD, TISSUE, MITOCHONDRIA, TERMINAL_ACCEPTOR
};
// Ordered educational reference path; no flow, dose or reaction-rate model.
inline constexpr OXYGEN_STAGE OXYGEN_TRANSPORT[] = {
    OXYGEN_STAGE::ATMOSPHERE, OXYGEN_STAGE::ALVEOLI, OXYGEN_STAGE::BLOOD,
    OXYGEN_STAGE::TISSUE, OXYGEN_STAGE::MITOCHONDRIA, OXYGEN_STAGE::TERMINAL_ACCEPTOR
};
enum class VERTEX : unsigned char { RESPIRATION, OXYGEN_TRANSPORT, KREBS };
struct EDGE { VERTEX a,b; };
inline constexpr EDGE U_TRIANGLE[] = {
    {VERTEX::RESPIRATION,VERTEX::OXYGEN_TRANSPORT},
    {VERTEX::OXYGEN_TRANSPORT,VERTEX::KREBS}
};
inline constexpr VERTEX COMMON_PIVOT = VERTEX::OXYGEN_TRANSPORT;

// Keep canonical source ledger; do not recompute or reinterpret chemistry.
struct BIOLOGY_REFERENCE {
    KREBS::RespirationLedger krebs;
    bool oxygen_is_terminal_acceptor;
    bool tca_directly_consumes_oxygen;
};
[[nodiscard]] constexpr BIOLOGY_REFERENCE LINK() noexcept {
    return {KREBS::RESPIRATION(),true,KREBS::TCA_DIRECTLY_CONSUMES_OXYGEN};
}

enum class STATUS : unsigned char { UNKNOWN, PASS, FAIL };
enum class DECISION : unsigned char { HOLD, QUALIFIED, STOP };
struct WITNESS {
    VERTEX vertex;
    U64 review_id;
    U64 source_id;
    STATUS status;
};
struct PIVOT {
    U64 review_id;
    WITNESS lanes[3];
    bool stop;
};
[[nodiscard]] constexpr DECISION STABILIZER(const PIVOT& p) noexcept {
    if (p.stop) return DECISION::STOP;
    if (!p.review_id) return DECISION::HOLD;
    for (unsigned i=0;i<3;++i) {
        const auto& w=p.lanes[i];
        if (static_cast<unsigned>(w.vertex)!=i || w.review_id!=p.review_id ||
            !w.source_id || w.status!=STATUS::PASS) return DECISION::HOLD;
    }
    return DECISION::QUALIFIED;
}
// Variant is only a document-review classification. No physical fuel
// composition, combustion, propulsion, control loop or hardware output.
struct FUEL_STABILIZER {
    PIVOT common;
    U64 resource_record_id;
    STATUS resource_review;
    [[nodiscard]] constexpr DECISION REVIEW() const noexcept {
        const auto d=STABILIZER(common);
        if (d!=DECISION::QUALIFIED) return d;
        return resource_record_id && resource_review==STATUS::PASS
            ? DECISION::QUALIFIED : DECISION::HOLD;
    }
};
// QUALIFIED means structural evidence coverage, not physical stability,
// authentic evidence, safety approval, consent or authorization to operate.
}
