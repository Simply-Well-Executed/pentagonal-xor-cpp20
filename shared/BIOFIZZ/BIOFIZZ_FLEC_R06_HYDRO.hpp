/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
// Well-mixed control volume: solute balance, not a Navier-Stokes solver.
namespace GLONASS::BIOFIZZ::FLEC_R06::HYDRO {
struct STATE {Q volume_l{},solute_kg{},capacity_l{};};
struct FLOW {Q in_l_min{},out_l_min{},in_kg_l{};};
struct RATE {SIGNED volume_l_min{},solute_kg_min{};Q concentration_kg_l{},solute_in_kg_min{},solute_out_kg_min{};};
constexpr bool valid(STATE s) noexcept {
 return FLEC_R06::valid(s.volume_l)&&s.volume_l.n&&FLEC_R06::valid(s.solute_kg)&&
 FLEC_R06::valid(s.capacity_l)&&cmp(s.volume_l,s.capacity_l)<=0;
}
constexpr bool valid(FLOW f) noexcept {
 return FLEC_R06::valid(f.in_l_min)&&FLEC_R06::valid(f.out_l_min)&&FLEC_R06::valid(f.in_kg_l);
}
constexpr bool rate(STATE s,FLOW f,RATE& out) noexcept {
 RATE t{};
 if(!valid(s)||!valid(f)||!difference(f.in_l_min,f.out_l_min,t.volume_l_min)||
 !div(s.solute_kg,s.volume_l,t.concentration_kg_l)||
 !mul(f.in_l_min,f.in_kg_l,t.solute_in_kg_min)||
 !mul(f.out_l_min,t.concentration_kg_l,t.solute_out_kg_min)||
 !difference(t.solute_in_kg_min,t.solute_out_kg_min,t.solute_kg_min))return false;
 // Instantaneous derivative only; at capacity outward volume derivative is infeasible.
 if(same(s.volume_l,s.capacity_l)&&t.volume_l_min.magnitude.n&&!t.volume_l_min.negative)return false;
 out=t;return true;
}
struct TANK {Q minute{},volume_l{},concentration_kg_l{},solute_kg{},solute_in_kg{},solute_out_kg{};};
constexpr bool tank(Q minute,TANK& out) noexcept {
 if(!FLEC_R06::valid(minute)||cmp(minute,{60,1})>0)return false;
 TANK t{};t.minute=minute;Q v{},ratio{},cube{},extra{},total{};
 if(!mul(minute,{10,1},v)||!add({400,1},v,t.volume_l)||
 !div({400,1},t.volume_l,ratio)||!square(ratio,cube)||!mul(cube,ratio,cube)||
 !mul({2,25},cube,extra)||!add({1,25},extra,t.concentration_kg_l)||
 !mul(t.concentration_kg_l,t.volume_l,t.solute_kg)||
 !mul({6,5},minute,t.solute_in_kg)||!add({48,1},t.solute_in_kg,total)||
 !sub(total,t.solute_kg,t.solute_out_kg))return false;
 out=t;return true;
}
// Independent algebraic representation of the exact mass solution.
constexpr bool mass_oracle(Q minute,Q& out) noexcept {
 if(!FLEC_R06::valid(minute)||cmp(minute,{60,1})>0)return false;
 Q v{},s{},a{},b{};
 return mul(minute,{10,1},v)&&add({400,1},v,v)&&square(v,s)&&div(v,{25,1},a)&&
 div({5120000,1},s,b)&&add(a,b,out);
}
constexpr bool fixture() noexcept {
 TANK t{};RATE r{};Q m{};
 if(!tank({0,1},t)||!same(t.solute_kg,{48,1})||!same(t.concentration_kg_l,{3,25})||
 !rate({{400,1},{48,1},{1000,1}},{{30,1},{20,1},{1,25}},r)||
 !r.solute_kg_min.negative||!same(r.solute_kg_min.magnitude,{6,5}))return false;
 return tank({40,1},t)&&same(t.volume_l,{800,1})&&same(t.concentration_kg_l,{1,20})&&
 same(t.solute_kg,{40,1})&&same(t.solute_in_kg,{48,1})&&same(t.solute_out_kg,{56,1})&&
 mass_oracle({40,1},m)&&same(m,t.solute_kg)&&!tank({61,1},t)&&same(t.minute,{40,1});
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R06::HYDRO
