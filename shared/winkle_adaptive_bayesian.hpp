/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "five_mathematical_models.hpp"

namespace swe::mathematical_models::WINKLE::adaptive {
enum class QUALIFICATION : unsigned char { HOLD, QUALIFIED };
struct MECHANISM { U identity, revision, protocol; };
struct QUALIFIED_HISTORY {
    MECHANISM mechanism;
    PRIOR prior;
    HISTORY history;
    U source_receipt, review_receipt, author, reviewer;
    QUALIFICATION qualification;
};
constexpr bool same(MECHANISM a, MECHANISM b) noexcept {
    return a.identity && a.revision && a.protocol &&
        a.identity==b.identity && a.revision==b.revision && a.protocol==b.protocol;
}
constexpr RATIO estimate(MECHANISM selected,const QUALIFIED_HISTORY& h) noexcept {
    if(!same(selected,h.mechanism)||!h.source_receipt||!h.review_receipt||
       h.source_receipt==h.review_receipt||!h.author||!h.reviewer||
       h.author==h.reviewer||h.prior.mechanism!=selected.identity||
       h.history.mechanism!=selected.identity||
       h.qualification!=QUALIFICATION::QUALIFIED) return {};
    return posterior(h.prior,h.history);
}
// Caller-owned immutable input snapshot; no persistent storage or authentication.
constexpr unsigned CAPACITY=9;
struct REGISTRY { QUALIFIED_HISTORY records[CAPACITY]; unsigned count; };
constexpr bool valid(const REGISTRY& r) noexcept {
    if(r.count>CAPACITY) return false;
    for(unsigned i=0;i<r.count;++i) {
        const auto& a=r.records[i];
        if(!estimate(a.mechanism,a).valid) return false;
        for(unsigned j=0;j<i;++j) {
            const auto& b=r.records[j];
            if(same(a.mechanism,b.mechanism)||
               a.source_receipt==b.source_receipt||a.review_receipt==b.review_receipt||
               a.source_receipt==b.review_receipt||a.review_receipt==b.source_receipt) return false;
        }
    }
    return true;
}
struct SELECTION { MECHANISM selected; RATIO probability; U source_receipt,review_receipt; };
constexpr SELECTION select(const REGISTRY& r,MECHANISM m) noexcept {
    SELECTION s{m,{},0,0};
    if(!valid(r))return s;
    for(unsigned i=0;i<r.count;++i) {
        const auto& h=r.records[i];
        if(same(m,h.mechanism))return {m,estimate(m,h),h.source_receipt,h.review_receipt};
    }
    return s;
}
// Return new registry by value; invalid append leaves original unchanged.
struct APPEND { REGISTRY registry; bool accepted; };
constexpr APPEND append(const REGISTRY& old,const QUALIFIED_HISTORY& h) noexcept {
    if(!valid(old)||old.count>=CAPACITY)return {old,false};
    auto next=old; next.records[next.count++]=h;
    return valid(next)?APPEND{next,true}:APPEND{old,false};
}
struct ADAPTIVE_WITNESS {
    SELECTION selection;
    W::LANDING custody;
    bool retry_authorized;
};
constexpr ADAPTIVE_WITNESS inspect(const W::LANDING& landing,const REGISTRY& r,MECHANISM m) noexcept {
    return {select(r,m),landing,false};
}
// Nine separate synthetic fixtures; source assertions only until native compilation.
constexpr QUALIFIED_HISTORY A{{1,1,1},{4,1,1},{2,5,1},11,12,101,102,QUALIFICATION::QUALIFIED};
constexpr QUALIFIED_HISTORY B{{2,1,1},{6,2,2},{0,0,2},21,22,101,103,QUALIFICATION::QUALIFIED};
constexpr bool W01() noexcept {
    const auto p=estimate(A.mechanism,A);
    return p.valid&&p.numerator==6&&p.denominator==12;
}
constexpr bool W02() noexcept {
    const auto a=append({},A); const auto b=append(a.registry,B);
    return a.accepted&&b.accepted&&select(b.registry,A.mechanism).probability.denominator==12&&
        select(b.registry,B.mechanism).probability.denominator==8&&
        !estimate(B.mechanism,A).valid;
}
constexpr bool W03() noexcept {
    auto m=A.mechanism; ++m.revision;
    return !estimate(m,A).valid;
}
constexpr bool W04() noexcept {
    auto m=A.mechanism; ++m.protocol;
    return !estimate(m,A).valid;
}
constexpr bool W05() noexcept {
    auto h=A; h.source_receipt=0;
    return !estimate(A.mechanism,h).valid;
}
constexpr bool W06() noexcept {
    auto h=A; h.review_receipt=0;
    if(estimate(A.mechanism,h).valid)return false;
    h=A; h.reviewer=h.author;
    if(estimate(A.mechanism,h).valid)return false;
    h=A; h.qualification=QUALIFICATION::HOLD;
    return !estimate(A.mechanism,h).valid;
}
constexpr bool W07() noexcept {
    const auto a=append({},A);const auto b=append(a.registry,B);
    const auto duplicate=append(b.registry,A);
    return a.registry.count==1&&b.registry.count==2&&!duplicate.accepted&&
        duplicate.registry.count==2&&select(b.registry,A.mechanism).source_receipt==11&&
        b.registry.records[0].history.failures==5&&a.registry.records[0].history.failures==5;
}
constexpr bool W08() noexcept {
    W::LANDING w{};w.state=W::STATE::QUARANTINE;w.generation=7;w.checkpoint_receipt=9;
    const auto a=append({},A);const auto r=inspect(w,a.registry,A.mechanism);
    return r.custody.state==W::STATE::QUARANTINE&&r.custody.generation==7&&
        r.custody.checkpoint_receipt==9&&w.generation==7;
}
constexpr bool W09() noexcept {
    const auto a=append({},B); W::LANDING w{};w.state=W::STATE::WINKLE;
    const auto r=inspect(w,a.registry,B.mechanism);
    return r.selection.probability.valid&&!r.retry_authorized&&
        !inspect(w,{},B.mechanism).retry_authorized;
}
static_assert(W01());
static_assert(W02());
static_assert(W03());
static_assert(W04());
static_assert(W05());
static_assert(W06());
static_assert(W07());
static_assert(W08());
static_assert(W09());
inline constexpr bool NATIVE_QUALIFIED=false, STORAGE_IMPLEMENTED=false, RELEASE_AUTHORIZED=false;
}
