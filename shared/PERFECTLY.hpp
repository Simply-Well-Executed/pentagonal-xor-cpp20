// SPDX-License-Identifier: 0BSD
#pragma once

// PERFECTLY C++20
// EXPLORATORY / LAB testimony-resolution model.
//
// Name is intentionally paradoxical: PERFECTLY never certifies a "perfect liar"
// because no finite transcript metric can prove deception from verbosity,
// non-recall, non-knowledge, qualification, or delegation alone.
//
// Source witness:
// 2026-12-01 sworn transcribed interview of Jensen Huang before the U.S. House
// Committee on Foreign Affairs jointly with the House Select Committee on the
// Strategic Competition Between the United States and the Chinese Communist
// Party. The released transcript is 253 pages. Committee chairmen reported
// 138 instances of "I do not recall" and 122 instances of "I don't know".
// These are source-attributed counts, not independently recounted here.
//
// This model does NOT:
// * decide whether any witness lied;
// * diagnose memory, intent, competence, or state of mind;
// * treat answer length as evidence of falsity;
// * treat a CEO/founder role as omniscience;
// * treat a committee accusation as a proven fact.

namespace SWE::PERFECTLY {

enum class Response : unsigned char {
    direct,
    qualified,
    do_not_recall,
    do_not_know,
    delegated,
    objection_or_interruption,
    nonverbal,
    unresolved
};

struct SourceCounts {
    unsigned pages;
    unsigned do_not_recall;
    unsigned do_not_know;
    bool sworn;
    bool house_joint_interview;
    bool senate_hearing;
};

inline constexpr SourceCounts HUANG_2026_12_01{
    253u,138u,122u,true,true,false
};

constexpr unsigned KNOWLEDGE_GAP_TOTAL(SourceCounts s) noexcept {
    return s.do_not_recall+s.do_not_know;
}

// Observable answer witness. Tokens are caller-supplied counts from a frozen
// protocol; they are not semantic truth scores.
struct Answer {
    Response response;
    unsigned question_tokens;
    unsigned answer_tokens;
    bool proposition_resolved;
    bool later_corrected;
    bool source_cited;
};

struct Resolution {
    unsigned answers;
    unsigned resolved;
    unsigned unresolved;
    unsigned knowledge_gap;
    unsigned expanded;
    unsigned corrected;
    bool provenance_complete;
    bool perfect;
    bool deception_proven;
};

template<unsigned N>
constexpr Resolution PERFECTLY(const Answer (&a)[N]) noexcept {
    Resolution out{N,0u,0u,0u,0u,0u,true,false,false};
    for(unsigned i=0u;i<N;++i) {
        if(a[i].proposition_resolved) ++out.resolved;
        else ++out.unresolved;

        if(a[i].response==Response::do_not_recall ||
           a[i].response==Response::do_not_know)
            ++out.knowledge_gap;

        // Expansion is descriptive only. A long answer can be truthful,
        // mistaken, evasive, explanatory, or something else entirely.
        if(a[i].answer_tokens>a[i].question_tokens) ++out.expanded;
        if(a[i].later_corrected) ++out.corrected;
        if(!a[i].source_cited) out.provenance_complete=false;
    }
    // Chosen invariant: neither verbosity nor unresolved answers can establish
    // deception. PERFECTLY therefore cannot return a perfect-liar verdict.
    out.perfect=false;
    out.deception_proven=false;
    return out;
}

// A bounded "allow them to continue" diagnostic: continued words without
// proposition resolution accumulate unresolved volume, never a lie score.
constexpr unsigned UNRESOLVED_VOLUME(const Answer& a) noexcept {
    return a.proposition_resolved?0u:a.answer_tokens;
}

static_assert(HUANG_2026_12_01.pages==253u);
static_assert(KNOWLEDGE_GAP_TOTAL(HUANG_2026_12_01)==260u);
static_assert(HUANG_2026_12_01.sworn);
static_assert(HUANG_2026_12_01.house_joint_interview);
static_assert(!HUANG_2026_12_01.senate_hearing);

inline constexpr Answer CANARY[4]={
    {Response::direct,4u,2u,true,false,true},
    {Response::do_not_recall,5u,3u,false,false,true},
    {Response::qualified,4u,12u,false,true,true},
    {Response::delegated,6u,10u,false,false,true}
};
inline constexpr Resolution CANARY_RESULT=PERFECTLY(CANARY);
static_assert(CANARY_RESULT.answers==4u);
static_assert(CANARY_RESULT.resolved==1u);
static_assert(CANARY_RESULT.unresolved==3u);
static_assert(CANARY_RESULT.knowledge_gap==1u);
static_assert(CANARY_RESULT.expanded==2u);
static_assert(CANARY_RESULT.corrected==1u);
static_assert(CANARY_RESULT.provenance_complete);
static_assert(!CANARY_RESULT.perfect);
static_assert(!CANARY_RESULT.deception_proven);

} // namespace SWE::PERFECTLY
