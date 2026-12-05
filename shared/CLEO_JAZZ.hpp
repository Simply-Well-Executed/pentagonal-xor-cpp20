// SPDX-License-Identifier: 0BSD
#pragma once

// CLEO_JAZZ C++20
// EXPLORATORY / LAB
//
// A playful project-local handoff from the THAILONGA_KREBS model.
// JAZZ means variation over a preserved structure here. It is not a
// biochemical term and does not alter the source respiration ledger.
//
// Scientific boundary:
// Cellular respiration produces ATP/energy carriers. ATP is not protein.
// Protein synthesis uses genetic information and consumes cellular resources
// and energy. This adapter keeps those processes distinct.

namespace SWE::CLEO_JAZZ {

enum class Signal : unsigned char { TING,TANG,PING,PONG,YING,YAN,TONG };

inline constexpr Signal HEAD[6] = {
    Signal::TING,Signal::TANG,Signal::PING,
    Signal::PONG,Signal::YING,Signal::YAN
};

constexpr bool SAME_NOTE_SET(const Signal (&a)[6],const Signal (&b)[6]) noexcept {
    for(unsigned i=0;i<6u;++i) {
        bool found=false;
        for(unsigned j=0;j<6u;++j) found=found || a[i]==b[j];
        if(!found) return false;
    }
    return true;
}

struct JAZZ {
    Signal phrase[6];
    Signal closure{Signal::TONG};
    bool chemistry_mutated{false};
};

// Improvisation may reorder the project phrase while preserving its members.
// TONG remains closure rather than becoming configuration seven.
constexpr JAZZ IMPROVISE(
    Signal a,Signal b,Signal c,Signal d,Signal e,Signal f) noexcept {
    return {{a,b,c,d,e,f},Signal::TONG,false};
}

inline constexpr JAZZ CLEO=IMPROVISE(
    Signal::PING,Signal::TING,Signal::YING,
    Signal::TANG,Signal::YAN,Signal::PONG);

static_assert(SAME_NOTE_SET(HEAD,CLEO.phrase));
static_assert(CLEO.closure==Signal::TONG);
static_assert(!CLEO.chemistry_mutated);

inline constexpr bool ATP_IS_PROTEIN=false;
inline constexpr bool JAZZ_IS_CELLULAR_RESPIRATION=false;
inline constexpr bool CLEO_OWNS_OR_ALTERS_SOURCE_CHEMISTRY=false;

} // namespace SWE::CLEO_JAZZ
