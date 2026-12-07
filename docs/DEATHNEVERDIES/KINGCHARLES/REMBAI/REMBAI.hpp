// SPDX-License-Identifier: 0BSD
#pragma once
namespace REMBAI {
enum class Carriage : unsigned char { energy, industrial, precious,
 critical, grain, agriculture, forestry, chemical, animal };
struct Surplus { unsigned long long production, needs, reserves; bool verified; };
struct Quantity { unsigned long long value; bool valid; };
constexpr Quantity available(Surplus s) noexcept {
 if(!s.verified) return {0,false};
 if(s.needs>=s.production) return {0,true};
 const auto left=s.production-s.needs;
 return {s.reserves>=left?0:left-s.reserves,true};
}
struct Scenario { long long baseline_bp, commodity_bp, cost_bp;
 unsigned allocation_bp; bool verified; };
struct Result { long long numerator; unsigned denominator; bool valid; };
// Incremental return in basis points, exact rational.
// Cost is incremental per unit of commodity sleeve.
constexpr Result compare(Scenario s) noexcept {
 if(!s.verified || s.allocation_bp>10000 ||
 s.baseline_bp< -1000000 || s.baseline_bp>1000000 ||
 s.commodity_bp< -1000000 || s.commodity_bp>1000000 ||
 s.cost_bp<0 || s.cost_bp>1000000) return {0,1,false};
 return {1LL*s.allocation_bp*(s.commodity_bp-s.baseline_bp-s.cost_bp),10000,true};
}
static_assert(available({100,70,20,true}).value==10);
static_assert(!available({100,70,20,false}).valid);
static_assert(compare({200,1000,200,2000,true}).numerator==1200000);
static_assert(compare({200,-1000,200,2000,true}).numerator==-2800000);
static_assert(compare({200,400,200,2000,true}).numerator==0);
}
