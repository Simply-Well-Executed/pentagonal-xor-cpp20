/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
// Small-signal plane traveling wave, homogeneous inviscid fluid, not a field solver.
namespace GLONASS::BIOFIZZ::FLEC_R06::ACOUSTICS {
enum class MEDIUM:unsigned {AIR,WATER,OTHER_FLUID};
struct MATERIAL {U id{},revision{},density_g_m3{},bulk_pa{};MEDIUM medium{};};
constexpr bool valid(MATERIAL m) noexcept {
 return m.id&&m.revision&&m.density_g_m3&&m.density_g_m3<=10000000&&
 m.bulk_pa&&m.bulk_pa<=10000000000ULL&&unsigned(m.medium)<=2;
}
struct WAVE {Q density_kg_m3{},compressibility_pa_inverse{};INTERVAL velocity_m_s{},impedance_pa_s_m{},wavelength_m{},intensity_w_m2{};};
constexpr bool analyze(MATERIAL m,U hz,Q pressure_rms_pa,WAVE& out) noexcept {
 if(!valid(m)||!hz||hz>1000000||!FLEC_R06::valid(pressure_rms_pa)||
 cmp(pressure_rms_pa,{100000,1})>0)return false;
 WAVE t{};Q v2{},p2{};
 if(!make(m.density_g_m3,1000,t.density_kg_m3)||
 !make(1,m.bulk_pa,t.compressibility_pa_inverse)||
 !make(1000*m.bulk_pa,m.density_g_m3,v2)||
 !sqrt_bounds(v2,1000,1000000000,t.velocity_m_s)||
 !scale(t.velocity_m_s,t.density_kg_m3,t.impedance_pa_s_m)||
 !scale(t.velocity_m_s,{1,hz},t.wavelength_m)||
 !square(pressure_rms_pa,p2)||
 !div(p2,t.impedance_pa_s_m.hi,t.intensity_w_m2.lo)||
 !div(p2,t.impedance_pa_s_m.lo,t.intensity_w_m2.hi))return false;
 out=t;return true;
}
constexpr bool fixture() noexcept {
 const MATERIAL air{1,1,1000,117649,MEDIUM::AIR},water{2,1,1000000,2250000000ULL,MEDIUM::WATER};
 WAVE w{};
 return analyze(air,1000,{343,1},w)&&same(w.velocity_m_s,{{343,1},{343,1}})&&
 same(w.impedance_pa_s_m,{{343,1},{343,1}})&&same(w.intensity_w_m2,{{343,1},{343,1}})&&
 analyze(water,1000,{1500,1},w)&&same(w.velocity_m_s,{{1500,1},{1500,1}})&&
 same(w.impedance_pa_s_m,{{1500000,1},{1500000,1}})&&same(w.wavelength_m,{{3,2},{3,2}})&&
 same(w.intensity_w_m2,{{3,2},{3,2}});
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R06::ACOUSTICS
