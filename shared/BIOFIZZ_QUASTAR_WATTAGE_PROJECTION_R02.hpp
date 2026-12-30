/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_QUASTAR_JIG_FREQUENCY_R01.hpp"
#include "BIOFIZZ_BINOMIALPHASINGQUASTAR_PLANQUE_BRIDGE_R02.hpp"
namespace SWE::BIOFIZZ::QUASTAR_WATTAGE_PROJECTION_R02 {
namespace J=QUASTAR_JIG_FREQUENCY_R01;
namespace B=BINOMIALPHASINGQUASTAR_PLANQUE_BRIDGE_R02;
using W=J::W;using U=J::U;
inline constexpr W GIGA=1000000000LL,KIBI=1024LL;
inline constexpr W FACTOR_N=1953125LL,FACTOR_D=2LL;
static_assert(GIGA*FACTOR_D==KIBI*FACTOR_N);
inline constexpr char DISPLAY_UNIT[]="W";
// Exact signed mixed number: whole + tail/denominator.
// Project display coordinate, NOT SI power.
struct Projection {
 J::Residual frequency{};
 W whole{},tail{},denominator{};
};
constexpr bool project(J::Frequency f,Projection& out) noexcept {
 Projection p{};
 if(!J::residual(f,p.frequency))return false;
 const auto r=p.frequency.delta_hz;
 // r.d<=1e12, divisor<=2e12; scaled remainder magnitude
 // <3.90625e18; quotient magnitude <=500000030. All fit WIDE64.
 const W divisor=r.d*FACTOR_D;
 const W q=r.n/divisor,rem=r.n%divisor;
 const W scaled=rem*FACTOR_N;
 p.whole=q*FACTOR_N+scaled/divisor;
 p.tail=scaled%divisor;p.denominator=divisor;
 out=p;return true;
}
constexpr bool verify(const Projection& p) noexcept {
 Projection check{};
 return project(p.frequency.original,check)&&
 p.frequency.delta_hz.n==check.frequency.delta_hz.n&&
 p.frequency.delta_hz.d==check.frequency.delta_hz.d&&
 p.frequency.side==check.frequency.side&&p.whole==check.whole&&
 p.tail==check.tail&&p.denominator==check.denominator;
}
constexpr bool recover(const Projection& p,J::Frequency& out) noexcept {
 if(!verify(p))return false;
 out=p.frequency.original;return true;
}
// Both route views, distinct witnesses. Supplied inverse candidates only.
struct Request {
 B::Request bridge{};
 J::Frequency frequency{};
 J::Candidate candidates[3]{};
};
struct Witness {
 Request source{};
 B::Witness decibelles{},voltohms{};
 J::Consensus jigs{};
 Projection wattage_display{};
};
constexpr bool evaluate(const B::A::Journal& j,const Request& in,Witness& out) noexcept {
 if(in.frequency.cycle!=in.bridge.after.cycle||
   (in.bridge.route!=B::Route::quastar_aligator&&
    in.bridge.route!=B::Route::faecalculator_aligator))return false;
 Witness w{};
 if(!J::reconcile(in.frequency,in.candidates,w.jigs)||
    !project(in.frequency,w.wattage_display))return false;
 auto b=in.bridge;b.route=B::Route::quastar_aligator;
 if(!B::evaluate(j,b,w.decibelles))return false;
 b.route=B::Route::faecalculator_aligator;
 if(!B::evaluate(j,b,w.voltohms))return false;
 w.source=in;out=w;return true;
}
inline constexpr bool SI_POWER_CALIBRATED=false,JIG_INVERSE_IMPLEMENTED=false,
 PIPI_BIDI_EXECUTED=false,NATIVE_QUALIFIED=false,DURABLE_QUALIFIED=false,
 INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
