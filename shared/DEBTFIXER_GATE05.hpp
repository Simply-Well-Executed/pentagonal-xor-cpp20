// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEBTFIXER_GATE04.hpp"
#include "PENTALONGA.hpp"
namespace DEBTFIXER_GATE05 {
using I=long long; using U=unsigned long long;
enum class Area { medicare,medicaid,aca_chip,other_medical,credit };
enum class Basis { gross,net };
// Signed changes relative to identical baseline; positive = increase.
// Units are integer cents for synthetic ledger inputs, not CBO rounded estimates.
struct Flow { U receipt,baseline,scenario; unsigned fy; Area area; Basis basis;
 I authority,outlays,offsetting_receipts,revenue,financing_collections; };
inline constexpr I limit=100000000000000000LL;
constexpr bool bounded(I n) noexcept {return n>=-limit&&n<=limit;}
constexpr bool valid(Flow x) noexcept {
 return x.receipt&&x.baseline&&x.scenario&&x.fy>=2026&&x.fy<=2050
 &&static_cast<unsigned>(x.area)<5&&static_cast<unsigned>(x.basis)<2
 &&bounded(x.authority)&&bounded(x.outlays)&&bounded(x.offsetting_receipts)
 &&bounded(x.revenue)&&bounded(x.financing_collections)
 &&(x.basis==Basis::gross||x.offsetting_receipts==0)
 &&(x.area==Area::credit||x.financing_collections==0);
}
struct Result {I authority,net_outlays,revenue,deficit_reduction,financing_collections;bool valid;};
template<unsigned N> constexpr Result reconcile(const Flow (&rows)[N]) noexcept {
 if(N>16)return {};
 Result r{};
 for(unsigned i=0;i<N;++i){
  const auto x=rows[i];if(!valid(x)||x.baseline!=rows[0].baseline||x.scenario!=rows[0].scenario||x.fy!=rows[0].fy)return {};
  for(unsigned j=0;j<i;++j)if(x.receipt==rows[j].receipt)return {};
  r.authority+=x.authority;r.net_outlays+=x.outlays-x.offsetting_receipts;
  r.revenue+=x.revenue;r.financing_collections+=x.financing_collections;
 }
 r.deficit_reduction=r.revenue-r.net_outlays;r.valid=true;return r;
}
struct Panel {U source,baseline,scenario,population_source,timing_source,assumptions_source,interaction_review; I savings2036,debt_gdp2050_basis_points;bool score_present,population_present;};
constexpr bool eligible(Panel p) noexcept {
 return p.source&&p.baseline&&p.scenario&&p.population_source&&p.timing_source&&p.assumptions_source&&p.interaction_review&&p.score_present&&p.population_present;
}
// CBO 2024 historical alternatives, FY2025-2034, published rounded billions.
// Separate from exact-cent ledger and 2026 CRFB baseline. Never sum alternatives.
struct Comparator {I outlay_reduction,revenue_loss,deficit_reduction;};
inline constexpr Comparator cbo_medicaid[4]{{761,19,742},{474,15,459},{907,14,893},{599,11,588}};
constexpr bool comparator_witness() noexcept {
 for(auto x:cbo_medicaid)if(x.outlay_reduction-x.revenue_loss!=x.deficit_reduction)return false;
 return true;
}
static_assert(comparator_witness());
inline constexpr Flow fixture[]{{1,1,1,2036,Area::medicare,Basis::gross,100,-19,2,-1,0},{2,1,1,2036,Area::credit,Basis::net,0,3,0,0,7}};
inline constexpr auto result=reconcile(fixture);
static_assert(result.valid&&result.authority==100&&result.net_outlays==-18&&result.deficit_reduction==17&&result.financing_collections==7);
static_assert(PENTALONGA::WITNESS(17));
inline constexpr Flow duplicate[]{fixture[0],fixture[0]};
static_assert(!reconcile(duplicate).valid);
static_assert(!valid({1,1,1,2036,Area::medicare,Basis::net,0,0,1,0,0}));
static_assert(!eligible({}));
inline constexpr bool crfb_catalog_complete=false,native_verified=false;
}
