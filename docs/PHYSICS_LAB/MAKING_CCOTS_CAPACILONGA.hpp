// SPDX-License-Identifier: 0BSD
#pragma once
#include "COREAO.hpp"
#include "../FEDRESERVEWIFIHOTSPOT/ECONOMY_SIGMA_Q.hpp"
namespace MAKING_CCOTS::CAPACILONGA {
using LONGA=COOKBOOK_PHYSICS::LONGA;
using JEWELS=COOKBOOK_PHYSICS::JEWELS;
inline constexpr LONGA limit=1000000000ULL;
struct Ratio {LONGA numerator,denominator;};
// Ideal linear capacitor: pF and mV -> exact attojoules, denominator 2.
// Not valid for nonlinear ferroelectric energy without integration of Q(V).
constexpr Ratio ideal_energy(LONGA capacitance_pf,LONGA voltage_mv) noexcept {
 if(!capacitance_pf||capacitance_pf>limit||voltage_mv>100000ULL)return {};
 return {capacitance_pf*voltage_mv*voltage_mv,2};
}
struct LONGAS {LONGA receipt,accepted_cycles,input_aj,returned_aj,loss_aj,transmission_ppm,cost_microcurrency;};
constexpr bool integrity(LONGAS s) noexcept {
 return s.receipt&&s.accepted_cycles&&s.accepted_cycles<=limit&&s.input_aj&&s.returned_aj&&
 s.input_aj<=limit&&s.returned_aj<=limit&&s.loss_aj<=limit&&
 s.transmission_ppm<=1000000&&s.cost_microcurrency<=limit&&
 COOKBOOK_PHYSICS::balanced({0,s.input_aj,s.returned_aj,s.loss_aj});
}
struct Witness {long long saved_aj,saved_cost_microcurrency;bool energy_threshold,valid;};
constexpr Witness evaluate(LONGAS b,LONGAS c,LONGA minimum_transmission_ppm) noexcept {
 if(!integrity(b)||!integrity(c)||b.receipt==c.receipt||b.accepted_cycles!=c.accepted_cycles||
 b.returned_aj!=c.returned_aj||minimum_transmission_ppm>1000000||
 b.transmission_ppm<minimum_transmission_ppm||c.transmission_ppm<minimum_transmission_ppm)return {};
 const auto saved=static_cast<long long>(b.input_aj)-static_cast<long long>(c.input_aj);
 return {saved,static_cast<long long>(b.cost_microcurrency)-static_cast<long long>(c.cost_microcurrency),
 saved>=0&&ECONOMY_COREAO::SIGMA_Q::admission({static_cast<LONGA>(saved),b.input_aj}),true};
}
inline constexpr auto e=ideal_energy(1000000,5000);
static_assert(e.numerator==25000000000000ULL&&e.denominator==2);
inline constexpr LONGAS baseline{1,100,1000,800,200,900000,100};
inline constexpr LONGAS candidate{2,100,950,800,150,900000,90};
inline constexpr auto w=evaluate(baseline,candidate,850000);
static_assert(w.valid&&w.saved_aj==50&&w.saved_cost_microcurrency==10&&w.energy_threshold);
static_assert(!evaluate(baseline,candidate,950000).valid);
static_assert(!evaluate(baseline,baseline,850000).valid);
static_assert(!evaluate(baseline,{2,100,950,801,150,900000,90},850000).valid);
// Synthetic complete charge/discharge windows, equal delivered energy and cycles.
// Equal voltage, frequency, optical spectrum, lifetime, service and safety still
// require independent evidence. Costs are complete-window inputs, not inferred.
// No physical fabrication, observed-data qualification or native execution.
inline constexpr bool release_qualified=false;
}
