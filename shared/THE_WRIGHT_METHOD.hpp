// SPDX-License-Identifier: 0BSD
#pragma once

// THE_WRIGHT_METHOD C++20
// Project-local engineering-method selector.
//
// THE_WRIGHT_METHOD is the repository default:
//   define -> research -> requirements -> design -> build -> verify -> simplify -> record
//
// ENGINEERING_HAT is a temporary working mode, never identity or authority.
// It comes off. The JUNGIAN_ROOF remains outside this engineering abstraction.
//
// CHAOS_ENGINEERING_METHOD is a separate controlled experiment method.
// Established chaos engineering intentionally injects failures to learn about
// resilience. "Random destruction" is mnemonic flavor, not authorization to
// damage people, property, production, provenance, or source history.

namespace SWE::THE_WRIGHT_METHOD {

enum class Method : unsigned char {
    the_wright_method,
    chaos_engineering_method
};

inline constexpr Method DEFAULT_METHOD=Method::the_wright_method;

enum class HatState : unsigned char {
    off,
    engineering
};

struct ENGINEERING_HAT {
    HatState state;

    constexpr bool worn() const noexcept {
        return state==HatState::engineering;
    }

    constexpr ENGINEERING_HAT remove() const noexcept {
        return {HatState::off};
    }
};

enum class Philosophy : unsigned char {
    engineering_design,
    systems_engineering,
    reliability_engineering,
    safety_engineering,
    fail_safe_design,
    test_driven_development,
    lean,
    agile,
    chaos_engineering
};

// Rainbow-propeller labels are a project-local display metaphor.
// The philosophies themselves are established concepts; colors are not.
struct PROPELLER_BLADE {
    Philosophy philosophy;
    unsigned display_slot;
};

inline constexpr PROPELLER_BLADE RAINBOW_PROPELLER[9] = {
    {Philosophy::engineering_design,0u},
    {Philosophy::systems_engineering,1u},
    {Philosophy::reliability_engineering,2u},
    {Philosophy::safety_engineering,3u},
    {Philosophy::fail_safe_design,4u},
    {Philosophy::test_driven_development,5u},
    {Philosophy::lean,6u},
    {Philosophy::agile,7u},
    {Philosophy::chaos_engineering,8u}
};

struct WRIGHT_CYCLE {
    bool problem_defined;
    bool evidence_researched;
    bool requirements_defined;
    bool feasible;
    bool designed;
    bool built;
    bool verified;
    bool simplified;
    bool provenance_recorded;

    constexpr bool complete() const noexcept {
        return problem_defined &&
               evidence_researched &&
               requirements_defined &&
               feasible &&
               designed &&
               built &&
               verified &&
               simplified &&
               provenance_recorded;
    }
};

struct CHAOS_EXPERIMENT {
    bool bounded_scope;
    bool hypothesis;
    bool rollback_or_recovery;
    bool observation;
    bool provenance;
    bool human_and_system_safety;

    constexpr bool authorized_to_run() const noexcept {
        return bounded_scope &&
               hypothesis &&
               rollback_or_recovery &&
               observation &&
               provenance &&
               human_and_system_safety;
    }
};

constexpr bool UNIQUE_SLOTS() noexcept {
    bool seen[9]={};
    for(unsigned i=0;i<9u;++i) {
        const unsigned s=RAINBOW_PROPELLER[i].display_slot;
        if(s>=9u || seen[s]) return false;
        seen[s]=true;
    }
    return true;
}

static_assert(DEFAULT_METHOD==Method::the_wright_method);
static_assert(UNIQUE_SLOTS());
static_assert(!ENGINEERING_HAT{HatState::off}.worn());
static_assert(!ENGINEERING_HAT{HatState::engineering}.remove().worn());

inline constexpr bool ENGINEERING_HAT_IS_IDENTITY=false;
inline constexpr bool ENGINEERING_HAT_IS_PERMANENT=false;
inline constexpr bool ENGINEERING_HAT_CONFERS_AUTHORITY=false;
inline constexpr bool JUNGIAN_ROOF_IS_MUTATED_BY_HAT=false;
inline constexpr bool CHAOS_MEANS_UNBOUNDED_DESTRUCTION=false;
inline constexpr bool CHAOS_OVERRIDES_SAFETY=false;
inline constexpr bool CHAOS_OVERRIDES_PROVENANCE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RANDOMNESS_PROVES_CORRECTNESS=false;
inline constexpr bool SIMPLIFICATION_MAY_DELETE_EVIDENCE=false;

} // namespace SWE::THE_WRIGHT_METHOD
