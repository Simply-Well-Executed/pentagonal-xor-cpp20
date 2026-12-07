// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEBTFIXER_GATE03.hpp"
namespace DEBTFIXER_GATE04 {
using I=long long;
struct Year {unsigned fy; I authority,outlays;};
// CBO December 2024 option 60934; positive reductions, billions of dollars.
// Published rounded annual values retained separately from published totals.
inline constexpr Year cbo[10]{{2025,0,0},{2026,41,13},{2027,43,30},{2028,43,36},{2029,44,39},{2030,45,41},{2031,46,43},{2032,47,44},{2033,48,46},{2034,49,47}};
inline constexpr I published_authority=406,published_outlays=339;
struct Result {I authority,outlays;bool valid;};
constexpr Result sum(const Year (&y)[10]) noexcept {
 Result r{};
 for(unsigned i=0;i<10;++i){if(y[i].fy!=2025+i||y[i].authority<0||y[i].outlays<0||y[i].authority>1000000||y[i].outlays>1000000)return {};r.authority+=y[i].authority;r.outlays+=y[i].outlays;}
 r.valid=true;return r;
}
inline constexpr auto reconstructed=sum(cbo);
static_assert(reconstructed.valid&&reconstructed.authority==406&&reconstructed.outlays==339);
enum class Area {education,housing,transportation,agriculture,administration};
struct Panel {Area area;unsigned long long source,baseline,receipt;bool complete;};
constexpr bool eligible(Panel p) noexcept {return static_cast<unsigned>(p.area)<5&&p.source&&p.baseline&&p.receipt&&p.complete;}
static_assert(!eligible({Area::education,1,0,0,false}));
inline constexpr bool crfb_catalog_complete=false,native_verified=false;
// CBO comparator only; no automatic transfer to CRFB 2036 estimates.
}
