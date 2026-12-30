/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_TEMPERATURE_ARC_INTEGRATION_R02.hpp"
namespace SWE::BIOFIZZ::TERSILE_PLANQS_R03 {
namespace A=TEMPERATURE_ARC_INTEGRATION_R02;
using W=A::W;using U=A::U;
static_assert(sizeof(W)==8&&sizeof(U)==8);
// Decimal reference from user PlanckPhysics; physical length is approximate.
inline constexpr W H_COEFF=662607015LL,H_EXP=-42LL;
inline constexpr W LIGHT_M_S=299792458LL;
inline constexpr W LENGTH_COEFF=1616255LL,LENGTH_EXP=-41LL;
inline constexpr W ENERGY_COEFF=H_COEFF*LIGHT_M_S;
inline constexpr W ENERGY_DEN=2LL*LENGTH_COEFF;
inline constexpr W ENERGY_EXP=H_EXP-LENGTH_EXP;
inline constexpr W LIMIT=1000000000LL;
struct Planqs { W n{},d{}; };
struct DecimalRatio { W n{},d{},exponent10{}; };
// Energy in J = coefficient * reciprocal_planqs / pi.
// Keep factors separate rather than overflow or approximate pi.
struct CharacteristicEnergy {
 bool available{};
 DecimalRatio coefficient{};
 W reciprocal_n{},reciprocal_d{};
};
struct Distance {
 Planqs source{};
 DecimalRatio metres{};
 CharacteristicEnergy energy{};
};
constexpr bool valid(Planqs p) noexcept {
 return p.n>=0LL&&p.n<=LIMIT&&p.d>=1LL&&p.d<=LIMIT;
}
constexpr bool evaluate(Planqs p,Distance& out) noexcept {
 if(!valid(p))return false;
 Distance r{};
 r.source=p;r.metres={p.n*LENGTH_COEFF,p.d,LENGTH_EXP};
 if(p.n!=0LL)r.energy={true,{ENERGY_COEFF,ENERGY_DEN,ENERGY_EXP},p.d,p.n};
 out=r;return true;
}
// Separate typed inputs. No mapping from power residual to PLANQS exists.
struct Input {
 U cycle{},distance_source{};
 Planqs planqs{};
 W actual_mw{};
};
struct Witness {
 Input source{};
 Distance tersile_distance{};
 A::Tersile power_design{};
};
// R02 historical Tersile type is retained only as power-design arithmetic.
constexpr bool bind(const A::Journal& journal,U slot,const Input& in,Witness& out) noexcept {
 if(!A::verify(journal)||slot>=journal.thermal.count||!in.distance_source||
    in.cycle!=journal.thermal.records[slot].source.cycle)return false;
 Witness w{};
 if(!evaluate(in.planqs,w.tersile_distance)||!A::tersile(in.actual_mw,w.power_design))return false;
 w.source=in;out=w;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_QUALIFIED=false,
 INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
