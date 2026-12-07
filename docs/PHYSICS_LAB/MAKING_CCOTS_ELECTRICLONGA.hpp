// SPDX-License-Identifier: 0BSD
#pragma once
#include "COREAO.hpp"
namespace MAKING_CCOTS::ELECTRICLONGA {
using U=unsigned long long;
inline constexpr U limit=1000000000ULL;
struct Input {U purchased_wh,delivered_wh,loss_wh,buy_microcurrency_per_wh,avoided_microcurrency_per_wh,other_microcurrency;};
struct Witness {U cost,value;long long net;bool valid;};
// All money in millionths of one currency unit, energy in Wh.
// Other costs must be nonoverlapping for the same cycle.
constexpr Witness evaluate(Input x) noexcept {
 if(!x.purchased_wh||!x.delivered_wh||x.purchased_wh>limit||x.delivered_wh>limit||x.loss_wh>limit||
 x.buy_microcurrency_per_wh>limit||x.avoided_microcurrency_per_wh>limit||x.other_microcurrency>limit||
 !COOKBOOK_PHYSICS::balanced({0,x.purchased_wh,x.delivered_wh,x.loss_wh}))return {};
 const U cost=x.purchased_wh*x.buy_microcurrency_per_wh+x.other_microcurrency;
 const U value=x.delivered_wh*x.avoided_microcurrency_per_wh;
 return {cost,value,static_cast<long long>(value)-static_cast<long long>(cost),true};
}
inline constexpr auto flat=evaluate({100000,85000,15000,270,270,0});
static_assert(flat.valid&&flat.net==-4050000);
inline constexpr auto spread=evaluate({100000,85000,15000,150,350,5000000});
static_assert(spread.valid&&spread.net==9750000);
static_assert(!evaluate({100000,85000,15001,150,350,0}).valid);
// Synthetic scenario only; no actual device, tariff or manufacturing qualification.
inline constexpr bool release_qualified=false;
}
