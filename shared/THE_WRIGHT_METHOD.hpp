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

// LAM preserves the PLC circuit semantics as an abstract logical control.
// It is not a claim about a physical switch, contact, relay, or pushbutton.
// true  = after a completed pass, permit another pass.
// false = finish the current pass, preserve its record, then stop.
struct LAM {
    bool loop;
};

// LAW is the practice-layer reading of the same loop decision.
// It governs the next-pass boundary; it is not physical law, legislation,
// moral law, or a claim that LAM is established PLC terminology.
struct LAW {
    bool continue_practice;

    constexpr LAM circuit() const noexcept {
        return {continue_practice};
    }
};

struct MX_BUTTON {
    bool asserted;
};

struct MX_SWITCH {
    LAM state;
};

// "Holding hands" is an explicit project-local connection between two
// independent abstractions. It does not merge them or transfer identity.
struct HAND_IN_HAND {
    MX_BUTTON button;
    MX_SWITCH control;

    constexpr LAM effective_lam() const noexcept {
        return {button.asserted && control.state.loop};
    }
};

// Project-local philosophical bridge inspired by the linguistic structure of
// a diphthong: two distinguishable targets participate in one continuous
// trajectory. This is analogy only; linguistics does not define this circuit.
struct DIPHTHONG {
    bool first_distinct;
    bool second_distinct;
    bool continuous_motion;

    constexpr bool coherent() const noexcept {
        return first_distinct && second_distinct && continuous_motion;
    }
};

constexpr LAW PRACTICE(const LAM lam) noexcept {
    return {lam.loop};
}

constexpr DIPHTHONG PHILOSOPHY(const HAND_IN_HAND& pair) noexcept {
    return {true,true,pair.effective_lam().loop};
}

struct ENGINEERING_HAT {
    HatState state;
    LAM lam;

    constexpr bool worn() const noexcept {
        return state==HatState::engineering;
    }

    constexpr bool propeller_spins() const noexcept {
        return worn() && lam.loop;
    }

    constexpr ENGINEERING_HAT remove() const noexcept {
        return {HatState::off,{false}};
    }

    constexpr ENGINEERING_HAT stop_looping() const noexcept {
        return {state,{false}};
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

    // Feedback is evaluated only at the completed-pass boundary.
    constexpr bool another_pass(const LAM lam) const noexcept {
        return complete() && lam.loop;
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
static_assert(!ENGINEERING_HAT{HatState::off,{false}}.worn());
static_assert(!ENGINEERING_HAT{HatState::engineering,{true}}.remove().worn());
static_assert(ENGINEERING_HAT{HatState::engineering,{true}}.propeller_spins());
static_assert(!ENGINEERING_HAT{HatState::engineering,{false}}.propeller_spins());
static_assert(!ENGINEERING_HAT{HatState::off,{true}}.propeller_spins());
static_assert(HAND_IN_HAND{{true},{{true}}}.effective_lam().loop);
static_assert(!HAND_IN_HAND{{false},{{true}}}.effective_lam().loop);
static_assert(!HAND_IN_HAND{{true},{{false}}}.effective_lam().loop);
static_assert(PRACTICE(LAM{true}).continue_practice);
static_assert(!PRACTICE(LAM{false}).continue_practice);
static_assert(PHILOSOPHY(HAND_IN_HAND{{true},{{true}}}).coherent());
static_assert(!PHILOSOPHY(HAND_IN_HAND{{true},{{false}}}).coherent());

inline constexpr bool PLC_CIRCUIT_TOPOLOGY_PRESERVED=true;
inline constexpr bool LAM_EQUALS_LAW=false;
inline constexpr bool LAW_IS_PHYSICAL_LAW=false;
inline constexpr bool LAW_IS_LEGISLATION=false;
inline constexpr bool DIPHTHONG_IS_CIRCUIT_STANDARD=false;
inline constexpr bool DIPHTHONG_MERGES_PARTICIPANTS=false;
inline constexpr bool LINGUISTICS_DEFINES_PLC_CIRCUIT=false;
inline constexpr bool LAM_REQUIRES_PHYSICAL_SWITCH=false;
inline constexpr bool MX_BUTTON_EQUALS_MX_SWITCH=false;
inline constexpr bool CONNECTION_MERGES_IDENTITY=false;
inline constexpr bool CONNECTION_IMPLIES_OWNERSHIP=false;
inline constexpr bool EVERY_ENGINEERING_PROCESS_HAS_FEEDBACK_PATH=true;
inline constexpr bool LAM_FALSE_ERASES_COMPLETED_PASS=false;
inline constexpr bool LAM_FALSE_INTERRUPTS_CURRENT_PASS=false;
inline constexpr bool LAM_IS_STANDARD_IEC_PLC_TERM=false;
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
