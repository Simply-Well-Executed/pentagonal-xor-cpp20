// SPDX-License-Identifier: 0BSD
#pragma once
#include "reforging.hpp"
namespace PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE {
using REFORGING::U64;
using REFORGING::WITNESS;
enum class ORIENTATION : unsigned char { upright, inverted };
struct PAIR final { WITNESS first, second; ORIENTATION orientation; };
constexpr PAIR JOIN(U64 x,U64 y,ORIENTATION o) noexcept {
    if(o==ORIENTATION::inverted) return {REFORGING::KITE(y,x),REFORGING::KITE(x,y),o};
    return {REFORGING::KITE(x,y),REFORGING::KITE(y,x),o};
}
constexpr PAIR SUNDER(PAIR p) noexcept {
    return {p.second,p.first,p.orientation==ORIENTATION::upright?
        ORIENTATION::inverted:ORIENTATION::upright};
}
constexpr bool NAIL(const PAIR& p) noexcept {
    return FOLD::TRALITAI(p.first) && FOLD::TRALITAI(p.second) &&
        p.first.x==p.second.y && p.first.y==p.second.x &&
        p.first.reforged==p.second.reforged &&
        (p.first.reforged==0 ? (!p.first.negative && !p.second.negative) :
        (p.first.negative!=p.second.negative));
}
constexpr bool SAME(const PAIR& a,const PAIR& b) noexcept {
    return NAIL(a)&&NAIL(b)&&a.orientation==b.orientation&&
        a.first.x==b.first.x&&a.first.y==b.first.y&&
        a.second.x==b.second.x&&a.second.y==b.second.y;
}
// Ten bounded logical reversals, each followed by a witness check.
// A shared incorrect value is rejected, not accepted as truth.
constexpr bool METRONOMIC(U64 x,U64 y,ORIENTATION o) noexcept {
    const auto start=JOIN(x,y,o);
    auto p=start;
    if(!NAIL(p)) return false;
    for(unsigned i=0;i<10;++i) {
        const auto prior=p;
        p=SUNDER(p);
        if(!NAIL(p)||p.orientation==prior.orientation||
            p.first.x!=prior.second.x||p.first.y!=prior.second.y) return false;
        auto wrong=p;
        wrong.first.original=wrong.first.reforged=wrong.first.triangular=1;
        wrong.second.original=wrong.second.reforged=wrong.second.triangular=1;
        if(NAIL(wrong)) return false;
    }
    return SAME(p,start);
}
struct ORG final { using INPUT=PAIR; };
struct IMP final {
    static constexpr bool RUN(const PAIR& p) noexcept { return NAIL(p); }
};
struct INT final {
    static constexpr bool VERIFY() noexcept {
        return METRONOMIC(10,8,ORIENTATION::upright)&&
            METRONOMIC(10,8,ORIENTATION::inverted)&&
            METRONOMIC(0,1,ORIENTATION::upright)&&
            !METRONOMIC(REFORGING::LIMIT,0,ORIENTATION::upright);
    }
};
using CONTRACT=SWE::nullRPC<ORG,IMP,INT>;
static_assert(CONTRACT::VERIFY());
}
