// SPDX-License-Identifier: 0BSD
#include "../shared/TIDY.hpp"
namespace {
using namespace SWE::tidy;
constexpr DESIGN_RECORD design{1,2,3,3,4,5,6,7,2,SCALE::QUANTITATIVE,AIM::COMPARE,DESIGN::INDEPENDENT};
static_assert(ROUTE(design)==FAMILY::INDEPENDENT_DIFFERENCE);
constexpr bool routes() noexcept {
    auto d=design;d.design=DESIGN::PAIRED;
    if(ROUTE(d)!=FAMILY::PAIRED_DIFFERENCE)return false;
    d.response_scale=SCALE::NOMINAL;
    if(ROUTE(d)!=FAMILY::SPECIALIST_REVIEW)return false;
    d=design;d.groups=3;
    if(ROUTE(d)!=FAMILY::MULTIGROUP_DIFFERENCE)return false;
    d.response_scale=SCALE::NOMINAL;
    if(ROUTE(d)!=FAMILY::FREQUENCY)return false;
    d=design;d.analysis_unit_id=100;
    if(ROUTE(d)!=FAMILY::SPECIALIST_REVIEW)return false;
    d=design;d.design=DESIGN::TIME_SERIES;
    if(ROUTE(d)!=FAMILY::SPECIALIST_REVIEW)return false;
    d=design;d.aim=AIM::PREDICT;
    if(ROUTE(d)!=FAMILY::PREDICTION)return false;
    d=design;d.aim=AIM::DESCRIBE;
    return ROUTE(d)==FAMILY::DESCRIPTIVE;
}
static_assert(routes());
constexpr SCAFFOLD fixture() noexcept {
    SCAFFOLD s{};
    s.design=design;s.analysis_plan_id=50;s.reporting_plan_id=51;s.prespecified=true;
    auto& q=s.knowledge;
    q.claim_id=1;q.topic_id=2;q.revision_id=3;q.protocol_id=7;
    q.kind=N::CLAIM_KIND::ASSOCIATION;q.intended_use=N::USE::INFERENTIAL;
    q.about_people=true;q.population_id=5;q.sampling_frame_id=6;
    q.denominator_definition_id=7;q.time_window_id=8;
    q.topology={{{10,100,1,20,N::SOURCE_KIND::ORIGINAL_RESEARCH,N::FINDING::SUPPORTS,true,true},
        {11,100,1,21,N::SOURCE_KIND::ENCYCLOPEDIA,N::FINDING::SUPPORTS,true,true},
        {12,200,1,22,N::SOURCE_KIND::BLOG,N::FINDING::LIMITS,true,true},
        {13,200,1,23,N::SOURCE_KIND::BLOG,N::FINDING::SUPPORTS,true,true}}};
    const N::CHECK_RECEIPT pass{N::CHECK::PASS,99};
    for(auto& b:q.bias)b=pass;
    q.scope=q.units=q.uncertainty=q.counterevidence=q.reproducibility=
        q.inference_design=q.external_validity=q.human_impact=q.privacy=pass;
    for(auto& a:s.stage)a=pass;
    s.stage[static_cast<unsigned>(STAGE::MODELING)]={N::CHECK::NOT_APPLICABLE,100};
    s.sample_size_plan=s.dependence_review=s.method_assumptions=
        s.effect_and_uncertainty_plan=s.multiplicity_plan=s.diagnostics_plan=pass;
    return s;
}
static_assert(REVIEW({}).status==STATUS::HOLD);
static_assert(REVIEW(fixture()).status==STATUS::PLAN_REVIEWABLE);
constexpr bool gates() noexcept {
    auto s=fixture();s.prespecified=false;
    if(REVIEW(s).status!=STATUS::HOLD)return false;
    s=fixture();s.stage[0]={N::CHECK::UNKNOWN,0};
    if(REVIEW(s).status!=STATUS::HOLD||REVIEW(s).missing_stage_mask!=1)return false;
    s=fixture();s.method_assumptions={N::CHECK::UNKNOWN,0};
    if(REVIEW(s).status!=STATUS::HOLD)return false;
    s=fixture();s.design.protocol_id=8;
    if(REVIEW(s).status!=STATUS::HOLD)return false;
    s=fixture();s.knowledge.human_impact={N::CHECK::UNKNOWN,0};
    if(REVIEW(s).status!=STATUS::HOLD)return false;
    s=fixture();s.knowledge.topology.lane[3].finding=N::FINDING::CONTRADICTS;
    return REVIEW(s).status==STATUS::CONFLICT;
}
static_assert(gates());
static_assert(!TEST_EXECUTED&&!RELEASE_AUTHORIZED);
}
int main(){return 0;}
