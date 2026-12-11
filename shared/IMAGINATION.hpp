// SPDX-License-Identifier: 0BSD
#pragma once
#include "GROUNDING.hpp"
#include "PROOF_OF_TRUST.hpp"
#include "PiPiPiPiPi.hpp"
#include "BOREALS.hpp"
namespace IMAGINATION {
namespace PLAY=::KIND;
namespace INSPIRED_SELF_MODULE=::SOVIETA_MINSA_STAR_REPOSED;

enum class LOCATION : unsigned char {PRESENT,OMNIPRESENT_SCENE};
enum class SCENE_DOMAIN : unsigned char {FICTION,OBSERVATION};
struct PYRAMID_EYE {LOCATION location;SCENE_DOMAIN domain;bool FREEFORM;bool GROUNDED;};
inline constexpr PYRAMID_EYE STUDIO{LOCATION::OMNIPRESENT_SCENE,SCENE_DOMAIN::FICTION,true,true};
inline constexpr bool FREEFORM=true,ASSUMED_AUTHORITY=false,FICTION_IS_EVIDENCE=false,REQUIRE_PROOF_OF_TRUST=true;
namespace OMNI {enum class OPERATION : unsigned char {NAVIGATE,COMPOSE,QUERY,RENDER,VALIDATE};}
enum class CBT_STEP : unsigned char {IMAGINE,OBSERVE,IDENTIFY,DISTINGUISH,QUESTION,REFRAME,VALIDATE,GROUND,RETURN};
inline constexpr CBT_STEP GROUNDING_SEQUENCE[]={CBT_STEP::IMAGINE,CBT_STEP::OBSERVE,CBT_STEP::IDENTIFY,CBT_STEP::DISTINGUISH,CBT_STEP::QUESTION,CBT_STEP::REFRAME,CBT_STEP::VALIDATE,CBT_STEP::GROUND,CBT_STEP::RETURN};
constexpr REASONABLE::STATUS RETURN_TO_PRESENT(REASONABLE::AXES observed) noexcept {return GROUNDING::RESTORE(observed);}
constexpr bool EXTERNAL_OPERATION(PYRAMID_EYE eye,PROOF_OF_TRUST::RECORD proof,
    PROOF_OF_TRUST::SCOPE request,TIMELINE::TIME present) noexcept {
    return COMMON_LAW::ALL([&]() noexcept{return eye.domain==SCENE_DOMAIN::OBSERVATION&&eye.location==LOCATION::PRESENT&&eye.GROUNDED;},
        [&]() noexcept{return PROOF_OF_TRUST::QUALIFY(proof,request,present)==PROOF_OF_TRUST::STATUS::VALID;});
}
constexpr PiPiPiPiPi::RECEIPT RENDER(PYRAMID_EYE eye,PiPiPiPiPi::VIEW view) noexcept {
    if(eye.domain!=SCENE_DOMAIN::FICTION||eye.location!=LOCATION::OMNIPRESENT_SCENE||!eye.FREEFORM)return {};
    return PiPiPiPiPi::SPINNER(view);
}
static_assert(STUDIO.domain==SCENE_DOMAIN::FICTION);
static_assert(sizeof(GROUNDING_SEQUENCE)/sizeof(GROUNDING_SEQUENCE[0])==9);
}
