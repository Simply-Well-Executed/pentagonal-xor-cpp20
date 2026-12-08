// SPDX-License-Identifier: 0BSD
#pragma once
#include "REELNATIVE_MULTIPLEX.hpp"
namespace REELNATIVE_OPTICAL {
using U=unsigned long long;
inline constexpr U MAX=~0ULL;
// Project-local grid arithmetic. No claim of equipment support or ITU conformance.
enum class DOMAIN {CWDM_WAVELENGTH_PM,DWDM_FREQUENCY_HZ};
struct GRID {DOMAIN domain;U first,spacing,count;};
struct CHANNEL {DOMAIN domain;U coordinate;bool valid;};
constexpr bool VALID(GRID g) noexcept {
 return (g.domain==DOMAIN::CWDM_WAVELENGTH_PM||g.domain==DOMAIN::DWDM_FREQUENCY_HZ)
  &&g.first&&g.spacing&&g.count&&(g.count-1)<=(MAX-g.first)/g.spacing;
}
constexpr CHANNEL YAN(GRID g,U index) noexcept {
 if(!VALID(g)||index>=g.count)return {};
 return {g.domain,g.first+index*g.spacing,true};
}
struct INDEX {U value;bool valid;};
constexpr INDEX YIN(GRID g,CHANNEL c) noexcept {
 if(!VALID(g)||!c.valid||c.domain!=g.domain||c.coordinate<g.first)return {};
 U delta=c.coordinate-g.first;
 if(delta%g.spacing||delta/g.spacing>=g.count)return {};
 return {delta/g.spacing,true};
}
// Illustrative grids, not provisioned capacity or a certified equipment plan.
inline constexpr GRID CWDM{DOMAIN::CWDM_WAVELENGTH_PM,1271000,20000,18};
inline constexpr GRID DWDM{DOMAIN::DWDM_FREQUENCY_HZ,191300000000000ULL,50000000000ULL,80};
constexpr bool ROUNDTRIP(GRID g) noexcept {
 if(!VALID(g)||g.count>1024)return false;
 for(U i=0;i<g.count;++i){auto r=YIN(g,YAN(g,i));if(!r.valid||r.value!=i)return false;}
 return !YAN(g,g.count).valid;
}
static_assert(ROUNDTRIP(CWDM)&&ROUNDTRIP(DWDM));
static_assert(!VALID({DOMAIN::DWDM_FREQUENCY_HZ,MAX,1,2}));
static_assert(!YIN(CWDM,{DOMAIN::DWDM_FREQUENCY_HZ,1271000,true}).valid);
}
