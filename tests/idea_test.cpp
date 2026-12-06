// SPDX-License-Identifier: 0BSD
#include "../shared/IDEA.hpp"
namespace {
using namespace SWE::idea;
constexpr IDEA fixture() noexcept {
    IDEA i{};
    i.stars.revision_id=1;i.stars.protocol_id=2;
    for(unsigned j=0;j<5;++j)i.stars.pentagon.vertex[j]={j+1,1,2,SWE::psychoanalysis::STATUS::PASS};
    i.stars.league_review={6,1,2,SWE::psychoanalysis::STATUS::PASS};
    i.stars.nuance_review={7,1,2,SWE::psychoanalysis::STATUS::PASS};
    i.nuance=ABEXTRACTIZING({1,2,3,FINDING::SUPPORTS},{4,2,3,FINDING::LIMITS},
                            {5,6,7,8},9,10);
    for(unsigned j=0;j<5;++j)for(unsigned k=0;k<4;++k){
        i.freedom.jurisdiction[j].source[k]=1+j*4+k;
        i.sextant.discipline[j].source[k]=21+j*4+k;
    }
    i.freedom.metric_id=1;i.freedom.population_id=2;i.freedom.period_id=3;
    i.sextant.calibration_id=4;
    i.connection={{1,CULTURAL_ROUTE::MODS,1},{2,CULTURAL_ROUTE::OTHER,2},
                   3,4,CHOICE::YES,CHOICE::YES,true};
    i.hypothesis_id=11;i.counterexample_id=12;return i;
}
static_assert(REVIEW({})==STATUS::HOLD);
static_assert(REVIEW(fixture())==STATUS::REVIEWABLE);
static_assert(fixture().connection.right.self_described==CULTURAL_ROUTE::OTHER);
static_assert(SEXTANT_ARC_DEGREES!=PENTAGON_STEP_DEGREES);
constexpr bool negative() noexcept {
    auto i=fixture();i.stars.nuance_review={};
    if(REVIEW(i)!=STATUS::HOLD)return false;
    i=fixture();i.connection.right_choice=CHOICE::WITHDRAWN;
    if(REVIEW(i)!=STATUS::HOLD)return false;
    i=fixture();i.connection.left_choice=CHOICE::UNKNOWN;
    if(REVIEW(i)!=STATUS::HOLD)return false;
    i=fixture();i.connection.exit_available=false;
    if(REVIEW(i)!=STATUS::HOLD)return false;
    i=fixture();i.sextant.discipline[4].source[3]=0;
    if(REVIEW(i)!=STATUS::HOLD)return false;
    i=fixture();i.freedom.jurisdiction[1].source[1]=i.freedom.jurisdiction[1].source[0];
    if(REVIEW(i)!=STATUS::HOLD)return false;
    i=fixture();i.nuance=ABEXTRACTIZING({1,2,3,FINDING::SUPPORTS},
        {4,2,3,FINDING::CONTRADICTS},{5,6,7,8},9,10);
    return REVIEW(i)==STATUS::CONFLICT;
}
static_assert(negative());
static_assert(ABEXTRACTIZING({1,2,3,static_cast<FINDING>(255)},
    {4,2,3,FINDING::SUPPORTS},{5,6,7,8},9,10).status==STATUS::HOLD);
static_assert(ABEXTRACTIZING({1,2,3,FINDING::SUPPORTS},
    {4,2,3,static_cast<FINDING>(255)},{5,6,7,8},9,10).status==STATUS::HOLD);
static_assert(!HUMAN_RANK_AUTHORIZED&&!IDENTITY_INFERENCE_AUTHORIZED&&!EMPIRICAL_RELEASE_AUTHORIZED);
}
int main(){return 0;}
