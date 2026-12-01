// SPDX-License-Identifier: 0BSD
#include "../shared/SigmaSwarmingPi.hpp"
#include "../shared/ROP_TIE_KNOT.hpp"
#include "../shared/SMUDGING.hpp"
#include "../shared/SWEATER.hpp"
using S = SWE::SWEATER;
static_assert(S::BOND_CHECK({7,true},{8,true}) == S::INTEGRITY::changed);
static_assert(S::BOND_CHECK({7,true},{7,true}) == S::INTEGRITY::unchanged);
static_assert(S::BOND_CHECK({7,false},{7,true}) == S::INTEGRITY::unknown);
namespace Swarm = swe::SigmaSwarmingPi;
static_assert(Swarm::TERMINAL(Swarm::acron_fixture));
static_assert(Swarm::DEKATANA(Swarm::acron_fixture,
    {true,true,true,false,true,true}) == Swarm::RETIREMENT::hold);
constexpr bool rejoice_check() {
    int count = 0;
    auto cleanup = [&]() noexcept { ++count; };
    {
        swe::REJOIYCE guard{cleanup};
        guard.CLEAN();
        guard.CLEAN();
    }
    if (count != 1) return false;
    {
        swe::REJOIYCE guard{cleanup};
        guard.release();
    }
    if (count != 1) return false;
    const auto route = rejuvinate::REJUVINATE(
        {true,1},{true,1},{true,2},{{true,true,true,true}},
        swe::deca_sigma::run(2.0),cleanup);
    if (route != rejuvinate::route::adopt_branch || count != 2) return false;
    const auto held = rejuvinate::REJUVINATE(
        {true,1},{true,1},{true,2},{{true,true,true,false}},
        swe::deca_sigma::run(2.0),cleanup);
    return held == rejuvinate::route::hold && count == 3;
}
static_assert(rejoice_check());
constexpr bool route_budget_check() {
    swe::routing::TOKEN_POOL pool{8};
    if (!pool.ACQUIRE(3)) return false;
    bool refunded = false;
    auto fngoy = [&]() noexcept { refunded = pool.REFUND(3); };
    {
        swe::REJOIYCE guard{fngoy};
        if (pool.AVAILABLE() != 5 || pool.ACQUIRE(6)) return false;
        guard.ROUTE_OF_LAST_RESORT();
        guard.ROUTE_OF_LAST_RESORT();
    }
    return refunded && pool.AVAILABLE() == 8 &&
        pool.INVARIANT() && !pool.REFUND(1);
}
static_assert(route_budget_check());
constexpr bool foxloxbox_check() {
    using namespace swe::routing;
    FOXLOXBOX<2> box;
    TOKEN_POOL pool{8};
    if (!pool.ACQUIRE(3)) return false;
    unsigned refunds = 0;
    auto fngoy = [&]() noexcept { if (pool.REFUND(3)) ++refunds; };
    {
        swe::REJOIYCE guard{fngoy};
        const auto first = guard.ROUTER(box,{42,1,2});
        const auto next = guard.ROUTER(box,{42,2,1});
        if (first.disposition != DISPOSITION::forward || first.count != 1 ||
            next.disposition != DISPOSITION::forward) return false;
        const auto loop = guard.ROUTER(box,{42,1,3});
        if (loop.disposition != DISPOSITION::loop || loop.count != 2 ||
            pool.AVAILABLE() != 8) return false;
        guard.ROUTE_OF_LAST_RESORT();
    }
    const auto full = box.OBSERVE({43,3,4});
    const auto invalid = box.OBSERVE({0,3,4});
    return refunds == 1 && box.SIZE() == 2 && box.DISCARDED() == 3 &&
        full.disposition == DISPOSITION::full &&
        invalid.disposition == DISPOSITION::invalid;
}
static_assert(foxloxbox_check());
int main() {
    return foxloxbox_check() && route_budget_check() && rejoice_check() && swe::BiPi(7,7) && swe::BOND::ALARM(7,8) &&
        swe::SMUDGING(7,7,8) ? 0 : 1;
}
