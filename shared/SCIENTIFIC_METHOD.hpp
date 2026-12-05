// SPDX-License-Identifier: 0BSD
#pragma once
#include "OBSERVATION.hpp"
#include "NATURAL_LAW.hpp"
#include "physics_lab_geometry.hpp"

// SCIENTIFIC_METHOD C++20
// Project METHOD: observation validation + falsifiable biological seam +
// quantitative physical witness. Darwin and Newton remain historically and
// scientifically distinct; this composition does not merge their theories.
namespace SCIENTIFIC_METHOD {

enum class STAGE : unsigned char {
    QUESTION,
    TEST_OBSERVATION,
    VALID_OBSERVATION,
    HYPOTHESIS,
    TRIAL,
    EVIDENCE,
    CANDIDATE,
    FALSIFIED
};

struct DARWIN_WITNESS {
    SWE::NATURAL_LAW::DARWIN_SELECTION selection;
    constexpr bool admissible() const noexcept {
        return selection.selection_possible();
    }
};

struct NEWTON_WITNESS {
    double k;
    double radius;
    constexpr bool admissible() const noexcept {
        const auto long_form=SWE::PHYSICS_LAB::INVERSESQUARELAW::LONG(k,radius);
        const auto short_form=SWE::PHYSICS_LAB::INVERSESQUARELAW::SHORT(k,radius);
        return long_form.valid&&short_form.valid&&long_form.value==short_form.value;
    }
};

struct RECEIPT {
    OBSERVATION::STATUS observation;
    DARWIN_WITNESS darwin;
    NEWTON_WITNESS newton;
    STAGE stage;
    bool scientific_method_admitted;
};

constexpr RECEIPT ADMIT(
    OBSERVATION::STATUS observation,
    DARWIN_WITNESS darwin,
    NEWTON_WITNESS newton) noexcept {
    const bool valid=observation==OBSERVATION::STATUS::VALID_OBSERVATION;
    const bool admitted=valid&&darwin.admissible()&&newton.admissible();
    return {observation,darwin,newton,
            admitted?STAGE::CANDIDATE:
            observation==OBSERVATION::STATUS::INVALID_OBSERVATION
                ?STAGE::FALSIFIED:STAGE::TEST_OBSERVATION,
            admitted};
}

constexpr DARWIN_WITNESS DARWIN_EXAMPLE{{true,true,true}};
constexpr NEWTON_WITNESS NEWTON_EXAMPLE{1.0,1.0};
constexpr auto EXAMPLE=ADMIT(
    OBSERVATION::STATUS::VALID_OBSERVATION,DARWIN_EXAMPLE,NEWTON_EXAMPLE);
static_assert(EXAMPLE.scientific_method_admitted);
static_assert(EXAMPLE.stage==STAGE::CANDIDATE);

inline constexpr bool DARWIN_EQUALS_NEWTON=false;
inline constexpr bool NEWTON_AUTHORED_THERMODYNAMICS=false;
inline constexpr bool VALID_OBSERVATION_PROVES_CAUSATION=false;
inline constexpr bool VALID_OBSERVATION_PROVES_UNIVERSAL_LAW=false;
inline constexpr bool CANDIDATE_IS_FALSIFIABLE=true;
inline constexpr bool FAILURE_BECOMES_POLICY=false;

} // namespace SCIENTIFIC_METHOD
