// SPDX-License-Identifier: 0BSD
#pragma once
#include "COREAO.hpp"
#include "../FEDRESERVEWIFIHOTSPOT/ECONOMY_SIGMA_Q.hpp"
namespace MAKING_CCOTS::COOLLONGA {
using U=unsigned long long;
inline constexpr U limit=1000000000ULL;
struct System {U input_wh,useful_wh,heat_wh,aux_wh;};
struct Input {System baseline,candidate;U tariff_microcurrency_per_wh,incremental_cost_microcurrency;};
struct Witness {long long saved_wh,net_microcurrency;U baseline_total_wh,candidate_total_wh;bool energy_threshold,valid;};
constexpr bool valid(System s) noexcept {
 return s.input_wh&&s.useful_wh&&s.input_wh<=limit&&s.useful_wh<=limit&&s.heat_wh<=limit&&s.aux_wh<=limit&&
 COOKBOOK_PHYSICS::balanced({0,s.input_wh,s.useful_wh,s.heat_wh});
}
constexpr Witness evaluate(Input x) noexcept {
 if(!valid(x.baseline)||!valid(x.candidate)||x.baseline.useful_wh!=x.candidate.useful_wh||
 x.tariff_microcurrency_per_wh>limit||x.incremental_cost_microcurrency>limit)return {};
 const U b=x.baseline.input_wh+x.baseline.aux_wh,c=x.candidate.input_wh+x.candidate.aux_wh;
 const long long saved=static_cast<long long>(b)-static_cast<long long>(c);
 const long long net=saved*static_cast<long long>(x.tariff_microcurrency_per_wh)-static_cast<long long>(x.incremental_cost_microcurrency);
 const bool gate=saved>=0&&ECONOMY_COREAO::SIGMA_Q::admission({static_cast<U>(saved),b});
 return {saved,net,b,c,gate,true};
}
inline constexpr System baseline{960000,912000,48000,12000};
inline constexpr System candidate{950000,912000,38000,9000};
inline constexpr auto test=evaluate({baseline,candidate,270,2000000});
static_assert(test.valid&&test.saved_wh==13000&&test.net_microcurrency==1510000&&test.energy_threshold);
static_assert(!evaluate({baseline,{950000,912001,38000,9000},270,0}).valid);
static_assert(!evaluate({baseline,baseline,270,0}).energy_threshold);
static_assert(evaluate({baseline,candidate,270,4000000}).net_microcurrency<0);
// Auxiliary energy must be separately metered and not included in converter input.
// Equal useful output is necessary, not proof of equal reliability or service.
// Energy-saving ratio is exploratory, not a validated economic FUSION score.
inline constexpr bool release_qualified=false;
}
