// SPDX-License-Identifier: 0BSD
#ifndef SWE_REJUVINATE_HPP
#define SWE_REJUVINATE_HPP
#include "coreao.hpp"
#include "COMMON_LAW.hpp"
#include "recovery.hpp"
#include "QuadPiSigma.hpp"
#include "REJOIYCE.hpp"
namespace rejuvinate {
enum class route : unsigned char { retain_main, adopt_branch, identical, hold };
struct witness {
    bool present;
    unsigned long long identity;
};
constexpr bool equal(witness a, witness b) noexcept {
    return a.present == b.present && (!a.present || a.identity == b.identity);
}
// Identity must be assigned by the caller after exact content comparison;
// a truncated hash alone is not sufficient evidence.
constexpr route mudge(witness base, witness main, witness branch) noexcept {
    if (equal(main, branch)) return route::identical;
    if (equal(branch, base)) return route::retain_main;
    if (equal(main, base)) return route::adopt_branch;
    return route::hold;
}
// MUDGE requires QuadPiSigma, not merely a three-way classification.
constexpr route MUDGE(witness base, witness main, witness branch,
                      QuadPiSigma::Witness gates) noexcept {
    return QuadPiSigma::VALIDATE(gates) ? mudge(base,main,branch) : route::hold;
}
struct recovery_center {
    using O = RECOVERY::PYRAMID::CORE;
    QuadPiSigma::Witness VALIDATE;
};
// VERB: validate recovery center, audit forward/reverse/Z-fold with COREAO,
// then reconcile. The scalar audit is supplementary, never content identity.
constexpr route REJUVINATE(witness base, witness main, witness branch,
                           recovery_center recovery,
                           const swe::deca_sigma::Trace& trace) noexcept {
    if (!QuadPiSigma::VALIDATE(recovery.VALIDATE)) return route::hold;
    if (!swe::coreao::inspect(trace).passed()) return route::hold;
    return MUDGE(base,main,branch,recovery.VALIDATE);
}
static_assert(MUDGE({true,1},{true,1},{true,2},{true,true,true,false}) == route::hold);
static_assert(MUDGE({true,1},{true,1},{true,2},{true,true,true,true}) == route::adopt_branch);
static_assert(REJUVINATE({true,1},{true,1},{true,2},{{true,true,true,true}},swe::deca_sigma::run(2.0)) == route::adopt_branch);
// Resource-owning callers supply a nonthrowing finalizer; the pure verb stays pure.
template<class Cleanup>
requires requires(Cleanup& fngoy) { { fngoy() } noexcept; }
constexpr route REJUVINATE(witness base, witness main, witness branch,
                           recovery_center recovery,
                           const swe::deca_sigma::Trace& trace,
                           Cleanup& cleanup) noexcept {
    swe::REJOIYCE guard{cleanup};
    return REJUVINATE(base,main,branch,recovery,trace);
}
struct evidence {
    bool exact_diff_reviewed;
    bool conflicts_resolved;
    bool policy_passed;
    bool regression_passed;
    bool ancestry_preserved;
    bool current_head_verified;
};
constexpr bool retire(evidence e) noexcept {
    return COMMON_LAW::ALL([&]() noexcept {return e.exact_diff_reviewed;},[&]() noexcept {return e.conflicts_resolved;},[&]() noexcept {return e.policy_passed;},[&]() noexcept {return e.regression_passed;},[&]() noexcept {return e.ancestry_preserved;},[&]() noexcept {return e.current_head_verified;});
}
static_assert(mudge({true,1},{true,2},{true,1}) == route::retain_main);
static_assert(mudge({true,1},{true,1},{true,2}) == route::adopt_branch);
static_assert(mudge({true,1},{true,2},{true,2}) == route::identical);
static_assert(mudge({true,1},{true,2},{true,3}) == route::hold);
static_assert(mudge({true,1},{false,0},{true,2}) == route::hold);
static_assert(!retire({true,true,true,false,true,true}));
static_assert(retire({true,true,true,true,true,true}));
}
#endif
