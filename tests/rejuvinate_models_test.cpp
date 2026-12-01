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
int main() {
    return rejoice_check() && swe::BiPi(7,7) && swe::BOND::ALARM(7,8) &&
        swe::SMUDGING(7,7,8) ? 0 : 1;
}
