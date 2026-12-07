// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEFENSE_SAVINGS_AUDIT.hpp"
namespace DEBTFIXER_GATE03 {
using I=long long;using U=unsigned long long;
enum class Area { procurement,compensation,community_care,foreign_assistance };
struct Year {unsigned fy; I gross_outlay_reduction,replacement_cost,transition_cost,lost_receipts; U receipt;};
// All amounts in millions of dollars; gross reduction signed, costs nonnegative.
struct Result {I net;bool valid;};
constexpr bool bound(I x) noexcept {return x>=-10000000&&x<=10000000;}
constexpr Result reconstruct(Area a,const Year (&y)[10]) noexcept {
 if(static_cast<unsigned>(a)>3)return {};
 I net=0;
 for(unsigned i=0;i<10;++i){auto r=y[i];if(r.fy!=2027+i||!r.receipt||!bound(r.gross_outlay_reduction)||!bound(r.replacement_cost)||!bound(r.transition_cost)||!bound(r.lost_receipts)||r.replacement_cost<0||r.transition_cost<0||r.lost_receipts<0)return {};
 net+=r.gross_outlay_reduction-r.replacement_cost-r.transition_cost-r.lost_receipts;}
 return {net,true};
}
constexpr bool fixtures() noexcept {
 Year y[10]{};for(unsigned i=0;i<10;++i)y[i]={2027+i,6000,1000,500,500,1};
 auto r=reconstruct(Area::compensation,y);if(!r.valid||r.net!=40000)return false;
 y[3].receipt=0;return !reconstruct(Area::compensation,y).valid;
}
static_assert(fixtures());
inline constexpr bool original_panels_recovered=false,official_scores_loaded=false,native_verified=false;
// No aggregation across options without independently established overlap rules.
}
