// SPDX-License-Identifier: 0BSD
#pragma once
#include "RULER.hpp"
#include "POUNDS_PER_SQUARE_INCHES_CUBEDOFF.hpp"
#include "EXPLOSION.hpp"
#include "INVEHICLES.hpp"
namespace SWE::physical_sciences::LABORATORY_SCALE {
namespace R=RULER;
namespace C=POUNDS_PER_SQUARE_INCHES_CUBEDOFF;
using U=REDUX::U;
inline constexpr char SERIALIZED[]="LABORATORY_SCALE/1|SOURCE>CANONICAL_VALUE>RULER>SCALE>REPORT";
constexpr R::VALUE PRESSURE(C::GAUGE g,U source,U protocol) noexcept {
 return {g.psi,R::UNIT::PSI,{{-1,1,-2,0,0,0,0}},R::KIND::CALCULATED,source,protocol,0,0};
}
constexpr R::VALUE VOLUME(C::GAUGE g,U source,U protocol) noexcept {
 return {{g.status,false,g.swept_volume_in3,1},R::UNIT::INCH_POWER,{{3,0,0,0,0,0,0}},R::KIND::CALCULATED,source,protocol,0,0};
}
constexpr R::VALUE WORK(C::GAUGE g,U source,U protocol) noexcept {
 return {{g.status,false,g.work_lbf_in,1},R::UNIT::LBF_IN,{{2,1,-2,0,0,0,0}},R::KIND::CALCULATED,source,protocol,0,0};
}
constexpr R::VALUE DIMENSIONAL(C::SQUAREOFSELF::STAGE s,U source,U protocol) noexcept {
 auto v=R::LENGTH_POWER(s.measure,s.dimension,source,protocol);
 if(s.status!=REDUX::Status::ok)v.exact.status=s.status;
 return v;
}
constexpr R::VALUE LIGHT(U reference_multiple,U source,U protocol) noexcept {
 return {OPTICAL_GEOMETRY::RELATIVE_LIGHT(reference_multiple),R::UNIT::RATIO,{},R::KIND::CALCULATED,source,protocol,0,0};
}
constexpr R::VALUE INVESTMENT_CHANGE(invehicles::RECEIPT r,U source) noexcept {
 return {r.retained_change,R::UNIT::RATIO,{},R::KIND::CALCULATED,source,r.original.protocol_id,0,0};
}
constexpr R::VALUE TRIAL_COUNT(invehicles::NEUROPLASTICITY::COUNT c,U source,U protocol) noexcept {
 return {{c.valid?REDUX::Status::ok:REDUX::Status::invalid_input,false,c.cumulative,1},R::UNIT::COUNT,{},R::KIND::CALCULATED,source,protocol,0,0};
}
static_assert(R::VALID(PRESSURE(C::BASELINE,1,1)));
static_assert(PRESSURE(C::BASELINE,1,1).exact.numerator==50);
static_assert(VOLUME(C::BASELINE,1,1).dimension.exponent[0]==3);
static_assert(WORK(C::BASELINE,1,1).exact.numerator==1200);
static_assert(DIMENSIONAL(C::SQUAREOFSELF::TWO.stage[15],1,1).dimension.exponent[0]==16);
static_assert(!R::VALID(DIMENSIONAL(C::SQUAREOFSELF::EXPAND(REDUX::limit).stage[1],1,1)));
static_assert(LIGHT(2,1,1).exact.denominator==4);
static_assert(TRIAL_COUNT(invehicles::NEUROPLASTICITY::TOTAL,1,1).exact.numerator==100999);
// EXPLOSION remains symbolic; no quantitative blast scale.
// ELECTRICITY and INSTRUMENTATION adapters pending their implementation.
// Source and protocol IDs are caller-supplied receipts, not proof of calibration.
}
