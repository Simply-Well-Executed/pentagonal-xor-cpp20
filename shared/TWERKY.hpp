// SPDX-License-Identifier: 0BSD
#pragma once
#include "RULER.hpp"
#include "ACADEMIC_INTEGRITY.hpp"
namespace SWE::physical_sciences::TWERKY {
using U=REDUX::U;
inline constexpr char SOURCES[]=
 "PRIMARY|https://www.bipm.org/en/publications/si-brochure\n"
 "SECONDARY|https://www.nist.gov/pml/owm/metric-si/unit-conversion\n"
 "TERTIARY_1|https://en.wikipedia.org/wiki/System_of_units_of_measurement\n"
 "TERTIARY_2|https://en.wikipedia.org/wiki/Imperial_and_US_customary_measurement_systems\n";
inline constexpr char SERIALIZED[]=
 "TWERKY/1|ACADEMIC_INTEGRITY>REGISTRY>DIMENSION>UNIT>CONVERSION>RULER>SCALE>ACADEMIC_CREDABILITY";
inline constexpr char FAMILIES[]=
 "SI|CGS|IMPERIAL|US_CUSTOMARY|NAUTICAL|ASTRONOMICAL|ATOMIC|NATURAL|"
 "PLANCK|HISTORICAL_CHINESE|HISTORICAL_JAPANESE|HISTORICAL_INDIAN|"
 "HISTORICAL_AFRICAN|HISTORICAL_EGYPTIAN|HISTORICAL_ROMAN|HISTORICAL_MESOPOTAMIAN|"
 "DIGITAL_INFORMATION|LOGARITHMIC|DOMAIN_SPECIFIC|MATHEMATICAL_PROPORTION";
inline constexpr char SI_BASE[]=
 "LENGTH:m|MASS:kg|TIME:s|CURRENT:A|TEMPERATURE:K|AMOUNT:mol|LUMINOUS_INTENSITY:cd";
inline constexpr char SI_DERIVED[]=
 "rad|sr|Hz|N|Pa|J|W|C|V|F|ohm|S|Wb|T|H|degC|lm|lx|Bq|Gy|Sv|kat";
enum class UNIT : unsigned char { METRE, INCH, FOOT, YARD, MILE, NAUTICAL_MILE };
constexpr REDUX::Ratio METRES_PER(UNIT u) noexcept {
 switch(u){
 case UNIT::METRE:return REDUX::fraction(1,1);
 case UNIT::INCH:return REDUX::fraction(127,5000);
 case UNIT::FOOT:return REDUX::fraction(381,1250);
 case UNIT::YARD:return REDUX::fraction(1143,1250);
 case UNIT::MILE:return REDUX::fraction(201168,125);
 case UNIT::NAUTICAL_MILE:return REDUX::fraction(1852,1);
 }
 return {REDUX::Status::invalid_input,false,0,0};
}
constexpr REDUX::Ratio LENGTH_TO_METRES(U n,UNIT u) noexcept {
 const auto r=METRES_PER(u);
 if(r.status!=REDUX::Status::ok)return r;
 const auto x=REDUX::fraction(n,r.denominator);
 if(r.numerator&&x.numerator>REDUX::limit/r.numerator)
  return {REDUX::Status::overflow,false,0,0};
 return REDUX::fraction(x.numerator*r.numerator,x.denominator);
}
namespace GOLDEN {
 inline constexpr char DEFINITION[]="PHI=(1+sqrt(5))/2";
 inline constexpr bool IS_MEASUREMENT_SYSTEM=false;
 inline constexpr bool IS_EXACT_RATIONAL=false;
}
static_assert(LENGTH_TO_METRES(100,UNIT::INCH).numerator==127);
static_assert(LENGTH_TO_METRES(100,UNIT::INCH).denominator==50);
static_assert(LENGTH_TO_METRES(1,UNIT::NAUTICAL_MILE).numerator==1852);
static_assert(LENGTH_TO_METRES(REDUX::limit,UNIT::NAUTICAL_MILE).status==REDUX::Status::overflow);
// Family registry is an extensible inventory, not a complete unit catalogue.
// Historical units require place, era and source-specific definitions.
// Affine/logarithmic conversions and uncertainty propagation pending.
inline constexpr bool COMPLETE_WORLD_UNIT_CATALOGUE=false;
inline constexpr bool INDEPENDENT_QUALIFICATION=false;

// Mathematical classifications are not measurement units or human labels.
namespace NONLINEAR {
 inline constexpr char SERIALIZED[]=
  "NONLINEAR/KINDOFNICE|DOMAIN>OPERATION>EXACTNESS>AFFINE_TEST>STATUS>PROVENANCE";
 inline constexpr char SOURCES[]=
  "FORMAL_PROOF|https://isa-afp.org/entries/Unsolvable_Quintic.html\n"
  "REFERENCE|https://encyclopediaofmath.org/wiki/Algebraic_equation\n"
  "TERTIARY_1|https://en.wikipedia.org/wiki/Abel%E2%80%93Ruffini_theorem\n"
  "TERTIARY_2|https://en.wikipedia.org/wiki/Fixed-point_theorem\n";
 enum class CLASS : unsigned char {
  RATIONAL, ALGEBRAIC_IRRATIONAL, TRANSCENDENTAL, UNKNOWN
 };
 enum class RADICAL_STATUS : unsigned char {
  UNKNOWN, EXPRESSIBLE, NOT_EXPRESSIBLE_OVER_RATIONALS
 };
 enum class OPERATION_STATUS : unsigned char {
  UNKNOWN, DEFINED, UNDEFINED, OUTSIDE_DOMAIN, OVERFLOW
 };
 enum class AFFINE_STATUS : unsigned char {
  UNKNOWN, CONSISTENT_ON_SAMPLES, CONTRADICTED, OVERFLOW
 };
 struct SYMBOL { const char* name; CLASS kind; RADICAL_STATUS radicals; };
 inline constexpr SYMBOL EXAMPLES[]{
  {"sqrt(2)",CLASS::ALGEBRAIC_IRRATIONAL,RADICAL_STATUS::EXPRESSIBLE},
  {"phi",CLASS::ALGEBRAIC_IRRATIONAL,RADICAL_STATUS::EXPRESSIBLE},
  {"pi",CLASS::TRANSCENDENTAL,RADICAL_STATUS::NOT_EXPRESSIBLE_OVER_RATIONALS},
  {"e",CLASS::TRANSCENDENTAL,RADICAL_STATUS::NOT_EXPRESSIBLE_OVER_RATIONALS}
 };
 // Equal-spaced sample test, nonnegative integer outputs only.
 // Equal successive differences do not prove global affinity.
 constexpr AFFINE_STATUS TEST_EQUAL_SPACING(U y0,U y1,U y2) noexcept {
  if(y1>=y0){
   if(y2<y1)return AFFINE_STATUS::CONTRADICTED;
   return y1-y0==y2-y1?AFFINE_STATUS::CONSISTENT_ON_SAMPLES:AFFINE_STATUS::CONTRADICTED;
  }
  if(y2>y1)return AFFINE_STATUS::CONTRADICTED;
  return y0-y1==y1-y2?AFFINE_STATUS::CONSISTENT_ON_SAMPLES:AFFINE_STATUS::CONTRADICTED;
 }
 constexpr bool FIXED_POINT(U input,U output) noexcept {return input==output;}
 constexpr OPERATION_STATUS DIVISION(U denominator) noexcept {
  return denominator?OPERATION_STATUS::DEFINED:OPERATION_STATUS::UNDEFINED;
 }
 // Degree alone cannot classify an individual polynomial's radical solvability.
 inline constexpr bool GENERAL_QUINTIC_RADICAL_FORMULA_EXISTS=false;
 inline constexpr bool ALL_QUINTICS_UNSOLVABLE=false;
 inline constexpr bool SAMPLE_AFFINITY_PROVES_GLOBAL_AFFINITY=false;
 inline constexpr bool INDEPENDENT_QUALIFICATION=false;
 static_assert(TEST_EQUAL_SPACING(1,3,5)==AFFINE_STATUS::CONSISTENT_ON_SAMPLES);
 static_assert(TEST_EQUAL_SPACING(0,1,4)==AFFINE_STATUS::CONTRADICTED);
 static_assert(TEST_EQUAL_SPACING(5,3,1)==AFFINE_STATUS::CONSISTENT_ON_SAMPLES);
 static_assert(FIXED_POINT(0,0));
 static_assert(DIVISION(0)==OPERATION_STATUS::UNDEFINED);
}
}
