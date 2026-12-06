// SPDX-License-Identifier: 0BSD
#pragma once
#include "COLLEGE_HOMEWORK_AKA_DIRECTED_DISCOVERY.hpp"

namespace SWE::processor_model {
namespace D=SWE::directed_discovery;
namespace T=SWE::topology_model;
using U=D::U;
using CLOCK=D::CLOCK;
using TICK=D::TICK;
using TOCK=D::TOCK;
using AIRGAP=D::AIRGAP;
using BENCHMARK=D::BENCHMARK;
enum class STAGE : unsigned char { CLOCK, TICK, COREAO, AIRGAP, TOCK };
inline constexpr STAGE TOPOLOGY[5]={
    STAGE::CLOCK,STAGE::TICK,STAGE::COREAO,STAGE::AIRGAP,STAGE::TOCK};
inline constexpr T::QUADITIONARY RESEARCH{{
    {T::LANE::PRIMARY,T::KIND::ORIGINAL_RESEARCH,201,T::FINDING::SUPPORTS},
    {T::LANE::SECONDARY,T::KIND::ENCYCLOPEDIA,202,T::FINDING::SUPPORTS},
    {T::LANE::TERTIARY_I,T::KIND::TECHNICAL_BLOG,203,T::FINDING::SUPPORTS},
    {T::LANE::TERTIARY_II,T::KIND::TECHNICAL_BLOG,204,T::FINDING::LIMITS}}};
enum class MODE : unsigned char { SINGLE_WORKER, PARALLEL_WORKERS };
struct EXECUTION { MODE mode; U workers, workload_id, environment_id, protocol_id; };
struct COMPARISON {
    U baseline_id, candidate_id, review_id;
    bool reviewed, equal;
};
struct INPUT {
    EXECUTION execution;
    AIRGAP boundary;
    U YING_upstream_id;
    swe::deca_sigma::Trace YIN;
    COMPARISON comparison;
};
struct PROCESSOR {
    INPUT source;
    T::QUADITIONARY research;
    T::REVIEW research_review;
    BENCHMARK benchmark;
    D::STATUS status;
};
constexpr bool VALID(EXECUTION e) noexcept {
    return e.workload_id&&e.environment_id&&e.protocol_id&&
        ((e.mode==MODE::SINGLE_WORKER&&e.workers==1)||
         (e.mode==MODE::PARALLEL_WORKERS&&e.workers>1));
}
constexpr bool EQUIVALENT(COMPARISON c) noexcept {
    return c.baseline_id&&c.candidate_id&&c.baseline_id!=c.candidate_id&&
           c.review_id&&c.reviewed&&c.equal;
}
// Pure receipt assembly. Caller collects timestamps and executes workload.
// COREAO is recomputed here; not claimed to occur within measured interval.
constexpr PROCESSOR INSPECT(const INPUT& input,
                           T::QUADITIONARY research=RESEARCH) noexcept {
    const auto review=T::SYNTHESIZE(research);
    const auto b=D::MEASURE(input.boundary,input.YING_upstream_id,input.YIN,
                           EQUIVALENT(input.comparison));
    D::STATUS status=D::STATUS::HOLD;
    if(review==T::REVIEW::CONFLICT)status=D::STATUS::CONFLICT;
    else if(review==T::REVIEW::SYNTHESIS&&VALID(input.execution)&&
            b.status==D::STATUS::PASS)status=D::STATUS::PASS;
    return {input,research,review,b,status};
}
// PASS is structural receipt admission, not release or hardware qualification.
inline constexpr bool NATIVE_RUNTIME_MEASURED=false;
inline constexpr bool PHYSICAL_AIRGAP_VERIFIED=false;
static_assert(T::SYNTHESIZE(RESEARCH)==T::REVIEW::SYNTHESIS);
}
