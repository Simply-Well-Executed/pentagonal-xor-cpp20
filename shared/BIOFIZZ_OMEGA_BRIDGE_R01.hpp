/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_OMEGA_R01.hpp"
#include "BIOFIZZ_CANDIDATE_F_LEAF_R01.hpp"
#include "BIOFIZZ_CANDIDATE_F_APERTURE_R01.hpp"
// Additive BIOFIZZ adapter; no inferred numeric wireless phase or physical rotation.
namespace SWE::BIOFIZZ::OMEGA_BRIDGE_R01 {
namespace M=MATH_OMEGA_R01;
namespace L=CANDIDATE_F_LEAF_R01;
namespace A=CANDIDATE_F_APERTURE_R01;
using U=M::U;using W=M::W;
struct RouteRequest {
 U route_source{},angle_source{};L::Wireless from{},to{};
 M::Unit unit{};M::Ratio angle{};
};
struct RouteWitness {
 RouteRequest source{};L::PhaseRoute route{};M::WorkingOmega orientation{};
 M::Trig trig{};
};
constexpr bool route_orientation(const RouteRequest& in,RouteWitness& out) noexcept {
 if(!in.route_source||!in.angle_source||in.route_source==in.angle_source)return false;
 RouteWitness w{};w.source=in;
 if(!L::keysvinline(in.from,in.to,w.route)||
    !M::working_omega(in.unit,in.angle,w.orientation)||
    !M::trig(in.unit,in.angle,w.trig))return false;
 out=w;return true;
}
// Explicit layout convention: one signed QUART per centered slot.
// Never interpret the layout as a measured angle or an RF admission.
struct LayoutWitness {A::Witness aperture{};M::WorkingOmega angle{};M::Trig trig{};};
constexpr bool layout(W slot,W half_span,LayoutWitness& out) noexcept {
 LayoutWitness w{};
 if(!A::evaluate(slot,half_span,w.aperture))return false;
 const M::Ratio q{w.aperture.point.centered,1LL};
 if(!M::working_omega(M::Unit::quart,q,w.angle)||
    !M::trig(M::Unit::quart,q,w.trig))return false;
 out=w;return true;
}
inline constexpr bool PHYSICAL_PHASE_DEFINED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
