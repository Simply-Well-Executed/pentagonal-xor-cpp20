// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEMOCRACY_UN_GA_R02.hpp"
namespace SWE::sociology::un_ga_r03 {
using un_ga_r02::Vote; using un_ga_r02::Result;
using un_ga_r02::Position; using un_ga_r02::Agreement;
using un_ga_r02::decide;
// Raw vote, proposition, and projected effect are distinct.
// No inference about a delegate's beliefs from opposition to a text.
enum class Polarity : unsigned { unknown, same, exact_complement };
constexpr Position project(Position p, Polarity relation) noexcept {
    if (static_cast<unsigned>(p)>4u || relation==Polarity::unknown ||
        (relation!=Polarity::same && relation!=Polarity::exact_complement))
        return Position::unknown;
    if (relation==Polarity::same) return p;
    if (p==Position::yes) return Position::no;
    if (p==Position::no) return Position::yes;
    return p;
}
// A no-action motion is not a vote on the underlying amendment.
enum class Effect : unsigned { unresolved, blocks_consideration, not_blocked_by_motion };
constexpr Effect no_action_effect(Result motion) noexcept {
    if(motion==Result::adopted) return Effect::blocks_consideration;
    if(motion==Result::rejected) return Effect::not_blocked_by_motion;
    return Effect::unresolved;
}
// 2026-12-16, France rule 74 motion on A/81/L.40 (separate subject).
// https://transcripts.un.org/en/ga/81/53
inline constexpr Vote no_action_motion{82,37,31,43};
static_assert(decide(no_action_motion,193)==Result::adopted);
static_assert(no_action_effect(decide(no_action_motion,193))==Effect::blocks_consideration);
static_assert(no_action_effect(Result::rejected)==Effect::not_blocked_by_motion);
static_assert(project(Position::yes,Polarity::exact_complement)==Position::no);
static_assert(project(Position::no,Polarity::exact_complement)==Position::yes);
static_assert(project(Position::abstain,Polarity::exact_complement)==Position::abstain);
static_assert(project(Position::non_voting,Polarity::exact_complement)==Position::non_voting);
static_assert(project(Position::yes,Polarity::unknown)==Position::unknown);
// Preserve actual 123 YES / 52 NO; explicit hypothetical opposite proposition
// has 52 affirmative / 123 negative, and fails. Not an official second vote.
static_assert(decide(un_ga_r01::nazism_resolution,193)==Result::adopted);
static_assert(decide({52,123,8,10},193)==Result::rejected);

enum class Clique : unsigned { invalid, insufficient, none, loose, harsh };
// Nested thresholds: HARSH is also a LOOSE clique. Analyst-selected, not UN law.
// Minimum three jointly observed ballots; loose >= 2/3; harsh = 100%.
constexpr Clique classify(Agreement a) noexcept {
    if(!a.valid || a.matched>a.compared || a.compared>4096u) return Clique::invalid;
    if(a.compared<3u) return Clique::insufficient;
    if(a.matched==a.compared) return Clique::harsh;
    return 3ULL*a.matched>=2ULL*a.compared?Clique::loose:Clique::none;
}
constexpr bool loose_or_harsh(Clique c) noexcept { return c==Clique::loose||c==Clique::harsh; }
// A named, fixed cohort and one common sorted ballot corpus. Every pair
// must pass the threshold; shared-neighbor chains do not qualify.
// Bounded, no heap, exact arithmetic, no network. No causal inference.
template<unsigned N,unsigned M>
constexpr Clique group(const unsigned (&members)[N],const unsigned (&ballots)[M],
                       const Position (&votes)[N][M]) noexcept {
    static_assert(N>=2u && N<=193u && M>=1u && M<=4096u);
    for(unsigned k=0;k<M;++k)
        if(!ballots[k] || (k && ballots[k]<=ballots[k-1])) return Clique::invalid;
    for(unsigned i=0;i<N;++i) {
        if(!members[i]) return Clique::invalid;
        for(unsigned j=0;j<i;++j) if(members[i]==members[j]) return Clique::invalid;
        for(unsigned k=0;k<M;++k) if(static_cast<unsigned>(votes[i][k])>4u) return Clique::invalid;
    }
    bool insufficient=false, mismatch=false, loose=false;
    for(unsigned i=0;i<N;++i) for(unsigned j=0;j<i;++j) {
        Agreement a{0,0,true};
        for(unsigned k=0;k<M;++k) {
            if(!un_ga_r02::observed(votes[i][k])||!un_ga_r02::observed(votes[j][k])) continue;
            ++a.compared; if(votes[i][k]==votes[j][k]) ++a.matched;
        }
        const auto c=classify(a);
        if(c==Clique::none) mismatch=true;
        if(c==Clique::insufficient) insufficient=true;
        if(c==Clique::loose) loose=true;
    }
    if(mismatch) return Clique::none;
    if(insufficient) return Clique::insufficient;
    return loose?Clique::loose:Clique::harsh;
}
static_assert(classify({2,3,true})==Clique::loose);
static_assert(classify({3,3,true})==Clique::harsh);
static_assert(loose_or_harsh(Clique::harsh));
static_assert(classify({1,3,true})==Clique::none);
static_assert(classify({2,2,true})==Clique::insufficient);
static_assert(classify({4,3,true})==Clique::invalid);

// Selected annual UNGA recorded votes on the related resolution series.
// IDs are local, not official country codes; years are ballot IDs for this series.
// 2021 A/RES/76/149 https://digitallibrary.un.org/record/3951466
// 2024 A/RES/79/160 https://digitallibrary.un.org/record/4069723
// 2025 A/RES/80/192 https://digitallibrary.un.org/record/4095632
// 2026 A/RES/81/129 https://digitallibrary.un.org/record/4136237
// Indexed official record excerpts; incomplete series, not independent issues.
inline constexpr unsigned years[]={2021,2024,2025,2026};
inline constexpr unsigned loose_members[]={1,2,3}; // Albania, Andorra, United States
inline constexpr Position loose_votes[][4]={
    {Position::abstain,Position::no,Position::no,Position::no},
    {Position::abstain,Position::no,Position::no,Position::no},
    {Position::no,Position::no,Position::no,Position::no}};
inline constexpr unsigned harsh_members[]={4,5,6}; // Algeria, China, DPRK
inline constexpr Position harsh_votes[][4]={
    {Position::yes,Position::yes,Position::yes,Position::yes},
    {Position::yes,Position::yes,Position::yes,Position::yes},
    {Position::yes,Position::yes,Position::yes,Position::yes}};
static_assert(group(loose_members,years,loose_votes)==Clique::loose);
static_assert(group(harsh_members,years,harsh_votes)==Clique::harsh);
constexpr unsigned duplicate_members[]={1,1,3};
static_assert(group(duplicate_members,years,loose_votes)==Clique::invalid);
constexpr Position chain[][4]={
    {Position::yes,Position::yes,Position::yes,Position::yes},
    {Position::yes,Position::yes,Position::yes,Position::no},
    {Position::no,Position::yes,Position::yes,Position::no}};
static_assert(group(loose_members,years,chain)==Clique::none);
}
