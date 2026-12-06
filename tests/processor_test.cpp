// SPDX-License-Identifier: 0BSD
#include "../shared/PROCESSOR.hpp"
namespace {
using namespace SWE::processor_model;
constexpr INPUT input{{MODE::SINGLE_WORKER,1,101,102,103},
    {{{1,2,100,10}},{{1,2,100,35}}},77,swe::deca_sigma::run(2.0),
    {301,302,303,true,true}};
constexpr auto r=INSPECT(input);
static_assert(r.status==D::STATUS::PASS);
static_assert(r.benchmark.elapsed_seconds.numerator==1&&
              r.benchmark.elapsed_seconds.denominator==4);
static_assert(r.source.YING_upstream_id==77&&r.source.comparison.review_id==303);
static_assert(r.research.lanes[3].finding==T::FINDING::LIMITS);
static_assert(TOPOLOGY[0]==STAGE::CLOCK&&TOPOLOGY[4]==STAGE::TOCK);
constexpr bool cases() noexcept {
    auto v=input;
    v.execution.mode=MODE::PARALLEL_WORKERS; v.execution.workers=9;
    if(INSPECT(v).status!=D::STATUS::PASS)return false;
    v.execution.workers=1;
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    v=input;v.boundary.end.source.domain=3;
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    v=input;v.boundary.end.source.ticks=10;
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    v=input;v.boundary.end.source.frequency=101;
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    v=input;v.comparison.equal=false;
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    v=input;v.comparison.reviewed=false;
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    v=input;v.comparison.candidate_id=v.comparison.baseline_id;
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    v=input;v.YIN=swe::deca_sigma::run(0.0);
    if(INSPECT(v).status!=D::STATUS::HOLD)return false;
    auto q=RESEARCH;q.lanes[3].source_id=q.lanes[0].source_id;
    if(INSPECT(input,q).status!=D::STATUS::HOLD)return false;
    q=RESEARCH;q.lanes[3].finding=T::FINDING::CONTRADICTS;
    return INSPECT(input,q).status==D::STATUS::CONFLICT;
}
static_assert(cases());
static_assert(!NATIVE_RUNTIME_MEASURED&&!PHYSICAL_AIRGAP_VERIFIED);
}
int main(){return 0;}
