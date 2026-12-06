// SPDX-License-Identifier: 0BSD
#pragma once

// BIOLOGY_FUSION C++20
// EXPLORATORY / LAB
//
// Project hierarchy:
//   MACRO: SEX
//   MICRO: FUSION
//
// Scientific boundary:
// Sexual reproduction is broader than cellular fusion. Depending on the
// organism it can involve meiosis, gamete production, recombination,
// fertilization and inheritance. Gamete fusion is one cellular event that can
// occur within sexual reproduction; SEX != FUSION.
//
// Presence never implies participation. Fusion is explicit, never assumed.

namespace SWE::BIOLOGY_FUSION {

enum class FusionState : unsigned char {
    separate,
    fused
};

template<class Payload>
struct CELL {
    Payload payload;
};

template<class LeftCell, class RightCell>
struct FUSION {
    LeftCell left;
    RightCell right;
    FusionState state{FusionState::separate};

    constexpr bool occurred() const noexcept {
        return state==FusionState::fused;
    }
};

template<class LeftCell, class RightCell>
constexpr FUSION<LeftCell,RightCell>
FUSE(LeftCell left,RightCell right,bool fusion_observed) noexcept {
    return {
        left,
        right,
        fusion_observed ? FusionState::fused : FusionState::separate
    };
}

template<class GameteA,class GameteB>
struct SEX {
    using MICRO=FUSION<GameteA,GameteB>;

    MICRO cellular_event;
    bool meiosis_represented;
    bool recombination_represented;
    bool inheritance_represented;

    constexpr bool fusion_occurred() const noexcept {
        return cellular_event.occurred();
    }
};

struct GeneticPayload {
    unsigned witness;
};

using GAMETE=CELL<GeneticPayload>;

constexpr GAMETE A{{1u}};
constexpr GAMETE B{{2u}};

constexpr SEX<GAMETE,GAMETE> EXAMPLE{
    FUSE(A,B,true),
    true,
    true,
    true
};

static_assert(EXAMPLE.fusion_occurred());

constexpr auto NO_ASSUMED_FUSION=FUSE(A,B,false);
static_assert(!NO_ASSUMED_FUSION.occurred());

inline constexpr bool SEX_EQUALS_FUSION=false;
inline constexpr bool TWO_CELLS_PRESENT_IMPLIES_FUSION=false;
inline constexpr bool FUSION_PROVES_DARWINIAN_FITNESS=false;
inline constexpr bool BIOLOGICAL_REPRODUCTION_DEFINES_HUMAN_CONSENT=false;

} // namespace SWE::BIOLOGY_FUSION
