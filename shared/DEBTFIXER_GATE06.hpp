// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEBTFIXER_GATE05.hpp"
namespace DEBTFIXER_GATE06 {
using I=long long; using U=unsigned long long;
inline constexpr I limit=100000000000000000LL;
constexpr bool bounded(I n) noexcept {return n>=0&&n<=limit;}
// Exact cents; synthetic inputs, not rounded published projections.
enum class Fund { oasi,di };
struct Ledger {U receipt,baseline,scenario; unsigned year; Fund fund;
 I opening,external_income,internal_income,scheduled,paid,administration;};
struct Balance {I closing,unpaid,external_balance;bool valid;};
constexpr Balance reconcile(Ledger x) noexcept {
 if(!x.receipt||!x.baseline||!x.scenario||x.year<2026||x.year>2100
 ||static_cast<unsigned>(x.fund)>1||!bounded(x.opening)||!bounded(x.external_income)
 ||!bounded(x.internal_income)||!bounded(x.scheduled)||!bounded(x.paid)
 ||!bounded(x.administration)||x.paid>x.scheduled)return {};
 const I closing=x.opening+x.external_income+x.internal_income-x.paid-x.administration;
 if(closing<0)return {};
 return {closing,x.scheduled-x.paid,x.external_income-x.paid-x.administration,true};
}
struct Pair {Balance oasi,di;I external_balance,unpaid;bool valid;};
constexpr Pair separate(Ledger a,Ledger b) noexcept {
 if(a.fund!=Fund::oasi||b.fund!=Fund::di||a.receipt==b.receipt
 ||a.baseline!=b.baseline||a.scenario!=b.scenario||a.year!=b.year)return {};
 auto x=reconcile(a);auto y=reconcile(b);
 if(!x.valid||!y.valid)return {};
 return {x,y,x.external_balance+y.external_balance,x.unpaid+y.unpaid,true};
}
// Unified budget delta must be independently scored; do not use reserve changes.
struct Score {U source,baseline,scenario,interaction_review,population_review;
 I external_revenue_delta,external_outlay_delta;bool present;};
constexpr bool eligible(Score s) noexcept {
 return s.source&&s.baseline&&s.scenario&&s.interaction_review&&s.population_review
 &&s.present&&s.external_revenue_delta>=-limit&&s.external_revenue_delta<=limit
 &&s.external_outlay_delta>=-limit&&s.external_outlay_delta<=limit;
}
constexpr bool deficit_reduction(Score s,I& out) noexcept {
 if(!eligible(s))return false;
 out=s.external_revenue_delta-s.external_outlay_delta;return true;
}
// SSA 2026 intermediate projection; rounded billions, percentages, calendar years.
inline constexpr I projected_income_billion=1493,projected_cost_billion=1697;
inline constexpr unsigned oasi_depletion=2032,oasi_payable_percent=78,
 combined_depletion=2034,combined_payable_percent=83,di_horizon=2100,
 combined_actuarial_shortfall_basis_points=424;
// CBO Dec 2024 historical FY2025-2034 alternatives, rounded billions.
inline constexpr I cbo_retirement_age=95,cbo_taxable_max_alternatives[2]{728,1427};
static_assert(projected_cost_billion-projected_income_billion==204);
inline constexpr Ledger a{1,1,1,2036,Fund::oasi,10,20,5,40,30,2};
inline constexpr Ledger b{2,1,1,2036,Fund::di,50,10,3,5,5,1};
inline constexpr auto pair=separate(a,b);
static_assert(pair.valid&&pair.oasi.closing==3&&pair.di.closing==57
 &&pair.unpaid==10&&pair.external_balance==-8);
static_assert(!separate(a,a).valid);
static_assert(!eligible({}));
static_assert(PENTALONGA::WITNESS(10));
consteval bool score_witness(){
 I out=99;
 return !deficit_reduction({},out)&&out==99
 &&deficit_reduction({1,1,1,1,1,7,-3,true},out)&&out==10;
}
static_assert(score_witness());
inline constexpr bool crfb_catalog_complete=false,native_verified=false;
}
