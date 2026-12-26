// SPDX-License-Identifier: 0BSD
#pragma once
// UN General Assembly recorded non-election vote, educational model.
// Charter Art.18; Rules 67, 82-87, 95.
// https://www.un.org/en/about-us/un-charter/chapter-4
// https://www.un.org/en/ga/about/ropga/plenary.shtml
// Not the Security Council, elections, consensus, credentials or vote certification.
namespace SWE::sociology::un_ga_r01 {
struct Vote final { unsigned yes, no, abstain, non_voting; };
enum class Question : unsigned { ordinary, important };
enum class Result : unsigned { invalid, quorum_unverified, no_expressed_votes,
                               second_vote_required, rejected, adopted };
constexpr Result decide(Vote v, unsigned membership, Question q,
                        bool second_vote=false) noexcept {
    const auto expressed=0ULL+v.yes+v.no;
    const auto recorded=expressed+v.abstain;
    if (!membership || recorded+v.non_voting!=membership ||
        (q!=Question::ordinary && q!=Question::important)) return Result::invalid;
    // Rule 67: recorded participants are a lower bound on actual attendance.
    // A non-voter need not be absent. Do not infer no quorum from this tally.
    if (2ULL*recorded<=membership) return Result::quorum_unverified;
    if (!expressed) return Result::no_expressed_votes;
    // Rule 95: caller must establish lawful subsequent meeting/agenda for
    // second_vote; this Boolean alone does not verify procedural compliance.
    if (v.yes==v.no) return second_vote?Result::rejected:Result::second_vote_required;
    const bool passes=q==Question::ordinary ? v.yes>v.no :
                      3ULL*v.yes>=2ULL*expressed;
    return passes?Result::adopted:Result::rejected;
}
// 81st GA, 53rd plenary, 2026-12-16, A/C.3/81/L.2 as amended.
// Final draft 14: official roll-call record and chair's announcement.
// https://digitallibrary.un.org/record/4136237
// https://transcripts.un.org/en/ga/81/53
// A vote concerns the text, not a classification of a state or its people.
inline constexpr Vote nazism_resolution{123,52,8,10};
inline constexpr Vote operative_paragraph_4{65,46,51,31}; // non-voting = 193-162
static_assert(decide(nazism_resolution,193,Question::ordinary)==Result::adopted);
static_assert(decide(operative_paragraph_4,193,Question::ordinary)==Result::adopted);
static_assert(decide(operative_paragraph_4,193,Question::important)==Result::rejected);
static_assert(decide({4,3,2,1},10,Question::ordinary)==Result::adopted);
static_assert(decide({4,4,1,1},10,Question::ordinary)==Result::second_vote_required);
static_assert(decide({4,4,1,1},10,Question::ordinary,true)==Result::rejected);
static_assert(decide({4,2,0,0},6,Question::important)==Result::adopted);
static_assert(decide({3,2,1,0},6,Question::important)==Result::rejected);
static_assert(decide({2,1,0,7},10,Question::ordinary)==Result::quorum_unverified);
static_assert(decide({0,0,6,4},10,Question::ordinary)==Result::no_expressed_votes);
static_assert(decide({4,3,2,2},10,Question::ordinary)==Result::invalid);
static_assert(decide({4294967295u,2u,0u,0u},1u,Question::ordinary)==Result::invalid);
}
