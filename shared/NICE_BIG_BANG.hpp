// SPDX-License-Identifier: 0BSD
#pragma once
#include "THE_ORIGINAL_BIG_BANG_MODEL.hpp"

// NICE_BIG_BANG C++20
// Additive view over THE_ORIGINAL_BIG_BANG_MODEL.
// PERSIAN_JIG is a project-local reversible ordering transform. The name is
// not a claim about Persian mathematics, dance, physics, or cultural practice.
namespace NICE_BIG_BANG {

using ORIGINAL=THE_ORIGINAL_BIG_BANG_MODEL::ORIGINAL_OBSERVATION;

struct PERSIAN_JIG {
    constexpr ORIGINAL operator()(ORIGINAL x) const noexcept {
        // Reorder the three stellar observations, then undo that ordering.
        const auto a=x.stellar_eye.fold[0];
        x.stellar_eye.fold[0]=x.stellar_eye.fold[2];
        x.stellar_eye.fold[2]=a;
        const auto b=x.stellar_eye.fold[0];
        x.stellar_eye.fold[0]=x.stellar_eye.fold[2];
        x.stellar_eye.fold[2]=b;
        return x;
    }
};

constexpr bool SAME(const ORIGINAL& a,const ORIGINAL& b) noexcept {
    return a.lock_step==b.lock_step&&a.p_equals_np==b.p_equals_np&&
           a.stellar_eye.active_component==b.stellar_eye.active_component&&
           a.sloppy_eye.grimace==b.sloppy_eye.grimace&&
           a.time.synchronized==b.time.synchronized;
}

struct REPORT {
    ORIGINAL original;
    ORIGINAL nice;
    unsigned test_completed;
    unsigned valid_completed;
    bool invariant;
};

constexpr REPORT WATCH(ORIGINAL source) noexcept {
    const auto baseline=source;
    unsigned test=0u;
    for(;test<999u;++test) {
        source=PERSIAN_JIG{}(source);
        if(!SAME(source,baseline))break;
    }
    if(test!=999u)return {baseline,source,test,0u,false};
    unsigned valid=0u;
    for(;valid<99999u;++valid) {
        source=PERSIAN_JIG{}(source);
        if(!SAME(source,baseline))break;
    }
    return {baseline,source,test,valid,test==999u&&valid==99999u};
}

constexpr auto EXAMPLE=WATCH(THE_ORIGINAL_BIG_BANG_MODEL::OBSERVE(
    THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.sloppy,
    THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.a,
    THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.b,
    THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.c,
    THE_ORIGINAL_BIG_BANG_MODEL::SOURCE_REPLAY.tick));
static_assert(EXAMPLE.invariant);

inline constexpr bool PERSIAN_JIG_IS_ESTABLISHED_SCIENTIFIC_TERM=false;
inline constexpr bool NICE_PROVES_NEW_PHYSICS=false;
inline constexpr bool WATCHING_PROVES_CAUSATION=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace NICE_BIG_BANG
