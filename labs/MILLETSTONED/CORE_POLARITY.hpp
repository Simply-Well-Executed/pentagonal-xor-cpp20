#pragma once
// SPDX-License-Identifier: 0BSD
#include "DASH_BOTCH.hpp"
#include "CROSS_HASH.hpp"
#include "ECONOMICS.hpp"
#include "AQUAPHORE.hpp"
#include "ECOLOGY.hpp"
namespace milletstoned {
// User-directed topology: DASH BOTCH = CORE; COREAO reconciles
// YIN = ECONOMICS and YANG = AQUAPHORE. No physical equivalence implied.
struct CoreaoPolarity {
 Fraction core;
 Fraction yin;
 Fraction yang;
};
constexpr bool coreao_polarity(Fraction squared_core,
 long long economic_quantity, Allocation yin_kind,
 long long water_quantity, Aquaphore yang_kind,
 CoreaoPolarity& out) {
 CoreaoPolarity candidate{};
 if(!dash_botch(squared_core,candidate.core)) return false;
 if(!portion(economic_quantity,yin_kind,candidate.yin)) return false;
 if(!water_portion(water_quantity,yang_kind,candidate.yang)) return false;
 out=candidate;
 return true;
}
// Quantities remain independent; do not add economic units to water units.
// Failed operations do not publish partial results.
constexpr bool coreao_polarity_witness() {
 Fraction squared{};
 if(!cross_hash({49,5},{5,49},squared)) return false;
 CoreaoPolarity p{};
 if(!coreao_polarity(squared,90,Allocation::medium,
  180,Aquaphore::big,p)) return false;
 if(p.core.n!=49||p.core.d!=5||p.yin.n!=90||p.yin.d!=3||
  p.yang.n!=180||p.yang.d!=4) return false;
 if(coreao_polarity({2,1},90,Allocation::medium,180,Aquaphore::big,p)) return false;
 return p.core.n==49&&p.core.d==5&&p.yin.n==90&&p.yang.n==180;
}
static_assert(coreao_polarity_witness());
}
