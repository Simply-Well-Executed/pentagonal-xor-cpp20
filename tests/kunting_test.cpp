// SPDX-License-Identifier: 0BSD
#include "../shared/KUNTING.hpp"
namespace {
using namespace SWE::kunting;
constexpr PRACTUM fixture() noexcept {
    PRACTUM p{};
    auto& q=p.plan.knowledge;
    q.claim_id=1;q.topic_id=2;q.revision_id=3;q.protocol_id=4;
    q.kind=N::CLAIM_KIND::ASSOCIATION;q.intended_use=N::USE::INFERENTIAL;
    q.population_id=5;q.sampling_frame_id=6;q.denominator_definition_id=7;q.time_window_id=8;
    q.about_people=true;
    q.topology={{{10,100,1,20,N::SOURCE_KIND::ORIGINAL_RESEARCH,N::FINDING::SUPPORTS,true,true},
        {11,100,1,21,N::SOURCE_KIND::ENCYCLOPEDIA,N::FINDING::SUPPORTS,true,true},
        {12,200,1,22,N::SOURCE_KIND::BLOG,N::FINDING::LIMITS,true,true},
        {13,200,1,23,N::SOURCE_KIND::BLOG,N::FINDING::SUPPORTS,true,true}}};
    const N::CHECK_RECEIPT yes{N::CHECK::PASS,99};
    for(auto& b:q.bias)b=yes;
    q.scope=q.units=q.uncertainty=q.counterevidence=q.reproducibility=q.inference_design=
        q.external_validity=q.human_impact=q.privacy=yes;
    p.plan.design={1,2,3,3,4,5,6,4,2,T::SCALE::QUANTITATIVE,T::AIM::COMPARE,T::DESIGN::INDEPENDENT};
    for(auto& a:p.plan.stage)a=yes;
    p.plan.sample_size_plan=p.plan.dependence_review=p.plan.method_assumptions=
        p.plan.effect_and_uncertainty_plan=p.plan.multiplicity_plan=p.plan.diagnostics_plan=yes;
    p.plan.analysis_plan_id=50;p.plan.reporting_plan_id=51;p.plan.prespecified=true;
    p.module.topic=S::TOPIC::INDEPENDENT_T;p.module.claim_id=1;p.module.revision_id=3;p.module.protocol_id=4;
    p.module.cornerstone={{N::CHECK::PASS,101},{N::CHECK::PASS,102},{N::CHECK::PASS,103}};
    p.module.evidence=q.topology;p.module.practice=p.module.independent_demonstration=p.module.methodology_review=yes;
    p.prerequisite_demonstrations=S::CLOSURE(p.module.topic);
    p.coverage={1,0,0,1,1,1,0,true,true};
    p.student={201,202,203,1,3,4,204,0,true,true};
    p.educator={301,302,202,203,1,3,4,303,304,305,306,{}};
    for(auto& c:p.educator.criteria)c=yes;
    return p;
}
static_assert(REVIEW({}).status==STATUS::HOLD);
static_assert(REVIEW(fixture()).status==STATUS::DEMONSTRATED);
constexpr bool gates() noexcept {
    auto p=fixture();p.coverage=Z::INITIAL;
    if(REVIEW(p).status!=STATUS::PRACTICE_ONLY)return false;
    p=fixture();p.student.chosen=false;
    if(REVIEW(p).status!=STATUS::HOLD)return false;
    p=fixture();p.educator.assessor_id=p.student.learner_id;
    if(REVIEW(p).status!=STATUS::REVIEW_REQUIRED)return false;
    p=fixture();p.educator.attempt_id=999;
    if(REVIEW(p).status!=STATUS::REVIEW_REQUIRED)return false;
    p=fixture();p.educator.transfer_task_id=p.student.exercise_id;
    if(REVIEW(p).status!=STATUS::REVIEW_REQUIRED)return false;
    p=fixture();p.educator.criteria[0]={N::CHECK::UNKNOWN,0};
    if(REVIEW(p).status!=STATUS::REVIEW_REQUIRED||REVIEW(p).unresolved_criteria!=1)return false;
    p=fixture();p.plan.knowledge.topology.lane[3].finding=N::FINDING::CONTRADICTS;
    return REVIEW(p).status==STATUS::CONFLICT;
}
static_assert(gates());
static_assert(!STATISTICAL_RELEASE_AUTHORIZED&&!RESTRICTED_PUBLISHER_CONTENT_IMPORTED);
}
int main(){return 0;}
