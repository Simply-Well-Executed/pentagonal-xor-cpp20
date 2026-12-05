// SPDX-License-Identifier: 0BSD
#pragma once
#include "redux.hpp"
namespace SWE::physical_sciences::RULER {
using U=REDUX::U;
using STATUS=REDUX::Status;
inline constexpr char SERIALIZED[]="RULER/1|SOURCE>DIMENSION>UNIT>VALUE>UNCERTAINTY>SCALE>RENDER>BROADCAST>COMMUNICATE";
inline constexpr char DIMENSIONS[]="1D=2D=3D=4D=5D=6D=7D=8D=9D=10D=11D=12D=13D=14D=15D=16D";
struct SOURCE { const char* lane; const char* url; };
inline constexpr SOURCE SOURCES[]{
 {"PRIMARY","https://www.bipm.org/en/publications/si-brochure"},
 {"SECONDARY","https://www.nist.gov/metrology/metrological-traceability"},
 {"TERTIARY_1","https://www.npl.co.uk/resources/gpgs/beginners-guide-measurement-uncertainty-gpg11"},
 {"TERTIARY_2","https://go.distance.ncsu.edu/labwrite/resources/revising-visuals.html"}
};
// Exponents of SI base dimensions: length, mass, time, current,
// temperature, amount, luminous intensity. Unit identity is separate.
struct DIMENSION { int exponent[7]; };
enum class UNIT : unsigned char { UNKNOWN, INCH_POWER, PSI, LBF_IN, RATIO, COUNT, VOLT, AMPERE, OHM, WATT, JOULE, COULOMB, SIEMENS, FARAD, HENRY, OHM_METRE, CUSTOM };
enum class KIND : unsigned char { CALCULATED, OBSERVED, SYMBOLIC };
struct VALUE {
 REDUX::Ratio exact;
 UNIT unit;
 DIMENSION dimension;
 KIND kind;
 U source_id, protocol_id, uncertainty_id, calibration_id;
};
constexpr VALUE LENGTH_POWER(U n,unsigned d,U source,U protocol) noexcept {
 if(!d||d>16)return {{STATUS::invalid_input,false,0,0},UNIT::UNKNOWN,{},KIND::CALCULATED,source,protocol,0,0};
 return {REDUX::fraction(n,1),UNIT::INCH_POWER,{{static_cast<int>(d),0,0,0,0,0,0}},KIND::CALCULATED,source,protocol,0,0};
}
constexpr bool VALID(const VALUE& v) noexcept {
 return v.exact.status==STATUS::ok&&v.exact.denominator&&
 v.unit!=UNIT::UNKNOWN&&static_cast<unsigned>(v.unit)<=static_cast<unsigned>(UNIT::CUSTOM)&&
 v.source_id&&v.protocol_id&&
 (v.kind==KIND::CALCULATED||v.kind==KIND::SYMBOLIC||
 (v.kind==KIND::OBSERVED&&v.uncertainty_id&&v.calibration_id));
}
namespace SCALE {
 inline constexpr char SERIALIZED[]="SCALE/1|VALUE>REFERENCE>RATIO>DISPLAY>LABEL>REPORT";
 struct VIEW { VALUE original; U reference; REDUX::Ratio relative; };
 // Exact positive integer reference expressed in the original unit.
 constexpr VIEW NORMALIZE(VALUE v,U reference) noexcept {
  VIEW out{v,reference,{STATUS::invalid_input,false,0,0}};
  if(!VALID(v)||!reference||v.exact.negative)return out;
  auto reduced=REDUX::fraction(v.exact.numerator,reference);
  if(reduced.denominator>REDUX::limit/v.exact.denominator){
   out.relative.status=STATUS::overflow;return out;
  }
  out.relative=REDUX::fraction(reduced.numerator,reduced.denominator*v.exact.denominator);
  return out;
 }
}
namespace RENDER {
 inline constexpr char SERIALIZED[]="RENDER/1|VALUE>UNIT>AXIS>REFERENCE>TEXT_ALTERNATIVE";
}
namespace BROADCAST {
 inline constexpr char SERIALIZED[]="BROADCAST/1|RECORD>VERSION>PROVENANCE>RECEIPT";
 // No network transport or publication side effect.
 inline constexpr bool NETWORK_TRANSPORT=false;
}
namespace COMMUNICATE {
 inline constexpr char SERIALIZED[]="COMMUNICATE/1|QUANTITY>UNIT>UNCERTAINTY>LIMITATIONS>ACCESSIBLE_TEXT";
}
namespace ACADEMIC_CREDABILITY {
 inline constexpr char SERIALIZED[]="ACADEMIC_CREDABILITY/1|INTEGRITY>TRACEABILITY>UNCERTAINTY>REPRODUCIBILITY>INDEPENDENT_REVIEW";
 inline constexpr bool SOURCE_COUNT_ESTABLISHES_CREDIBILITY=false;
 inline constexpr bool AUTOMATIC_QUALIFICATION=false;
}
static_assert(LENGTH_POWER(65536,16,1,1).dimension.exponent[0]==16);
static_assert(!VALID(LENGTH_POWER(1,17,1,1)));
static_assert(SCALE::NORMALIZE(LENGTH_POWER(5,1,1,1),10).relative.denominator==2);
static_assert(SCALE::NORMALIZE(LENGTH_POWER(5,1,1,1),0).relative.status==STATUS::invalid_input);
}
