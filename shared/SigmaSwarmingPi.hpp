// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
#include "REJUVINATE.hpp"
namespace swe::SigmaSwarmingPi {
using Route = rejuvinate::route;
struct NOTCH final {
    rejuvinate::witness base, main, branch;
    rejuvinate::recovery_center recovery;
};
struct ACRON final {
    bool terminal;
    Route route;
    rejuvinate::witness seed;
};
constexpr ACRON BiDi(NOTCH n, const deca_sigma::Trace& forward,
                     const deca_sigma::Trace& reverse) noexcept {
    const auto a = rejuvinate::REJUVINATE(n.base,n.main,n.branch,n.recovery,forward);
    const auto b = rejuvinate::REJUVINATE(n.base,n.branch,n.main,n.recovery,reverse);
    const auto mirrored = b == Route::retain_main ? Route::adopt_branch :
                          b == Route::adopt_branch ? Route::retain_main : b;
    if (a == Route::hold || a != mirrored) return {false,Route::hold,{}};
    return {true,a,a == Route::adopt_branch ? n.branch : n.main};
}
// Terminal only: no implicit recursion, branch creation or remote mutation.
constexpr bool TERMINAL(ACRON a) noexcept { return a.terminal; }
// DEKATANA is a retirement recommendation, not a branch deletion.
// A logical terminal does not by itself establish repository qualification.
enum class RETIREMENT : unsigned char { hold, review };
constexpr RETIREMENT DEKATANA(ACRON a, rejuvinate::evidence e) noexcept {
    return COMMON_LAW::ALL([&]() noexcept {return TERMINAL(a);},[&]() noexcept {return a.route != Route::hold;},[&]() noexcept {return rejuvinate::retire(e);})
        ? RETIREMENT::review : RETIREMENT::hold;
}
constexpr NOTCH example{{true,1},{true,1},{true,2},{{true,true,true,true}}};
static_assert(TERMINAL(BiDi(example,deca_sigma::run(2.0),deca_sigma::run(-9.0))));
static_assert(BiDi(example,deca_sigma::run(2.0),deca_sigma::run(-9.0)).seed.identity == 2);
static_assert(!TERMINAL(BiDi(example,deca_sigma::run(2.0),deca_sigma::run(0.0))));
constexpr auto acron_fixture = BiDi(example,deca_sigma::run(2.0),deca_sigma::run(-9.0));
static_assert(DEKATANA(acron_fixture,{true,true,true,true,true,true}) == RETIREMENT::review);
static_assert(DEKATANA(acron_fixture,{true,true,true,false,true,true}) == RETIREMENT::hold);
static_assert(DEKATANA(acron_fixture,{true,true,true,true,false,true}) == RETIREMENT::hold);
static_assert(DEKATANA(acron_fixture,{true,true,true,true,true,false}) == RETIREMENT::hold);
static_assert(DEKATANA({false,Route::hold,{}},{true,true,true,true,true,true}) == RETIREMENT::hold);

}
