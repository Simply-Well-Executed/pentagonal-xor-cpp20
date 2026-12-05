// SPDX-License-Identifier: 0BSD
#include "../shared/STRINGYTOOLONG_SHINYJEWEL.hpp"
namespace {
using namespace SWE::dragon_bite;
constexpr T::QUADITIONARY research{{
    {T::LANE::PRIMARY,T::KIND::ORIGINAL_RESEARCH,101,T::FINDING::SUPPORTS},
    {T::LANE::SECONDARY,T::KIND::ENCYCLOPEDIA,102,T::FINDING::SUPPORTS},
    {T::LANE::TERTIARY_I,T::KIND::TECHNICAL_BLOG,103,T::FINDING::SUPPORTS},
    {T::LANE::TERTIARY_II,T::KIND::TECHNICAL_BLOG,104,T::FINDING::LIMITS}}};
constexpr SAMPLE samples[COUNT]={
    {1,2,1,1,1,103,100,3,true,true},
    {3,4,1,1,2,95,100,4,true,true},
    {5,6,1,1,3,100,100,0,true,false},
    {7,8,1,1,4,-LIMIT,LIMIT,2000000000ULL,true,true}};
constexpr auto prior=T::APPLY(T::BUILD(research,{2}),{10,{-6,-3},F::ORIGIN::OBSERVED},
    {11,{4,4},F::ORIGIN::OBSERVED},42);
constexpr auto bite=DRAGON_BITE(prior,research,samples);
static_assert(bite.lane_roundtrip && bite.finance_review==T::REVIEW::SYNTHESIS);
static_assert(bite.string.lane[0].filter.status==STATUS::IN_BAND);
static_assert(bite.string.lane[1].filter.residual==-5);
static_assert(bite.string.lane[1].filter.status==STATUS::OUT_OF_BAND);
static_assert(bite.string.lane[2].filter.status==STATUS::HOLD);
static_assert(bite.string.lane[3].filter.residual==-2000000000LL);
static_assert(bite.jewel.facet[0].index==3 && bite.jewel.facet[3].index==0);
static_assert(RESTORE(bite.jewel).vector.prior.forecast.z.origin==F::ORIGIN::FORECAST);
static_assert(RESTORE(bite.jewel).vector.finance_sources.lanes[3].source_id==104);
static_assert(REQUESTED_CREDIT==CREDIT::HOLD);
constexpr bool corrupt() noexcept {
    auto j=bite.jewel;
    j.facet[0].magnitude.lane_lo^=1;
    if(RESTORE(j).valid) return false;
    j=bite.jewel; j.facet[0].index=0;
    if(RESTORE(j).valid) return false;
    j=bite.jewel; j.facet[0].negative=false;
    if(RESTORE(j).valid) return false;
    auto s=samples[0]; s.comparable=false;
    if(EQUILIBRIUM(s).status!=STATUS::HOLD) return false;
    s=samples[0]; s.observed=LIMIT+1;
    return EQUILIBRIUM(s).status==STATUS::HOLD;
}
static_assert(corrupt());
}
int main(){return 0;}
