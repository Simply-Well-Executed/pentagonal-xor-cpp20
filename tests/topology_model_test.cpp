// SPDX-License-Identifier: 0BSD
#include "../shared/TOPOLOGY_MODEL.hpp"
namespace {
using namespace SWE::topology_model;
constexpr QUADITIONARY q{{
    {LANE::PRIMARY,KIND::ORIGINAL_RESEARCH,1,FINDING::SUPPORTS},
    {LANE::SECONDARY,KIND::ENCYCLOPEDIA,2,FINDING::SUPPORTS},
    {LANE::TERTIARY_I,KIND::TECHNICAL_BLOG,3,FINDING::SUPPORTS},
    {LANE::TERTIARY_II,KIND::TECHNICAL_BLOG,4,FINDING::LIMITS}}};
static_assert(BUILD(q,{2}).review==REVIEW::SYNTHESIS);
static_assert(BUILD(q,{0}).review==REVIEW::HOLD);
static_assert(BUILD(q,{101}).review==REVIEW::HOLD);
constexpr F::SOURCE x{10,{-6,-3},F::ORIGIN::OBSERVED},y{11,{4,4},F::ORIGIN::OBSERVED};
constexpr F::DISPLAY occupied[]={{25,{-2,1},F::ORIGIN::OBSERVED}};
constexpr auto a=APPLY(BUILD(q,{1}),x,y,42,occupied,1);
constexpr auto b=APPLY(BUILD(q,{2}),x,y,42,occupied,1);
static_assert(a.forecast.valid && b.forecast.valid);
static_assert(a.forecast.z.twice.x==0 && b.forecast.z.twice.x==2);
static_assert(b.forecast.z.origin==F::ORIGIN::FORECAST);
static_assert(b.topology.evidence.lanes[3].finding==FINDING::LIMITS);
constexpr bool invalid() noexcept {
    auto v=q; v.lanes[3].source_id=1;
    if(SYNTHESIZE(v)!=REVIEW::HOLD) return false;
    v=q; v.lanes[1].finding=FINDING::UNKNOWN;
    if(SYNTHESIZE(v)!=REVIEW::HOLD) return false;
    v=q; v.lanes[1].kind=KIND::TECHNICAL_BLOG;
    if(SYNTHESIZE(v)!=REVIEW::HOLD) return false;
    v=q; v.lanes[3].finding=FINDING::CONTRADICTS;
    if(SYNTHESIZE(v)!=REVIEW::CONFLICT) return false;
    v.lanes[1].finding=FINDING::UNKNOWN;
    if(SYNTHESIZE(v)!=REVIEW::CONFLICT) return false;
    return !APPLY({v,{2},REVIEW::SYNTHESIS},x,y,42).forecast.valid;
}
static_assert(invalid());
}
int main(){return 0;}
