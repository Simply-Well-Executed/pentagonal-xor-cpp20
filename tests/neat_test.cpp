// SPDX-License-Identifier: 0BSD
#include "../shared/NEAT.hpp"
namespace {
using namespace SWE::neat;
constexpr NEAT fixture() noexcept {
    NEAT q{};
    q.claim_id=1;q.topic_id=2;q.revision_id=3;q.protocol_id=4;
    q.kind=CLAIM_KIND::ASSOCIATION;q.intended_use=USE::INFERENTIAL;
    q.about_people=true;q.population_id=5;q.sampling_frame_id=6;
    q.denominator_definition_id=7;q.time_window_id=8;
    q.topology={{{10,100,1,20,SOURCE_KIND::ORIGINAL_RESEARCH,FINDING::SUPPORTS,true,true},
        {11,100,1,21,SOURCE_KIND::ENCYCLOPEDIA,FINDING::SUPPORTS,true,true},
        {12,200,1,22,SOURCE_KIND::BLOG,FINDING::LIMITS,true,true},
        {13,200,1,23,SOURCE_KIND::BLOG,FINDING::SUPPORTS,true,true}}};
    const CHECK_RECEIPT pass{CHECK::PASS,99};
    for(auto& b:q.bias)b=pass;
    q.scope=q.units=q.uncertainty=q.counterevidence=q.reproducibility=
        q.inference_design=q.external_validity=q.human_impact=q.privacy=pass;
    return q;
}
static_assert(REVIEW({}).status==STATUS::HOLD);
static_assert(REVIEW(fixture()).status==STATUS::REVIEWABLE);
static_assert(REVIEW(fixture()).distinct_origin_families==2);
static_assert(REVIEW(fixture()).strict_source_pattern);
constexpr bool negative() noexcept {
    auto q=fixture();q.bias[0]={CHECK::UNKNOWN,0};
    if(REVIEW(q).status!=STATUS::HOLD)return false;
    q=fixture();q.bias[0]={CHECK::NOT_APPLICABLE,99};
    if(REVIEW(q).status!=STATUS::HOLD)return false;
    q=fixture();q.topology.lane[3].origin_family=100;q.topology.lane[2].origin_family=100;
    if(REVIEW(q).status!=STATUS::HOLD)return false;
    q=fixture();q.topology.lane[1].id=10;
    if(REVIEW(q).status!=STATUS::HOLD)return false;
    q=fixture();q.topology.lane[3].claim_id=2;
    if(REVIEW(q).status!=STATUS::HOLD)return false;
    q=fixture();q.topology.lane[3].finding=FINDING::CONTRADICTS;
    if(REVIEW(q).status!=STATUS::CONFLICT)return false;
    q=fixture();q.human_impact={CHECK::UNKNOWN,0};
    if(REVIEW(q).status!=STATUS::HOLD)return false;
    q=fixture();q.denominator_definition_id=0;
    if(REVIEW(q).status!=STATUS::HOLD)return false;
    q=fixture();q.kind=CLAIM_KIND::ANALOGY;
    return REVIEW(q).status==STATUS::EXPLORATORY;
}
static_assert(negative());
constexpr auto b=MISSING_BOUNDS({100,20,60,20});
static_assert(b.valid&&b.low.numerator==1&&b.low.denominator==5&&
              b.high.numerator==2&&b.high.denominator==5);
static_assert(!MISSING_BOUNDS({100,20,60,0}).valid);
static_assert(!MISSING_BOUNDS({0,0,0,0}).valid);
static_assert(!AUTOMATIC_HUMAN_DECISION_AUTHORIZED);
}
int main(){return 0;}
