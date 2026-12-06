// SPDX-License-Identifier: 0BSD
#pragma once
#include "SCAFFOLD.hpp"

namespace SWE::kunting {
namespace N=SWE::neat;
namespace T=SWE::tidy;
namespace S=SWE::scaffold;
namespace Z=SWE::standardization;
using U=N::U;
enum class STATUS : unsigned char { HOLD, CONFLICT, PRACTICE_ONLY, REVIEW_REQUIRED, DEMONSTRATED };
enum class CRITERION : unsigned char { QUESTION, DESIGN, CALCULATION, INTERPRETATION, LIMITATIONS, TRANSFER, COUNT };
struct STUDENT {
    U learner_id, attempt_id, exercise_id, claim_id, revision_id, protocol_id;
    U response_id, prior_attempt_id;
    bool chosen, independent_attempt;
};
struct EDUCATOR {
    U assessor_id, assessment_id, attempt_id, exercise_id, claim_id, revision_id, protocol_id;
    U rubric_id, feedback_id, transfer_task_id, transfer_response_id;
    N::CHECK_RECEIPT criteria[static_cast<unsigned>(CRITERION::COUNT)];
};
struct PRACTUM {
    S::MODULE module;
    T::SCAFFOLD plan;
    Z::COVERAGE coverage;
    U prerequisite_demonstrations;
    STUDENT student;
    EDUCATOR educator;
};
struct KUNTING {
    PRACTUM original;
    N::STATUS neat;
    T::STATUS tidy;
    S::STATUS scaffold;
    Z::STATUS standardization;
    STATUS status;
    unsigned unresolved_criteria;
};
constexpr KUNTING REVIEW(const PRACTUM& p) noexcept {
    const auto n=N::REVIEW(p.plan.knowledge);
    const auto t=T::REVIEW(p.plan);
    const auto s=S::REVIEW(p.module,p.prerequisite_demonstrations);
    const auto z=Z::REVIEW(p.coverage);
    KUNTING r{p,n.status,t.status,s.status,z,STATUS::HOLD,0};
    for(unsigned i=0;i<static_cast<unsigned>(CRITERION::COUNT);++i)
        if(!N::KNOWN(p.educator.criteria[i]))r.unresolved_criteria|=1u<<i;
    if(n.status==N::STATUS::CONFLICT||t.status==T::STATUS::CONFLICT||
       s.status==S::STATUS::CONFLICT){r.status=STATUS::CONFLICT;return r;}
    const auto& a=p.student;const auto& e=p.educator;
    if(!S::BIT(p.module.topic)||!a.chosen||!a.learner_id||!a.attempt_id||!a.exercise_id||
       !a.response_id||a.prior_attempt_id==a.attempt_id||
       !a.claim_id||!a.revision_id||!a.protocol_id||
       a.claim_id!=p.module.claim_id||a.claim_id!=p.plan.knowledge.claim_id||
       a.revision_id!=p.module.revision_id||a.revision_id!=p.plan.knowledge.revision_id||
       a.protocol_id!=p.module.protocol_id||a.protocol_id!=p.plan.knowledge.protocol_id)
       return r;
    // Unqualified study is allowed as practice, not evidence of mastery.
    r.status=STATUS::PRACTICE_ONLY;
    if(n.status!=N::STATUS::REVIEWABLE||t.status!=T::STATUS::PLAN_REVIEWABLE||
       s.status!=S::STATUS::INDEPENDENT_PRACTICE||z!=Z::STATUS::REVIEWABLE)return r;
    r.status=STATUS::REVIEW_REQUIRED;
    if(!a.independent_attempt||!e.assessor_id||e.assessor_id==a.learner_id||
       !e.assessment_id||e.attempt_id!=a.attempt_id||e.exercise_id!=a.exercise_id||
       e.claim_id!=a.claim_id||e.revision_id!=a.revision_id||e.protocol_id!=a.protocol_id||
       !e.rubric_id||!e.feedback_id||!e.transfer_task_id||
       e.transfer_task_id==a.exercise_id||!e.transfer_response_id||
       e.transfer_response_id==a.response_id||r.unresolved_criteria)return r;
    r.status=STATUS::DEMONSTRATED;return r;
}
// Structural receipt only; IDs are not authenticated, mastery is not certified.
inline constexpr bool STATISTICAL_RELEASE_AUTHORIZED=false;
inline constexpr bool RESTRICTED_PUBLISHER_CONTENT_IMPORTED=false;
}
