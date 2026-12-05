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
}
