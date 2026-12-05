// SPDX-License-Identifier: 0BSD
#pragma once
#include "TIDY.hpp"

namespace SWE::scaffold {
namespace N=SWE::neat;
namespace T=SWE::tidy;
using U=N::U;
enum class PILLAR : unsigned char { CIVIL, ELECTRICAL, EDUCATION };
struct CORNERSTONE {
    N::CHECK_RECEIPT load_path, interface_contract, adaptive_learning;
};
constexpr bool SUPPORTED(CORNERSTONE c) noexcept {
    return N::KNOWN(c.load_path)&&N::KNOWN(c.interface_contract)&&
           N::KNOWN(c.adaptive_learning)&&
           c.load_path.evidence_id!=c.interface_contract.evidence_id&&
           c.load_path.evidence_id!=c.adaptive_learning.evidence_id&&
           c.interface_contract.evidence_id!=c.adaptive_learning.evidence_id;
}
enum class TOPIC : unsigned char { PURPOSE, BASICS, DESCRIPTION, ESTIMATION, METHOD_AND_GRAPH, NHST, FREQUENCIES, UNRELATED, RELATED, MULTIGROUP, REGRESSION, CORRELATION, GENERAL_LINEAR, GENERALIZED_LINEAR, DATA_ENTRY, CRITICAL_VALUES, REPORTING, EXPERIMENTAL_DESIGN, CHI_GOODNESS, CHI_INDEPENDENCE, INDEPENDENT_T, MANN_WHITNEY, PAIRED_T, WILCOXON, ANOVA, KRUSKAL_WALLIS, PEARSON, SPEARMAN, LINEAR_REGRESSION, LOGISTIC, LOGLINEAR, COUNT };
inline constexpr unsigned COUNT=static_cast<unsigned>(TOPIC::COUNT);
static_assert(COUNT<64);
constexpr U BIT(TOPIC t) noexcept {
    return static_cast<unsigned>(t)<COUNT?U{1}<<static_cast<unsigned>(t):0;
}
inline constexpr U DEPENDENCIES[COUNT]={
    0,
    BIT(TOPIC::PURPOSE),
    BIT(TOPIC::BASICS),
    BIT(TOPIC::DESCRIPTION)|BIT(TOPIC::EXPERIMENTAL_DESIGN),
    BIT(TOPIC::BASICS)|BIT(TOPIC::DESCRIPTION)|BIT(TOPIC::EXPERIMENTAL_DESIGN),
    BIT(TOPIC::ESTIMATION)|BIT(TOPIC::METHOD_AND_GRAPH),
    BIT(TOPIC::NHST),
    BIT(TOPIC::NHST),
    BIT(TOPIC::NHST),
    BIT(TOPIC::NHST),
    BIT(TOPIC::METHOD_AND_GRAPH)|BIT(TOPIC::NHST),
    BIT(TOPIC::METHOD_AND_GRAPH)|BIT(TOPIC::NHST),
    BIT(TOPIC::MULTIGROUP)|BIT(TOPIC::REGRESSION),
    BIT(TOPIC::GENERAL_LINEAR)|BIT(TOPIC::FREQUENCIES),
    BIT(TOPIC::BASICS),
    BIT(TOPIC::NHST),
    BIT(TOPIC::DESCRIPTION),
    BIT(TOPIC::PURPOSE)|BIT(TOPIC::BASICS),
    BIT(TOPIC::FREQUENCIES),
    BIT(TOPIC::FREQUENCIES),
    BIT(TOPIC::UNRELATED),
    BIT(TOPIC::UNRELATED),
    BIT(TOPIC::RELATED),
    BIT(TOPIC::RELATED),
    BIT(TOPIC::MULTIGROUP),
    BIT(TOPIC::MULTIGROUP),
    BIT(TOPIC::CORRELATION),
    BIT(TOPIC::CORRELATION),
    BIT(TOPIC::REGRESSION),
    BIT(TOPIC::GENERALIZED_LINEAR),
    BIT(TOPIC::GENERALIZED_LINEAR)
};
// Check the declared graph using bounded reachability; never a recursive
// stack or hidden scheduler. A later chapter may support an earlier one.
constexpr U CLOSURE(TOPIC t) noexcept {
    if(!BIT(t))return 0;
    U mask=DEPENDENCIES[static_cast<unsigned>(t)];
    for(unsigned pass=0;pass<COUNT;++pass)
        for(unsigned j=0;j<COUNT;++j)
            if(mask&(U{1}<<j))mask|=DEPENDENCIES[j];
    return mask;
}
constexpr bool ACYCLIC() noexcept {
    for(unsigned i=0;i<COUNT;++i)
        if(CLOSURE(static_cast<TOPIC>(i))&(U{1}<<i))return false;
    return true;
}
static_assert(ACYCLIC());
struct MODULE {
    TOPIC topic;
    U claim_id, revision_id, protocol_id;
    CORNERSTONE cornerstone;
    N::QUADITIONARY evidence;
    N::CHECK_RECEIPT practice, independent_demonstration;
    // References to this specific module's evidence; no automatic promotion.
    N::CHECK_RECEIPT methodology_review;
};
enum class STATUS : unsigned char { HOLD, CONFLICT, SUPPORTED_PRACTICE, INDEPENDENT_PRACTICE };
struct SCAFFOLD {
    MODULE original;
    U prerequisite_mask, missing_mask;
    STATUS status;
};
constexpr SCAFFOLD REVIEW(const MODULE& m,U independently_demonstrated) noexcept {
    const auto need=CLOSURE(m.topic);
    SCAFFOLD r{m,need,need&~independently_demonstrated,STATUS::HOLD};
    if(!BIT(m.topic)||!m.claim_id||!m.revision_id||!m.protocol_id||
       independently_demonstrated>>COUNT)return r;
    bool complete=true;
    for(unsigned i=0;i<4;++i) {
        const auto s=m.evidence.lane[i];
        if(s.inspected&&s.claim_id==m.claim_id&&s.finding==N::FINDING::CONTRADICTS) {
            r.status=STATUS::CONFLICT;return r;
        }
        if(!s.id||!s.origin_family||s.claim_id!=m.claim_id||!s.locator_id||
           !s.inspected||!s.independently_assessed||
           s.kind==N::SOURCE_KIND::UNKNOWN||
           static_cast<unsigned>(s.kind)>static_cast<unsigned>(N::SOURCE_KIND::SYNTHETIC)||
           (s.finding!=N::FINDING::SUPPORTS&&s.finding!=N::FINDING::LIMITS))complete=false;
        for(unsigned j=0;j<i;++j)
            if(s.id==m.evidence.lane[j].id)complete=false;
    }
    if(!complete||r.missing_mask||!SUPPORTED(m.cornerstone)||
       !N::KNOWN(m.methodology_review)||!N::KNOWN(m.practice))return r;
    r.status=N::KNOWN(m.independent_demonstration)?
        STATUS::INDEPENDENT_PRACTICE:STATUS::SUPPORTED_PRACTICE;
    return r;
}
// Fade only the learning assistance, never source evidence or safety checks.
constexpr bool MAY_FADE(const SCAFFOLD& r,bool learner_chooses) noexcept {
    return learner_chooses&&r.status==STATUS::INDEPENDENT_PRACTICE;
}
inline constexpr bool STATISTICAL_RELEASE_AUTHORIZED=false;
inline constexpr bool PHYSICAL_SCAFFOLD_CERTIFIED=false;
}
