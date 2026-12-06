// SPDX-License-Identifier: 0BSD
#pragma once

// HUMAN_QUESTION C++20
//
// Conversation reconciliation, 2026-12-04.
// Project-local analytical/ethical model. It is not a biological taxonomy,
// religious definition, historical verdict, legal test, or empirical
// sociological certification.
//
// The '?' operator is represented by a tri-state answer. Missing or
// insufficient evidence remains UNKNOWN. UNKNOWN is never silently promoted
// to YES or NO.
//
// Core invariant:
//   Chosen, never assumed.
namespace HUMAN_QUESTION {

enum class ANSWER : unsigned char { NO, YES, UNKNOWN };

struct EVIDENCE final {
    bool proves_yes{};
    bool proves_no{};
};

constexpr ANSWER QUESTION(EVIDENCE e) noexcept {
    // Contradictory witnesses remain unresolved rather than being averaged,
    // majority-voted, or silently selected.
    if (e.proves_yes == e.proves_no) return ANSWER::UNKNOWN;
    return e.proves_yes ? ANSWER::YES : ANSWER::NO;
}

inline constexpr bool UNKNOWN_IS_YES=false;
inline constexpr bool UNKNOWN_IS_NO=false;
inline constexpr bool CHOSEN_NEVER_ASSUMED=true;

// HUMAN is an ethical/inquiry boundary in this model, not a species rewrite.
// A route may be shortened. Human dignity, agency, consent, evidence, due
// process, safety, and individual identity may not be shortened away.
struct HUMAN_RIGHTS final {
    bool dignity{};
    bool agency{};
    bool life{};
    bool freedom_of_conscience{};
};

constexpr bool PRESERVED(HUMAN_RIGHTS h) noexcept {
    return h.dignity && h.agency && h.life && h.freedom_of_conscience;
}

enum class SLIP_RESULT : unsigned char { REJECTED, PERMITTED };

constexpr SLIP_RESULT SLIP(bool route_shortened,HUMAN_RIGHTS rights) noexcept {
    return route_shortened && PRESERVED(rights)
        ? SLIP_RESULT::PERMITTED
        : SLIP_RESULT::REJECTED;
}

inline constexpr bool COLLECTIVE_BLAME_PERMITTED=false;
inline constexpr bool COLLECTIVE_PUNISHMENT_PERMITTED=false;
inline constexpr bool GENOCIDE_PERMITTED=false;
inline constexpr bool IDENTITY_DETERMINES_FATE=false;
inline constexpr bool PROTECTED_CLASS_CHANGES_RIGHTS=false;

// Project-local signal-format vocabulary. The shell grouping is an analogy to
// orbital organization only; these are not physical electron orbitals.
enum class FORMAT : unsigned char {
    PING, // point / arrival witness
    TING, // trigger witness
    PONG, // return witness
    FONG, // fold witness
    BONG, // boundary witness
    MANG, // aggregate witness; never identity merge
    WANG, // wave witness
    CANG, // change witness
    DANG, // difference witness
    BANG  // terminal model transition; not violence against a person
};

struct ORBITAL final {
    FORMAT format{};
    unsigned char shell{};
    unsigned char ordinal{};
    bool preserves_identity{true};
    bool preserves_agency{true};
};

inline constexpr ORBITAL FORMATS[]{
    {FORMAT::PING,1,0,true,true},{FORMAT::TING,1,1,true,true},
    {FORMAT::PONG,2,0,true,true},{FORMAT::FONG,2,1,true,true},
    {FORMAT::BONG,2,2,true,true},{FORMAT::MANG,3,0,true,true},
    {FORMAT::WANG,3,1,true,true},{FORMAT::CANG,3,2,true,true},
    {FORMAT::DANG,4,0,true,true},{FORMAT::BANG,4,1,true,true}
};

// Comparative-history hypothesis boundary:
// human difference does not itself prove danger. A perceived threat can be
// real, exaggerated, fabricated, or unresolved. It must not be promoted to an
// actual threat without evidence, nor may a population category substitute
// for a specific actor/action/provenance chain.
enum class THREAT_STATUS : unsigned char {
    NOT_ESTABLISHED,
    PERCEIVED,
    ACTUAL_WITH_EVIDENCE
};

constexpr ANSWER PERCEIVED_IS_ACTUAL(THREAT_STATUS s) noexcept {
    if (s==THREAT_STATUS::ACTUAL_WITH_EVIDENCE) return ANSWER::YES;
    if (s==THREAT_STATUS::NOT_ESTABLISHED) return ANSWER::NO;
    return ANSWER::UNKNOWN;
}

inline constexpr bool CATEGORY_IS_SINGLE_ACTOR=false;
inline constexpr bool IDENTITY_IS_RESPONSIBILITY=false;
inline constexpr bool RHETORIC_IS_POLICY=false;
inline constexpr bool POLICY_IS_GENOCIDE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;

static_assert(QUESTION({false,false})==ANSWER::UNKNOWN);
static_assert(QUESTION({true,true})==ANSWER::UNKNOWN);
static_assert(QUESTION({true,false})==ANSWER::YES);
static_assert(QUESTION({false,true})==ANSWER::NO);
static_assert(!UNKNOWN_IS_YES && !UNKNOWN_IS_NO);
static_assert(SLIP(true,{true,true,true,true})==SLIP_RESULT::PERMITTED);
static_assert(SLIP(true,{true,true,false,true})==SLIP_RESULT::REJECTED);
static_assert(!GENOCIDE_PERMITTED);
static_assert(PERCEIVED_IS_ACTUAL(THREAT_STATUS::PERCEIVED)==ANSWER::UNKNOWN);
static_assert(PERCEIVED_IS_ACTUAL(THREAT_STATUS::ACTUAL_WITH_EVIDENCE)==ANSWER::YES);
static_assert(sizeof(FORMATS)/sizeof(FORMATS[0])==10u);

} // namespace HUMAN_QUESTION
