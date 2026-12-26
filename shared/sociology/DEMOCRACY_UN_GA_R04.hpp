// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEMOCRACY_UN_GA_R03.hpp"
namespace SWE::sociology::un_ga_r04 {
using un_ga_r02::Position;
// One independent coordinate per member state, not per vote category.
// Entitlement is a separately sourced, time-specific observation (Art.19).
// No abstention, absence, alignment or advocacy establishes disenfranchisement.
enum class Right : unsigned { unknown, eligible, restricted };
struct Axis final {
    unsigned member{};
    Right right{};
    Position ballot{};
    unsigned right_source{}, ballot_source{};
};
template<unsigned N> struct Frame final {
    static_assert(N>=1u && N<=193u);
    Axis axes[N]{};
};
struct Summary final {
    unsigned eligible{}, restricted{}, right_unknown{};
    unsigned yes{}, no{}, abstain{}, non_voting{}, ballot_unknown{};
    bool valid{};
    bool conflict{};
};
template<unsigned N>
constexpr Summary summarize(const Frame<N>& f) noexcept {
    Summary s{};
    unsigned last=0;
    for(unsigned i=0;i<N;++i) {
        const Axis a=f.axes[i];
        if(a.member<=last || static_cast<unsigned>(a.right)>2u ||
           static_cast<unsigned>(a.ballot)>4u ||
           (a.right!=Right::unknown && !a.right_source) ||
           (a.ballot!=Position::unknown && !a.ballot_source)) return {};
        last=a.member;
        if(a.right==Right::eligible) ++s.eligible;
        else if(a.right==Right::restricted) ++s.restricted;
        else ++s.right_unknown;
        switch(a.ballot) {
        case Position::yes: ++s.yes; break;
        case Position::no: ++s.no; break;
        case Position::abstain: ++s.abstain; break;
        case Position::non_voting: ++s.non_voting; break;
        default: ++s.ballot_unknown; break;
        }
        // Preserve disputed observations rather than silently discarding them.
        if(a.right==Right::restricted && un_ga_r02::observed(a.ballot))
            s.conflict=true;
    }
    s.valid=true;
    return s;
}
template<unsigned N> struct Projection final { Frame<N> frame{}; bool valid{}; };
// Explicit named coordinate subset. Not a new assembly, not a legal denominator.
// Sorted distinct IDs; no invented members, and no mutation of the full frame.
template<unsigned N,unsigned M>
constexpr Projection<M> project(const Frame<N>& full,const unsigned (&ids)[M]) noexcept {
    static_assert(M<=N);
    Projection<M> out{};
    if(!summarize(full).valid) return out;
    unsigned j=0,last=0;
    for(unsigned i=0;i<M;++i) {
        if(ids[i]<=last) return {};
        last=ids[i];
        while(j<N && full.axes[j].member<ids[i]) ++j;
        if(j==N || full.axes[j].member!=ids[i]) return {};
        out.frame.axes[i]=full.axes[j];
    }
    out.valid=true;
    return out;
}
// Aggregate record is not a fabricated named member vector.
// A/RES/81/129, 16 Dec 2026: 123 Y,52 N,8 A,10 non-voting.
// https://digitallibrary.un.org/record/4136237
// 114 is a user-selected exploratory dimension, not a verified eligible count.
inline constexpr unsigned MEMBERSHIP=193u, PROPOSED_DIMENSIONS=114u;
static_assert(un_ga_r01::nazism_resolution.yes+un_ga_r01::nazism_resolution.no==175u);
static_assert(un_ga_r01::nazism_resolution.yes+un_ga_r01::nazism_resolution.no+
              un_ga_r01::nazism_resolution.abstain==183u);
// Synthetic fixtures only: no actual member IDs or individual eligibility claims.
constexpr Frame<4> sample{{{1,Right::eligible,Position::abstain,1,1},
                            {2,Right::restricted,Position::non_voting,2,1},
                            {3,Right::unknown,Position::non_voting,0,1},
                            {4,Right::eligible,Position::yes,1,1}}};
static_assert(summarize(sample).valid && !summarize(sample).conflict);
static_assert(summarize(sample).eligible==2u && summarize(sample).restricted==1u);
static_assert(summarize(sample).right_unknown==1u && summarize(sample).abstain==1u);
constexpr Frame<1> disputed{{{1,Right::restricted,Position::abstain,1,2}}};
static_assert(summarize(disputed).valid && summarize(disputed).conflict);
constexpr Frame<1> unsourced{{{1,Right::eligible,Position::yes,0,1}}};
static_assert(!summarize(unsourced).valid);
constexpr unsigned selection[]={1,3};
static_assert(project(sample,selection).valid);
static_assert(project(sample,selection).frame.axes[1].right==Right::unknown);
constexpr unsigned duplicate[]={1,1};
constexpr unsigned missing[]={1,5};
static_assert(!project(sample,duplicate).valid && !project(sample,missing).valid);
struct SyntheticIds final { unsigned ids[PROPOSED_DIMENSIONS]{}; };
constexpr SyntheticIds make_ids() noexcept {
    SyntheticIds ids{};for(unsigned i=0;i<PROPOSED_DIMENSIONS;++i) ids.ids[i]=i+1;
    return ids;
}
constexpr Frame<MEMBERSHIP> make_full() noexcept {
    Frame<MEMBERSHIP> f{};for(unsigned i=0;i<MEMBERSHIP;++i) f.axes[i].member=i+1;
    return f;
}
inline constexpr auto synthetic_full=make_full();
inline constexpr auto synthetic_ids=make_ids();
inline constexpr auto synthetic_view=project(synthetic_full,synthetic_ids.ids);
static_assert(synthetic_view.valid);
static_assert(summarize(synthetic_view.frame).right_unknown==114u);
static_assert(summarize(synthetic_full).right_unknown==193u);
}
