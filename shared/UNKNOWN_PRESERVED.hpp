// SPDX-License-Identifier: 0BSD
#pragma once
#include "POLICEWORK.hpp"
#include "physics_lab_formulium.hpp"
#include "HUMAN_QUESTION.hpp"
#include "SCALPULA.hpp"

namespace SWE::unknown_preserved {
namespace H=HUMAN_QUESTION;
namespace F=SWE::PHYSICS_LAB::FORMULIUM;
using U=SWE::justice::U;
struct TRIAL_BRIDGE {
    U case_id,claim_id,protocol_id,procedure_review_id;
    H::EVIDENCE evidence;
    F::QUESTION question;
    F::QUERY query;
    F::LEGAL_SYSTEM::Evidence procedure;
    H::HUMAN_RIGHTS rights;
};
enum class STATUS : unsigned char { UNKNOWN, CONFLICT, HOLD, REVIEWABLE };
struct WITNESS {
    TRIAL_BRIDGE original;
    H::ANSWER answer;
    F::LEGAL_SYSTEM::Posture legal_review;
    U legacy_trial_position;
    bool legacy_trial_verified;
    STATUS status;
};
constexpr WITNESS PRESERVE(TRIAL_BRIDGE t) noexcept {
    WITNESS w{t,H::QUESTION(t.evidence),F::LEGAL_SYSTEM::ASSEMBLE(t.procedure),
              0,false,STATUS::HOLD};
    if(!t.case_id||!t.claim_id||!t.protocol_id||!t.procedure_review_id||
       !H::PRESERVED(t.rights))return w;
    if(t.evidence.proves_yes&&t.evidence.proves_no){w.status=STATUS::CONFLICT;return w;}
    if(w.answer==H::ANSWER::UNKNOWN){w.status=STATUS::UNKNOWN;return w;}
    // Never evaluate a legacy count position as a legal verdict.
    if(!t.question.N||t.question.n>=t.question.N||!t.question.q||
       t.query.correct>t.question.N||t.query.incorrect>t.question.N-t.query.correct||
       !w.legal_review.stands)return w;
    w.legacy_trial_verified=F::JURY::VERIFY(t.question,t.query);
    w.legacy_trial_position=F::TRIAL::ANSWER(t.question,t.query);
    if(w.legacy_trial_verified)w.status=STATUS::REVIEWABLE;
    return w;
}
inline constexpr bool UNKNOWN_IMPLIES_GUILT=false;
inline constexpr bool LEGACY_POSITION_IS_VERDICT=false;
}
