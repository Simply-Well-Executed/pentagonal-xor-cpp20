// SPDX-License-Identifier: 0BSD
#include "../shared/LASAGNA.hpp"
namespace {
using namespace SWE::lasagna;
constexpr LASAGNA fixture() noexcept {
    LASAGNA l{};
    for(unsigned j=0;j<5;++j) {
        for(unsigned k=0;k<4;++k)l.justice.freedom.jurisdiction[j].source[k]=1+j*4+k;
        l.justice.magnet[j]={J::SPECIALITIES[j],j+1,1,2};
    }
    l.justice.freedom.metric_id=1;l.justice.freedom.population_id=2;l.justice.freedom.period_id=3;
    using namespace SWE::idea;
    l.justice.nuance=ABEXTRACTIZING({1,2,5,FINDING::SUPPORTS},{4,2,5,FINDING::LIMITS},{5,6,7,8},9,10);
    l.policework={{J::SPECIALITY::BUSINESS,3,4},
        FORENSICS_CIA_NINE::STACK(FORENSIC_SCIENCES::FORENSIC_DOMAIN::DIGITAL_FORENSICS,
                                 FORENSICS_CIA_NINE::SUIT::ANALYSIS),
        {true,true,true,true,true},2,5,7,8,9};
    l.route=CARRY(9,I::BUILD(),{{1,2,3,4,5,6}},{{1,2,3,4,5,7}});
    l.trial={1,2,5,10,{true,false},{0,3,2},{2,0},
        {false,false,true,false,true,true,true,false,false,false,false,false},
        {true,true,true,true}};
    return l;
}
static_assert(REVIEW(fixture()).status==SWE::lasagna::STATUS::REVIEWABLE);
static_assert(REVIEW({}).status==SWE::lasagna::STATUS::UNKNOWN);
constexpr bool route_tests() noexcept {
    auto l=fixture();ROUTE c{};
    if(!SEAL_ROUTE(c,l.route)||SEAL_ROUTE(c,l.route)||c.ARMED())return false;
    if(I::EDGES(l.route.icor)!=8||!I::ALTERNATING_PAIR(l.route.icor))return false;
    // Reject the superseded duplicated A -> C fourth pass, even with a distinct tag.
    l.route.icor.leg[3].origin=I::ORIGIN::REORIGIN;
    l.route.icor.leg[3].node[0]=I::NODE::A;
    l.route.icor.leg[3].node[1]=I::NODE::C;
    if(VERIFY(l.route)||I::ALTERNATING_PAIR(l.route.icor))return false;
    l=fixture();
    // Correct reversal must not be represented as a new origin.
    l.route.icor.leg[3].origin=I::ORIGIN::REORIGIN;
    if(VERIFY(l.route))return false;
    l=fixture();
    for(unsigned p=0;p<I::PASSES;++p) {
        l=fixture();l.route.icor.leg[p].count=0;
        if(VERIFY(l.route))return false;
        l=fixture();l.route.icor.leg[p].origin=static_cast<I::ORIGIN>(255);
        if(VERIFY(l.route))return false;
        l=fixture();l.route.icor.leg[p].pass=static_cast<I::PASS>(255);
        if(VERIFY(l.route))return false;
        for(unsigned n=0;n<4;++n) {
            l=fixture();l.route.icor.leg[p].node[n]=static_cast<I::NODE>(255);
            if(VERIFY(l.route))return false;
        }
    }
    l=fixture();l.route.icor.leg[3]=l.route.icor.leg[2];
    if(VERIFY(l.route))return false;
    l=fixture();l.route.icor.leg[4].node[2]=I::NODE::A;
    if(VERIFY(l.route))return false;
    l=fixture();l.route.carried.positive[0].first.x=99;
    if(VERIFY(l.route))return false;
    l=fixture();l.route.packed_from.lane[0].lane_tag=2;
    if(VERIFY(l.route))return false;
    l=fixture();l.route=CARRY(9,I::BUILD(),{{1,2,3,4,5,6}},{{1,2,8,4,5,7}});
    if(VERIFY(l.route))return false;
    l=fixture();l.route=CARRY(9,I::BUILD(),{{1,2,3,4,5,6}},{{1,2,3,4,5,~U{0}}});
    if(VERIFY(l.route))return false;
    l=fixture();l.route=CARRY(9,I::BUILD(),{{1,2,3,4,5,6}},{{1,2,3,4,5,6}});
    return !VERIFY(l.route);
}
static_assert(route_tests());
constexpr bool negative() noexcept {
    auto l=fixture();l.trial.evidence={false,false};
    if(REVIEW(l).status!=STATUS::UNKNOWN)return false;
    l=fixture();l.trial.evidence={true,true};
    if(REVIEW(l).status!=STATUS::CONFLICT)return false;
    l=fixture();l.trial.rights.agency=false;
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    l=fixture();l.trial.procedure.coercion=true;
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    l=fixture();l.trial.procedure.silence=true;
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    l=fixture();l.trial.query={1,0};
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    l=fixture();l.trial.query={~U{0},1};
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    l=fixture();l.policework.wing.observation_id=8;
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    l=fixture();l.policework.claim_id=99;
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    for(unsigned k=0;k<9;++k){
        l=fixture();l.policework.card.tier[k]=static_cast<FORENSICS_CIA_NINE::TIER>(0);
        if(REVIEW(l).status!=STATUS::HOLD)return false;
    }
    l=fixture();l.justice.nuance.theory.claim_id=8;l.justice.nuance.practice.claim_id=8;
    if(REVIEW(l).status!=STATUS::HOLD)return false;
    l=fixture();l.justice.magnet[0].edge.speciality=J::SPECIALITY::ILLEGAL;
    return REVIEW(l).status==STATUS::HOLD;
}
static_assert(negative());
constexpr bool errata() noexcept {
    J::DATA a{1,2,3,4,5,J::METRIC::FORCED_LABOUR_PROFIT,236000000000ULL,1,true};
    J::DATA b=a;b.record_id=6;
    J::ERRATA e{a,b,7,8,9,10};
    if(J::UNBIASED_DATA_CORRECTION_METHOD_GMP(e)!=J::CORRECTION::NUMERIC_REVIEW)return false;
    e.corrected.metric=J::METRIC::SHADOW_OUTPUT;
    if(J::UNBIASED_DATA_CORRECTION_METHOD_GMP(e)!=J::CORRECTION::SEMANTIC_REVIEW)return false;
    e.corrected.known=false;
    if(J::UNBIASED_DATA_CORRECTION_METHOD_GMP(e)!=J::CORRECTION::HOLD)return false;
    e.corrected=b;e.reviewer_id=e.author_id;
    return J::UNBIASED_DATA_CORRECTION_METHOD_GMP(e)==J::CORRECTION::HOLD;
}
static_assert(errata());
static_assert(!AUTOMATED_VERDICT_AUTHORIZED&&!RELEASE_AUTHORIZED);
}
int main(){return 0;}
