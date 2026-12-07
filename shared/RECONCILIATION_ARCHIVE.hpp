// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEBTFIXER.hpp"
namespace RECONCILIATION_ARCHIVE {
using I=long long; using U=unsigned long long;
struct Law {unsigned congress,number,date; const char* bill; const char* title; const char* source;};
inline constexpr Law laws[8]{
{119,98,20260610,"S.2","Secure America Act","https://www.govinfo.gov/app/details/PLAW-119publ98"},
{119,21,20250704,"H.R.1","One Big Beautiful Bill Act","https://www.govinfo.gov/app/details/PLAW-119publ21"},
{117,169,20220816,"H.R.5376","Inflation Reduction Act","https://www.govinfo.gov/app/details/PLAW-117publ169"},
{117,2,20210311,"H.R.1319","American Rescue Plan Act","https://www.govinfo.gov/app/details/PLAW-117publ2"},
{115,97,20171222,"H.R.1","Tax Cuts and Jobs Act","https://www.govinfo.gov/app/details/PLAW-115publ97"},
{111,152,20100330,"H.R.4872","Health Care and Education Reconciliation Act","https://www.govinfo.gov/app/details/PLAW-111publ152"},
{110,84,20070927,"H.R.2669","College Cost Reduction and Access Act","https://www.govinfo.gov/app/details/PLAW-110publ84"},
{109,222,20060517,"H.R.4297","Tax Increase Prevention and Reconciliation Act","https://www.govinfo.gov/app/details/PLAW-109publ222"}};
struct Score {unsigned law_index,first_fy,last_fy; U receipt,baseline,version; I revenue_delta,outlay_delta; bool present;};
struct Effect {I deficit_delta;bool valid;};
constexpr Effect effect(Score s) noexcept {
 if(!s.present||s.law_index>=8||!s.receipt||!s.baseline||!s.version||s.first_fy<1900||s.last_fy<s.first_fy||s.last_fy>2200||s.revenue_delta< -1000000000LL||s.revenue_delta>1000000000LL||s.outlay_delta< -1000000000LL||s.outlay_delta>1000000000LL)return {};
 return {s.outlay_delta-s.revenue_delta,true};
}
constexpr bool fixtures() noexcept {
 for(unsigned i=1;i<8;++i)if(laws[i-1].date<=laws[i].date)return false;
 auto e=effect({0,2026,2035,1,1,1,20,50,true});
 return e.valid&&e.deficit_delta==30&&!effect({}).valid;
}
static_assert(fixtures());
// Scores are externally supplied window totals in billions of dollars,
// not annualized inputs; never automatically apply as DEBTFIXER annual knobs.
// No official estimates loaded. Law enactment is not evidence of realized effects.
inline constexpr bool official_scores_loaded=false,native_verified=false;
}
