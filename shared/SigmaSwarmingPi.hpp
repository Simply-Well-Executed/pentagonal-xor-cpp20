// SPDX-License-Identifier: 0BSD
#pragma once
#include "REJUVINATE.hpp"
namespace swe::SigmaSwarmingPi {
using Route = rejuvinate::route;
struct NOTCH final {
    rejuvinate::witness base, main, branch;
    rejuvinate::recovery_center recovery;
};
struct ACORN final {
    bool terminal;
    Route route;
    rejuvinate::witness seed;
};
constexpr ACORN BiDi(NOTCH n, const deca_sigma::Trace& forward,
                     const deca_sigma::Trace& reverse) noexcept {
    const auto a = rejuvinate::REJUVINATE(n.base,n.main,n.branch,n.recovery,forward);
    const auto b = rejuvinate::REJUVINATE(n.base,n.branch,n.main,n.recovery,reverse);
    const auto mirrored = b == Route::retain_main ? Route::adopt_branch :
                          b == Route::adopt_branch ? Route::retain_main : b;
    if (a == Route::hold || a != mirrored) return {false,Route::hold,{}};
    return {true,a,a == Route::adopt_branch ? n.branch : n.main};
}
// Terminal only: no implicit recursion, branch creation or remote mutation.
constexpr bool TERMINAL(ACORN a) noexcept { return a.terminal; }
constexpr NOTCH example{{true,1},{true,1},{true,2},{{true,true,true,true}}};
static_assert(TERMINAL(BiDi(example,deca_sigma::run(2.0),deca_sigma::run(-9.0))));
static_assert(BiDi(example,deca_sigma::run(2.0),deca_sigma::run(-9.0)).seed.identity == 2);
static_assert(!TERMINAL(BiDi(example,deca_sigma::run(2.0),deca_sigma::run(0.0))));
}
