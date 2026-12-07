// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEBTFIXER.hpp"
namespace DEBTFIXER_AUDIT {
using I=long long;using U=unsigned long long;
enum class Status { hold, structural_match, difference };
struct Claim {DEBTFIXER::Page page; U option,source,baseline,panel; unsigned end_year; I savings_million; unsigned debt_gdp_effect_bp; bool direction_known;};
struct Reconstruction {U option,baseline,receipt; unsigned end_year; I savings_million; bool independently_verified;};
constexpr Status compare(Claim c,Reconstruction r) noexcept {
 if(static_cast<unsigned>(c.page)>6||!c.option||!c.source||!c.baseline||!c.panel||!c.direction_known||!c.end_year||!r.independently_verified||!r.receipt||c.option!=r.option||c.baseline!=r.baseline||c.end_year!=r.end_year)return Status::hold;
 return c.savings_million==r.savings_million?Status::structural_match:Status::difference;
}
// Scenario only: linear year-end cuts 2027-2035, full cut in 2036.
// Person-year denominator 18 accounts for midpoint exposure during phase-in.
struct Phase {U person_year_n,denominator;};
constexpr Phase active_phase(U baseline,unsigned cut_bp) noexcept {
 if(!baseline||baseline>10000000||cut_bp>10000)return {};
 return {baseline*cut_bp*99ULL,180000ULL};
}
// 9 ramp years average half of target plus one full year = 5.5 target years.
static_assert(active_phase(1300000,1000).person_year_n/180000==715000);
inline constexpr Claim military{DEBTFIXER::Page::defense,1,1,0,1,2036,890000,500,true};
static_assert(compare(military,{})==Status::hold);
inline constexpr bool native_verified=false,full_catalog_recovered=false;
}
