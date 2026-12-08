// SPDX-License-Identifier: 0BSD
#pragma once
#include "COREAO.hpp"
#include "../FEDRESERVEWIFIHOTSPOT/ECONOMY_SIGMA_Q.hpp"
namespace MAKING_CCOTS::LIGHTLONGA {
using U=unsigned long long;
inline constexpr U limit=1000000000ULL;
// Same service window, good delivered bits and receiver service requirements.
// Energy in microjoules, money in microcurrency units, tariff in
// microcurrency per joule. Optical ledger is nested, never added to wall energy.
struct System {U wall_uj,optical_in_uj,optical_out_uj,optical_loss_uj,good_bits;};
struct Input {System baseline,candidate;U tariff_microcurrency_per_joule,incremental_cost_microcurrency;};
struct Witness {long long saved_uj;long long net_numerator;U net_denominator;bool energy_threshold,valid;};
constexpr bool valid(System s) noexcept {
 return s.wall_uj&&s.good_bits&&s.wall_uj<=limit&&s.good_bits<=limit&&
 s.optical_in_uj<=s.wall_uj&&s.optical_out_uj&&s.optical_out_uj<=limit&&s.optical_loss_uj<=limit&&
 COOKBOOK_PHYSICS::balanced({0,s.optical_in_uj,s.optical_out_uj,s.optical_loss_uj});
}
constexpr Witness evaluate(Input x) noexcept {
 if(!valid(x.baseline)||!valid(x.candidate)||x.baseline.good_bits!=x.candidate.good_bits||
 x.tariff_microcurrency_per_joule>limit||x.incremental_cost_microcurrency>limit)return {};
 const long long saved=static_cast<long long>(x.baseline.wall_uj)-static_cast<long long>(x.candidate.wall_uj);
 const long long net=saved*static_cast<long long>(x.tariff_microcurrency_per_joule)-1000000LL*static_cast<long long>(x.incremental_cost_microcurrency);
 return {saved,net,1000000ULL,saved>=0&&ECONOMY_COREAO::SIGMA_Q::admission({static_cast<U>(saved),x.baseline.wall_uj}),true};
}
inline constexpr System baseline{1000000,100000,50000,50000,1000000000};
inline constexpr System candidate{800000,100000,50000,50000,1000000000};
inline constexpr auto w=evaluate({baseline,candidate,100,10});
static_assert(w.valid&&w.saved_uj==200000&&w.net_numerator==10000000&&w.energy_threshold);
static_assert(!evaluate({baseline,{800000,100000,50000,50001,1000000000},100,10}).valid);
static_assert(!evaluate({baseline,{800000,100000,50000,50000,999999999},100,10}).valid);
static_assert(evaluate({baseline,candidate,100,30}).net_numerator<0);
static_assert(!evaluate({baseline,baseline,100,0}).energy_threshold);
// Synthetic fixtures. External laser, drivers, receiver, DSP and cooling must
// be inside wall-energy boundary. Equal good bits alone does not establish
// equal BER, latency, reach or reliability. No observed-data qualification.
// No logarithmic conversion or rounding inside exact ledger.
inline constexpr bool release_qualified=false;
}
