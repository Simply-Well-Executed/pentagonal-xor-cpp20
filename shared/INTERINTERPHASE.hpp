// SPDX-License-Identifier: 0BSD
#pragma once

// INTERINTERPHASE C++20
// Aliases: INTERPHASE2, INTERPHASEii
// EXPLORATORY / LAB
//
// Project-local dimensional/error model. This is NOT textbook interphase
// terminology and does not assert that biological cells operate in 9D/10D/11D.
//
// Frozen topology:
//   9D -> 8D -> ... -> 1D              : one DOWNWALK
//   1D -> mirror -> 9D | 10D           : reflected return/boundary
//   11D                                : error/filter witness space
//
// Errors are represented, never silently erased. The 11D filter records room
// for an error witness; it does not claim that every natural process has an
// error or that an error has been corrected.

namespace SWE::INTERINTERPHASE {

enum class Dimension : unsigned char {
    D1=1, D2, D3, D4, D5, D6, D7, D8, D9, D10, D11
};

inline constexpr Dimension DOWNWALK_9_TO_1[9] = {
    Dimension::D9, Dimension::D8, Dimension::D7,
    Dimension::D6, Dimension::D5, Dimension::D4,
    Dimension::D3, Dimension::D2, Dimension::D1
};

inline constexpr Dimension MIRROR_1_TO_9[9] = {
    Dimension::D1, Dimension::D2, Dimension::D3,
    Dimension::D4, Dimension::D5, Dimension::D6,
    Dimension::D7, Dimension::D8, Dimension::D9
};

constexpr unsigned VALUE(Dimension d) noexcept {
    return static_cast<unsigned>(d);
}

constexpr bool IS_ONE_DOWNWALK(const Dimension (&p)[9]) noexcept {
    for(unsigned i=0;i<9u;++i) {
        if(VALUE(p[i]) != 9u-i) return false;
    }
    return true;
}

constexpr bool IS_MIRROR_RETURN(const Dimension (&p)[9]) noexcept {
    for(unsigned i=0;i<9u;++i) {
        if(VALUE(p[i]) != i+1u) return false;
    }
    return true;
}

struct Boundary {
    Dimension left;
    Dimension right;
};

inline constexpr Boundary MIRROR_BOUNDARY{Dimension::D9,Dimension::D10};
inline constexpr Dimension ERROR_FILTER=Dimension::D11;

template<class State, class Error>
struct INTERINTERPHASE {
    State input_9d;
    State reduced_1d;
    State mirrored_9d;
    State boundary_10d;
    Error error_11d;
    bool error_observed;
};

// INTERPHASE2 and INTERPHASEii are exact project-local aliases, not competing
// definitions. One source of truth preserves provenance.
template<class State, class Error>
using INTERPHASE2=INTERINTERPHASE<State,Error>;

template<class State, class Error>
using INTERPHASEii=INTERINTERPHASE<State,Error>;

template<class State, class Error>
constexpr INTERINTERPHASE<State,Error> BETWEEN_MIRRORS(
    State input_9d,
    State reduced_1d,
    State mirrored_9d,
    State boundary_10d,
    Error error_11d,
    bool error_observed) noexcept {
    return {
        input_9d,
        reduced_1d,
        mirrored_9d,
        boundary_10d,
        error_11d,
        error_observed
    };
}

static_assert(IS_ONE_DOWNWALK(DOWNWALK_9_TO_1));
static_assert(IS_MIRROR_RETURN(MIRROR_1_TO_9));
static_assert(VALUE(MIRROR_BOUNDARY.left)==9u);
static_assert(VALUE(MIRROR_BOUNDARY.right)==10u);
static_assert(VALUE(ERROR_FILTER)==11u);

inline constexpr bool DIMENSIONAL_MODEL_IS_TEXTBOOK_CELL_BIOLOGY=false;
inline constexpr bool ERROR_FILTER_PROVES_ERROR=false;
inline constexpr bool FILTER_SILENTLY_MUTATES_INPUT=false;

} // namespace SWE::INTERINTERPHASE
