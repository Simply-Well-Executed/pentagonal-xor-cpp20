// SPDX-License-Identifier: 0BSD
#pragma once
#include "redux.hpp"

namespace SWE::physical_sciences::EXPLOSION {
// Project-local symbolic contrast, not a physical inverse of pressure.
// Qualitative teaching model only: no blast prediction or equipment design.
enum class FRAME : unsigned char {
 CONTAINED, RELEASE_SYMBOL, OUTWARD_PROPAGATION_SYMBOL, DISSIPATION_SYMBOL, REVIEW
};
inline constexpr FRAME FRAMES[]{
 FRAME::CONTAINED,FRAME::RELEASE_SYMBOL,FRAME::OUTWARD_PROPAGATION_SYMBOL,
 FRAME::DISSIPATION_SYMBOL,FRAME::REVIEW
};
inline constexpr char SERIALIZED[]=
 "EXPLOSION/1|CONTAINED>RELEASE_SYMBOL>OUTWARD_PROPAGATION_SYMBOL>DISSIPATION_SYMBOL>REVIEW";
inline constexpr char CONTRAST[]="GOLDEN|VAMPIRE";
inline constexpr bool PHYSICAL_INVERSE_OF_PRESSURE=false;
inline constexpr bool BLAST_OBEYS_UNIVERSAL_INVERSE_SQUARE=false;
inline constexpr bool BLAST_PREDICTION_IMPLEMENTED=false;
inline constexpr bool REAL_EXPERIMENT_AUTHORIZED=false;
static_assert(sizeof(FRAMES)/sizeof(FRAMES[0])==5);
}

namespace SWE::physical_sciences::OPTICAL_GEOMETRY {
// Separate ideal isotropic light-source teaching example.
// Dimensionless relative intensity for integer multiples of reference radius.
// Not applicable to explosion pressure, blast effects or safety distances.
constexpr REDUX::Ratio RELATIVE_LIGHT(REDUX::U radius_multiple) noexcept {
 if(!radius_multiple)return {REDUX::Status::invalid_input,false,0,0};
 if(radius_multiple>REDUX::limit/radius_multiple)
  return {REDUX::Status::overflow,false,0,0};
 return REDUX::fraction(1,radius_multiple*radius_multiple);
}
static_assert(RELATIVE_LIGHT(1).denominator==1);
static_assert(RELATIVE_LIGHT(2).denominator==4);
static_assert(RELATIVE_LIGHT(3).denominator==9);
static_assert(RELATIVE_LIGHT(0).status==REDUX::Status::invalid_input);
static_assert(RELATIVE_LIGHT(REDUX::limit).status==REDUX::Status::overflow);
}
