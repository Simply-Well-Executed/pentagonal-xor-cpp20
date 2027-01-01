/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_BINOMIALPHASINGQUASTAR_R01.hpp"
#include "../PRINTEXAS/PRINTEXAS_FAECALCULATOR.hpp"
namespace SWE::BIOFIZZ::BINOMIALPHASINGQUASTAR_PLANQUE_BRIDGE_R02 {
namespace Q=BINOMIALPHASINGQUASTAR_R01;
namespace P=Q::P;
namespace A=Q::A;
namespace F=::PRINTEXAS::FAECALCULATOR;
using W=Q::W;using U=Q::U;
inline constexpr W PLANQS_PER_PLANQUE=48LL;
inline constexpr W MAX_VOLUME_MM3=1000000LL,MAX_MV=1000000000LL;
enum class Route:W { quastar_aligator=1LL,faecalculator_aligator=2LL };
enum class Projection:W { volumetric_decibelles=1LL,voltohms=2LL };
struct Calibration { U source{},z{},a{}; };
struct Denomination {
 P::Planqs planqs{};
 // Count of logical PLANQUE denominations, not a conversion to physical nm.
 P::Planqs planque_count{};
};
constexpr bool denominate(P::Planqs p,Denomination& out) noexcept {
 if(!P::valid(p))return false;
 out={p,{p.n,PLANQS_PER_PLANQUE*p.d}};return true;
}
constexpr bool recover(const Denomination& v,P::Planqs& out) noexcept {
 Denomination expected{};
 if(!denominate(v.planqs,expected)||v.planque_count.n!=expected.planque_count.n||
    v.planque_count.d!=expected.planque_count.d)return false;
 out=v.planqs;return true;
}
struct Volume { W cubic_mm{}; U source{},cycle{}; };
struct Voltage { bool present{}; W millivolts{}; U source{},cycle{}; };
// L=10*log10(n/d) dB. A ratio of transferred energy per stated volume,
// not sound-pressure level, local acoustic energy density or absolute energy.
struct Decibelles { W n{},d{},log10_multiplier{}; bool available{}; };
constexpr bool volumetric(W e0,W e1,const Volume& v0,const Volume& v1,
 U c0,U c1,Decibelles& out) noexcept {
 if(e0<=0LL||e0>A::MAX_UJ||e1<=0LL||e1>A::MAX_UJ||
    !v0.source||!v1.source||!c0||!c1||v0.cycle!=c0||v1.cycle!=c1||
    v0.cubic_mm<1LL||v0.cubic_mm>MAX_VOLUME_MM3||
    v1.cubic_mm<1LL||v1.cubic_mm>MAX_VOLUME_MM3)return false;
 // Bounds: <= 10^12 * 10^6 = 10^18, within signed WIDE64.
 out={e1*v0.cubic_mm,e0*v1.cubic_mm,10LL,true};return true;
}
constexpr bool valid_voltage(const Voltage& v,U cycle) noexcept {
 return v.present&&v.source&&cycle&&v.cycle==cycle&&
   v.millivolts>=-MAX_MV&&v.millivolts<=MAX_MV;
}
struct Request {
 Route route{};
 U before_slot{},after_slot{};
 P::Input before{},after{};
 Calibration fae{};
 Volume before_volume{},after_volume{};
 Voltage volts{};
};
struct Witness {
 Request source{};
 Q::Assembly quastar{};
 F::EXPLORATORY_PLANQUE historical_planque{};
 Denomination before{},after{};
 Projection projection{};
 Decibelles decibelles{};
 // V = n/d. Signed source mV retained in Request.
 A::B::Ratio voltage_ratio{};
};
constexpr bool evaluate(const A::Journal& j,const Request& in,Witness& out) noexcept {
 if(!in.fae.source)return false;
 Witness w{};
 if(!Q::hypernova(j,in.before_slot,in.after_slot,in.before,in.after,w.quastar)||
    !F::planque(in.fae.z,in.fae.a,w.historical_planque)||
    !denominate(in.before.planqs,w.before)||!denominate(in.after.planqs,w.after))return false;
 const auto& e=w.quastar.event;
 switch(in.route){
 case Route::quastar_aligator:
  if(!volumetric(e.opening.microjoules,e.closing.microjoules,
    in.before_volume,in.after_volume,in.before.cycle,in.after.cycle,w.decibelles))return false;
  // Do not discard any independently supplied voltage observation.
  if(in.volts.present?!valid_voltage(in.volts,in.after.cycle):
     (in.volts.source||in.volts.cycle||in.volts.millivolts))return false;
  w.projection=Projection::volumetric_decibelles;break;
 case Route::faecalculator_aligator:
  if(!valid_voltage(in.volts,in.after.cycle))return false;
  // Voltohms is the project route name; the quantity is volts, not ohm*volt.
  w.voltage_ratio={in.volts.millivolts,1000LL};
  w.projection=Projection::voltohms;break;
 default:return false;
 }
 w.source=in;out=w;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_QUALIFIED=false,
 LOG_NUMERIC_QUALIFIED=false,DURABLE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
