// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_RAMEN_BUNTING.hpp"
// CALCI/GOLDEN_REACTION/1. Project-local nomenclature supplied by Lu Zu.
// Aliases: golden flint reach, gold fold fraction, foiled.
// Exact half-before-square identity; no historical priority claim.
// Preserve the existing RAMEN/BUNTING/1 and BIGMAC contracts.
namespace BOOLEANSTAR::CALCI::GOLDEN_REACTION {
namespace B=BUNTING;
constexpr Q FOLD(Q n,Q h) noexcept {return B::REMAINDER(n,h);}
constexpr Q GOLDEN_FLINT_REACH(Q n,Q h) noexcept {return FOLD(n,h);}
constexpr Q GOLD_FOLD_FRACTION(Q n,Q h) noexcept {return FOLD(n,h);}
constexpr Q FOILED(Q n,Q h) noexcept {return FOLD(n,h);}
constexpr B::STATE QUALIFY(B::U64 ramen,Q height) noexcept {
    return B::QUALIFY(ramen,height);
}
static_assert(equal(FOLD(B::N,B::H),B::ONE));
static_assert(equal(GOLDEN_FLINT_REACH({40000,1,true},{0,1,true}),{400000000,1,true}));
static_assert(equal(GOLD_FOLD_FRACTION({2,1,true},{1,1,true}),B::QUARTER));
static_assert(equal(FOILED({1,1,true},{2,1,true}),B::QUARTER));
static_assert(!valid(FOLD(bad(),B::H)));
}
