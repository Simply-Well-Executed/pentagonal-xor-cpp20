// SPDX-License-Identifier: 0BSD
#ifndef SWE_REJUVINATE_HPP
#define SWE_REJUVINATE_HPP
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
struct evidence {
    bool exact_diff_reviewed;
    bool conflicts_resolved;
    bool policy_passed;
    bool regression_passed;
    bool ancestry_preserved;
    bool current_head_verified;
};
constexpr bool retire(evidence e) noexcept {
    return e.exact_diff_reviewed && e.conflicts_resolved &&
           e.policy_passed && e.regression_passed &&
           e.ancestry_preserved && e.current_head_verified;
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
