// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEBTFIXER_AUDIT.hpp"
namespace DEFENSE_SAVINGS_AUDIT {
using I=long long; using U=unsigned long long;
struct Claim {unsigned id; I magnitude_billion; unsigned effect_percent; bool savings; bool panel_known;};
inline constexpr Claim funding[]{ {1,1150,9,true,true},{2,680,5,true,true} };
struct Year {unsigned fy; I baseline_million,policy_million;bool present;};
struct Result {I authority_savings_million;bool valid;};
// FY2027-2036 inclusive; no conversion of appropriations into outlays.
constexpr Result reconstruct(const Year (&y)[10]) noexcept {
 I total=0;
 for(unsigned i=0;i<10;++i){auto a=y[i];if(!a.present||a.fy!=2027+i||a.baseline_million<0||a.policy_million<0||a.baseline_million>10000000||a.policy_million>10000000)return {};total+=a.baseline_million-a.policy_million;}
 return {total,true};
}
constexpr bool test() noexcept {
 Year y[10]{};for(unsigned i=0;i<10;++i)y[i]={2027+i,1010000,900000,true};
 auto r=reconstruct(y);if(!r.valid||r.authority_savings_million!=1100000)return false;
 y[5].present=false;return !reconstruct(y).valid;
}
static_assert(test());
inline constexpr bool official_baseline_loaded=false,outlay_verified=false,native_verified=false;
// The two funding options are mutually exclusive. No stacking with personnel
// or procurement savings absent a documented overlap adjustment.
}
