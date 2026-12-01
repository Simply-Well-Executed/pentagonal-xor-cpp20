// SPDX-License-Identifier: 0BSD
#include "../shared/REJUVINATE.hpp"
#include "../shared/ROP_TIE_KNOT.hpp"
#include "../shared/SMUDGING.hpp"
#include "../shared/SWEATER.hpp"
using S = SWE::SWEATER;
static_assert(S::BOND_CHECK({7,true},{8,true}) == S::INTEGRITY::changed);
static_assert(S::BOND_CHECK({7,true},{7,true}) == S::INTEGRITY::unchanged);
static_assert(S::BOND_CHECK({7,false},{7,true}) == S::INTEGRITY::unknown);
int main() {
    return swe::BiPi(7,7) && swe::BOND::ALARM(7,8) &&
        swe::SMUDGING(7,7,8) ? 0 : 1;
}
