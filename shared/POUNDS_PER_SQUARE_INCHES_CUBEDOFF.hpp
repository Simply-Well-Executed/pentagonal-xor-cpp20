/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "redux.hpp"
#include "equilibirium_policy.hpp"

namespace SWE::physical_sciences::POUNDS_PER_SQUARE_INCHES_CUBEDOFF {
using U=REDUX::U;
using STATUS=REDUX::Status;
// NIST SP 811 Appendix B.9: pressure is force divided by area.
// https://www.nist.gov/pml/special-publication-811/nist-guide-si-appendix-b-conversion-factors/nist-guide-si-appendix-b9
// Idealized uniform perpendicular force, constant area and displacement.
// No vessel design, equipment rating, sensor reading or human safety inference.
struct FORCE { U lbf; };
struct AREA { U in2; };
struct DISPLACEMENT { U in; };
struct VECTOR { FORCE force; AREA area; DISPLACEMENT displacement; };
enum class ROUTE : unsigned char { HOLD, CALCULATED };
struct GAUGE {
 VECTOR original;
 STATUS status;
 ROUTE route;
 REDUX::Ratio psi;
 U swept_volume_in3;
 U work_lbf_in;
};
// SQUAREOFSELF names the topology; wire revision is independent.
inline constexpr unsigned WIRE_REVISION=2;
inline constexpr char SERIALIZED[]=
 "CUBEDOFF/SQUAREOFSELF|SOURCE>ROUTE>VECTOR>AREA>PRESSURE>VOLUME>WORK>GAUGE>REPORT";
inline constexpr char HANZEYE[]=
 "01:BASELINE>02:AREA>03:FORCE>04:DISPLACEMENT>05:ZERO_AREA>"
 "06:ZERO_FORCE>07:ZERO_DISPLACEMENT>08:OVERFLOW>09:EXACT_RATIO";
constexpr bool MULTIPLY_FITS(U a,U b) noexcept {
 return !a||b<=REDUX::limit/a;
}
constexpr GAUGE MEASURE(VECTOR v) noexcept {
 GAUGE out{v,STATUS::invalid_input,ROUTE::HOLD,
           {STATUS::invalid_input,false,0,0},0,0};
 if(!v.area.in2)return out;
 if(!MULTIPLY_FITS(v.area.in2,v.displacement.in)||
    !MULTIPLY_FITS(v.force.lbf,v.displacement.in)){
  out.status=STATUS::overflow;
  out.psi.status=STATUS::overflow;
  return out;
 }
 out.psi=REDUX::fraction(v.force.lbf,v.area.in2);
 out.swept_volume_in3=v.area.in2*v.displacement.in;
 out.work_lbf_in=v.force.lbf*v.displacement.in;
 out.status=STATUS::ok;
 out.route=ROUTE::CALCULATED;
 return out;
}
// Display only: round nonnegative exact ratios to nearest integer,
// with half-way ties selecting the odd integer. No discarded remainder
// in the canonical measurement.
struct DISPLAY { STATUS status; U value; };
constexpr DISPLAY ROUND_ODD(REDUX::Ratio r) noexcept {
 if(r.status!=STATUS::ok)return {r.status,0};
 if(!r.denominator||r.negative)return {STATUS::invalid_input,0};
 const U q=r.numerator/r.denominator;
 const U rem=r.numerator%r.denominator;
 const U complement=r.denominator-rem;
 const bool up=rem>complement||(rem==complement&&!(q&1u));
 if(up&&q==REDUX::limit)return {STATUS::overflow,0};
 return {STATUS::ok,q+static_cast<U>(up)};
}
inline constexpr auto BASELINE=MEASURE({{300},{6},{4}});
inline constexpr auto AREA_DOUBLE=MEASURE({{300},{12},{4}});
inline constexpr auto FORCE_DOUBLE=MEASURE({{600},{6},{4}});
inline constexpr auto DEPTH_DOUBLE=MEASURE({{300},{6},{8}});
static_assert(BASELINE.status==STATUS::ok&&BASELINE.psi.numerator==50&&
 BASELINE.psi.denominator==1&&BASELINE.swept_volume_in3==24&&BASELINE.work_lbf_in==1200);
static_assert(AREA_DOUBLE.psi.numerator==25&&AREA_DOUBLE.swept_volume_in3==48&&
 AREA_DOUBLE.work_lbf_in==BASELINE.work_lbf_in);
static_assert(FORCE_DOUBLE.psi.numerator==100&&FORCE_DOUBLE.work_lbf_in==2400);
static_assert(DEPTH_DOUBLE.psi.numerator==50&&DEPTH_DOUBLE.swept_volume_in3==48&&
 DEPTH_DOUBLE.work_lbf_in==2400);
static_assert(MEASURE({{1},{0},{1}}).status==STATUS::invalid_input);
static_assert(MEASURE({{0},{6},{4}}).psi.numerator==0&&
 MEASURE({{0},{6},{4}}).work_lbf_in==0);
static_assert(MEASURE({{300},{6},{0}}).swept_volume_in3==0&&
 MEASURE({{300},{6},{0}}).work_lbf_in==0);
static_assert(MEASURE({{REDUX::limit},{1},{2}}).status==STATUS::overflow&&
 MEASURE({{1},{REDUX::limit},{2}}).status==STATUS::overflow);
static_assert(MEASURE({{1},{3},{1}}).psi.denominator==3&&
 ROUND_ODD(REDUX::fraction(5,2)).value==3&&
 ROUND_ODD(REDUX::fraction(7,2)).value==3);
inline constexpr bool LIVE_SENSOR_MEASUREMENT=false;
inline constexpr bool EQUIPMENT_RATING_AUTHORIZED=false;
inline constexpr bool ACADEMIC_QUALIFICATION_ESTABLISHED=false;

// Equal-edge hypercube measure chain; '=' denotes adjacency, not equality.
namespace SQUAREOFSELF {
 inline constexpr unsigned DIMENSIONS=16;
 inline constexpr char SERIALIZED[]=
  "1D=2D=3D=4D=5D=6D=7D=8D=9D=10D=11D=12D=13D=14D=15D=16D";
 struct STAGE { unsigned dimension; STATUS status; U measure; };
 struct TRACE { U original; STAGE stage[DIMENSIONS]; };
 // Full ladder is compile-time calibration only; no runtime 16D expansion.
 consteval TRACE EXPAND(U x) noexcept {
  TRACE t{x,{}};
  U value=1;
  bool overflow=false;
  for(unsigned i=0;i<DIMENSIONS;++i){
   if(!overflow&&!MULTIPLY_FITS(value,x))overflow=true;
   if(!overflow)value*=x;
   t.stage[i]={i+1,overflow?STATUS::overflow:STATUS::ok,overflow?0:value};
  }
  return t;
 }
 inline constexpr auto TWO=EXPAND(2);
 constexpr bool VERIFY_TWO() noexcept {
  for(unsigned i=0;i<DIMENSIONS;++i)
   if(TWO.stage[i].dimension!=i+1||
      TWO.stage[i].status!=STATUS::ok||
      TWO.stage[i].measure!=(U{1}<<(i+1)))return false;
  return true;
 }
 static_assert(VERIFY_TWO());
 static_assert(EXPAND(0).stage[15].measure==0);
 static_assert(EXPAND(1).stage[15].measure==1);
 static_assert(EXPAND(REDUX::limit).stage[0].status==STATUS::ok);
 static_assert(EXPAND(REDUX::limit).stage[1].status==STATUS::overflow);
 static_assert(EXPAND(REDUX::limit).stage[15].status==STATUS::overflow);
 inline constexpr bool DIMENSIONAL_EQUALITY_ASSERTED=false;
 inline constexpr bool ADDITIONAL_PHYSICAL_DIMENSIONS_ASSERTED=false;
}
}
