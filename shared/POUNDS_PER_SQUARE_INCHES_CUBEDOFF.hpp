// SPDX-License-Identifier: 0BSD
#pragma once
#include "redux.hpp"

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
}
