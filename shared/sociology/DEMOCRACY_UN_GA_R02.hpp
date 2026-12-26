// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEMOCRACY_UN_GA_R01.hpp"
namespace SWE::sociology::un_ga_r02 {
// CURRENT project policy: every recorded non-election question requires 2/3.
// This is a project choice, NOT a claim that the UN abolished ordinary votes.
// Keep R01 as the historical official-rule comparator.
using un_ga_r01::Vote;
using un_ga_r01::Result;
constexpr Result decide(Vote v, unsigned membership, bool second_vote=false) noexcept {
    return un_ga_r01::decide(v,membership,un_ga_r01::Question::important,second_vote);
}
static_assert(decide(un_ga_r01::nazism_resolution,193)==Result::adopted);
static_assert(decide(un_ga_r01::operative_paragraph_4,193)==Result::rejected);
static_assert(decide({4,2,0,0},6)==Result::adopted);
static_assert(decide({4,3,2,1},10)==Result::rejected);
static_assert(decide({4,4,1,1},10)==Result::second_vote_required);
static_assert(decide({4,4,1,1},10,true)==Result::rejected);

// Alignment is symmetric. Public appeals are directed, separate records.
// Neither is proof of instructions received, obedience or coercion.
enum class Position : unsigned { unknown, yes, no, abstain, non_voting };
struct Row final { unsigned ballot; Position a,b; };
struct Agreement final { unsigned matched, compared; bool valid; };
constexpr bool observed(Position p) noexcept {
    return p==Position::yes || p==Position::no || p==Position::abstain;
}
template<unsigned N>
constexpr Agreement compare(const Row (&rows)[N]) noexcept {
    static_assert(N<=4096u);
    Agreement out{0,0,true};
    unsigned last=0;
    for(unsigned i=0;i<N;++i) {
        const auto r=rows[i];
        if(r.ballot<=last || static_cast<unsigned>(r.a)>4u ||
           static_cast<unsigned>(r.b)>4u) return {0,0,false};
        last=r.ballot;
        if(!observed(r.a)||!observed(r.b)) continue;
        ++out.compared;
        if(r.a==r.b) ++out.matched;
    }
    return out;
}
// Exploratory clique edge: at least 3 distinct joint ballots, 100% match.
// A clique requires this edge for EVERY pair, not just a shared neighbor.
// No permanent identity, causal claim, or ideological classification.
constexpr bool alignment_edge(Agreement a) noexcept {
    return a.valid && a.compared>=3u && a.matched==a.compared;
}
constexpr Row sample[]={{1,Position::yes,Position::yes},
                         {2,Position::no,Position::no},
                         {3,Position::abstain,Position::abstain},
                         {4,Position::unknown,Position::yes}};
static_assert(compare(sample).compared==3u);
static_assert(alignment_edge(compare(sample)));
constexpr Row duplicate[]={{1,Position::yes,Position::yes},{1,Position::yes,Position::yes}};
static_assert(!compare(duplicate).valid);
constexpr Row sparse[]={{1,Position::yes,Position::yes},{2,Position::non_voting,Position::non_voting}};
static_assert(!alignment_edge(compare(sparse)));
constexpr Row dissent[]={{1,Position::yes,Position::yes},{2,Position::yes,Position::no},{3,Position::no,Position::no}};
static_assert(!alignment_edge(compare(dissent)));

// Source: https://transcripts.un.org/en/ga/c3/81/41
// Nov 10 committee, L44 amendment and L2 amended resolution; statements,
// NOT reconstructed December plenary country roll calls.
// Sweden for Nordic-Baltic states: YES amendment, NO whole.
// China: NO amendment, YES whole. Egypt: same stated positions.
// Ireland for EU and named aligning partners: urged YES amendment, NO whole.
// Cuba for Group of Friends: urged NO amendment and support original text.
// Russia: urged NO amendment. US: urged NO whole.
// These appeals are evidence of advocacy, not proof of control over voters.
constexpr Row china_egypt_statements[]={{1,Position::no,Position::no},{2,Position::yes,Position::yes}};
static_assert(compare(china_egypt_statements).matched==2u);
static_assert(!alignment_edge(compare(china_egypt_statements)));
}
