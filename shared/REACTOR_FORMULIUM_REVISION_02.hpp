// SPDX-License-Identifier: 0BSD
#pragma once
#include "REACTOR_FORMULIUM.hpp"
#include "RULER.hpp"
#include "FLYORFLEE.hpp"
namespace DAVINCI::REACTOR::LAB_V2 {
namespace R=SWE::physical_sciences::RULER;
using U=unsigned long long;
enum class STATE { NOT_EVALUATED, INCOMPLETE, FAIL, GAMEIFIED, PASS };
enum class REASON { NONE, INPUT_MISSING, INVARIANT_FAILED, UNIT_MISMATCH,
 DOMAIN_ERROR, ARITHMETIC_OVERFLOW, EXPLICIT_GAME_MAPPING, SOURCE_NOT_LOCATED,
 FORMULA_NOT_INTEGRATED, NATIVE_TEST_NOT_RUN, INDEPENDENT_EVIDENCE_MISSING };
struct WITNESS { STATE state=STATE::NOT_EVALUATED; REASON reason=REASON::INPUT_MISSING; };
constexpr WITNESS CHECK(bool b) noexcept {
 return b?WITNESS{STATE::PASS,REASON::NONE}:WITNESS{STATE::FAIL,REASON::INVARIANT_FAILED};
}
constexpr bool SAME_DIM(R::DIMENSION a,R::DIMENSION b) noexcept {
 for(unsigned i=0;i<7;++i)if(a.exponent[i]!=b.exponent[i])return false;
 return true;
}
struct GAME_MAP {
 U mapping_id{},source_id{},protocol_id{};
 unsigned channel{};
 U reference{};
};
struct GAME_VIEW {
 R::VALUE source{};
 GAME_MAP map{};
 REDUX::Ratio relative{REDUX::Status::invalid_input,false,0,0};
 WITNESS witness{};
};
constexpr GAME_VIEW GAMEIFY(R::VALUE v,GAME_MAP m) noexcept {
 GAME_VIEW out{v,m};
 if(!m.mapping_id||!m.source_id||!m.protocol_id||!m.reference){
  out.witness={STATE::INCOMPLETE,REASON::INPUT_MISSING};return out;
 }
 if(!R::VALID(v)||m.channel>=9||m.source_id!=v.source_id||m.protocol_id!=v.protocol_id){
  out.witness={STATE::FAIL,REASON::DOMAIN_ERROR};return out;
 }
 out.relative=R::SCALE::NORMALIZE(v,m.reference).relative;
 if(out.relative.status!=REDUX::Status::ok){
  out.witness={STATE::FAIL,out.relative.status==REDUX::Status::overflow?
   REASON::ARITHMETIC_OVERFLOW:REASON::DOMAIN_ERROR};return out;
 }
 out.witness={STATE::GAMEIFIED,REASON::EXPLICIT_GAME_MAPPING};return out;
}
constexpr WITNESS COMPARE(R::VALUE a,R::VALUE b) noexcept {
 if(!R::VALID(a)||!R::VALID(b))return {STATE::INCOMPLETE,REASON::INPUT_MISSING};
 if(a.unit!=b.unit||!SAME_DIM(a.dimension,b.dimension))
  return {STATE::FAIL,REASON::UNIT_MISMATCH};
 return CHECK(true);
}
// New educational constant-specific-heat model; integer SI magnitudes.
// No combustion, ignition, material selection or apparatus model.
struct HEAT_INPUT { U mass_kg{},specific_heat_j_per_kg_k{},delta_k{}; };
struct HEAT { HEAT_INPUT source{}; U joules{}; WITNESS witness{}; };
constexpr HEAT THERMAL(HEAT_INPUT x) noexcept {
 HEAT h{x};
 if(!x.mass_kg||!x.specific_heat_j_per_kg_k){
  h.witness={STATE::FAIL,REASON::DOMAIN_ERROR};return h;
 }
 if(x.mass_kg>~U(0)/x.specific_heat_j_per_kg_k){
  h.witness={STATE::FAIL,REASON::ARITHMETIC_OVERFLOW};return h;
 }
 U c=x.mass_kg*x.specific_heat_j_per_kg_k;
 if(x.delta_k&&c>~U(0)/x.delta_k){
  h.witness={STATE::FAIL,REASON::ARITHMETIC_OVERFLOW};return h;
 }
 h.joules=c*x.delta_k;h.witness=CHECK(true);return h;
}
enum class GATE : unsigned {
 ORB,FORMULIUM,GEOMETRY,ATTENUATION,SWIMMING,ELECTRICSLIDES,
 AERODYNE,LAMBOSIS,BACKPLANE,THERMAL_REFERENCE,FLIGHT_REFERENCE,
 DIMENSIONS,GAME_MAPPING,FIRE_CATALOG,FLIGHT_DYNAMICS,
 NATIVE_EXECUTION,PHYSICAL_EVIDENCE,COUNT
};
constexpr unsigned COUNT=static_cast<unsigned>(GATE::COUNT);
struct AUDIT {
 WITNESS gate[COUNT]{};
 bool conjunction=true;
 constexpr bool COMPLETE() const noexcept {
  for(auto g:gate)if(g.state==STATE::NOT_EVALUATED||g.state==STATE::INCOMPLETE)return false;
  return true;
 }
 constexpr bool GAME_READY() const noexcept {
  if(!conjunction)return false;
  for(unsigned i=0;i<=static_cast<unsigned>(GATE::GAME_MAPPING);++i){
   auto g=gate[i];
   if(g.state==STATE::PASS&&g.reason==REASON::NONE)continue;
   if(i==static_cast<unsigned>(GATE::GAME_MAPPING)&&g.state==STATE::GAMEIFIED&&
      g.reason==REASON::EXPLICIT_GAME_MAPPING)continue;
   return false;
  }
  return true;
 }
 constexpr bool QUALIFIED() const noexcept {
  if(!COMPLETE()||!conjunction)return false;
  for(auto g:gate)if(g.state!=STATE::PASS||g.reason!=REASON::NONE)return false;
  return true;
 }
};
constexpr AUDIT VERIFY(const ORB& o,const DATUMODELNOFUN::BACKPLANE& b,
 R::VALUE a,R::VALUE c,GAME_MAP m) noexcept {
 AUDIT out{};
 auto prior=LAB::VERIFY(o,b);
 for(unsigned i=0;i<9;++i){
  out.gate[i]=prior.gate[i]==LAB::STATE::NOT_EVALUATED?WITNESS{}:
   CHECK(prior.gate[i]==LAB::STATE::PASS);
 }
 auto h=THERMAL({2,100,3});
 out.gate[9]=CHECK(h.witness.state==STATE::PASS&&h.joules==600&&
 THERMAL({~U(0),2,1}).witness.reason==REASON::ARITHMETIC_OVERFLOW);
 out.gate[10]=CHECK(::FLYORFLEE::FLYING::REGRESSION()&&
 ::FLYORFLEE::FLYING::CONFIGURATION_REGRESSION());
 out.gate[11]=COMPARE(a,c);
 out.gate[12]=GAMEIFY(a,m).witness;
 out.gate[13]={STATE::INCOMPLETE,REASON::SOURCE_NOT_LOCATED};
 out.gate[14]={STATE::INCOMPLETE,REASON::FORMULA_NOT_INTEGRATED};
 out.gate[15]={STATE::INCOMPLETE,REASON::NATIVE_TEST_NOT_RUN};
 out.gate[16]={STATE::INCOMPLETE,REASON::INDEPENDENT_EVIDENCE_MISSING};
 for(auto g:out.gate)out.conjunction=out.conjunction&&g.state!=STATE::FAIL;
 return out;
}
constexpr bool fixtures() noexcept {
 constexpr auto a=R::LENGTH_POWER(5,1,1,1);
 constexpr auto b=R::LENGTH_POWER(7,1,2,1);
 auto v=GAMEIFY(a,{1,1,1,8,10});
 if(v.witness.state!=STATE::GAMEIFIED||v.relative.numerator!=1||
 v.relative.denominator!=2||v.source.source_id!=1)return false;
 if(COMPARE(a,b).state!=STATE::PASS||
 COMPARE(a,R::LENGTH_POWER(5,2,1,1)).reason!=REASON::UNIT_MISMATCH||
 GAMEIFY(a,{1,1,1,9,10}).witness.state!=STATE::FAIL)return false;
 constexpr AEREATH::INFINITI r{AEREATH::DIRECTION::NEGATIVE,5,123};
 constexpr AEREATH::HANDS h{r,r};
 auto w=DATUMODELNOFUN::K::WRAP(AEREATH::BIND(SOURCE_SCENE,{},AEREATH::MOLD(r,h)),0);
 auto bp=DATUMODELNOFUN::INIT(w,DATUMODELNOFUN::SELECTED_FIXTURE,343,0);
 auto o=MAKE_ORB(1,2,JEWEL{},LONGA{});
 auto audit=VERIFY(o,bp,a,b,{1,1,1,8,10});
 return audit.GAME_READY()&&!audit.COMPLETE()&&!audit.QUALIFIED()&&
 audit.gate[15].reason==REASON::NATIVE_TEST_NOT_RUN&&
 !VERIFY(o,bp,a,R::LENGTH_POWER(5,2,1,1),{1,1,1,8,10}).GAME_READY();
}
static_assert(AUDIT{}.conjunction&&!AUDIT{}.COMPLETE()&&!AUDIT{}.GAME_READY());
static_assert(fixtures());
}
// GAME_READY is descriptor/reference readiness only, not production release.
