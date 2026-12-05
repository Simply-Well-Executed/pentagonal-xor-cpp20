// SPDX-License-Identifier: 0BSD
#pragma once
#include "ERROR_RECOVERY.hpp"
namespace SWE::physical_sciences::PENTAGONAL_ACAS {
// ACAS is historical inspiration only. This module reviews static software
// documentation evidence. No traffic surveillance, flight control, aircraft
// avoidance algorithms, spatial sensor layouts, or operational recommendations.
using U=REDUX::U;
inline constexpr char SOURCES[]=
 "PRIMARY|https://www.faa.gov/about/office_org/headquarters_offices/avs/offices/afx/afs/afs400/afs410/airborne-collision-avoidance-system-acas\n"
 "SECONDARY|https://www.eurocontrol.int/publication/airborne-collision-avoidance-system-acas-guide\n"
 "TERTIARY_1|https://www.nasa.gov/reference/2-0-fundamentals-of-systems-engineering/\n"
 "TERTIARY_2|https://www.nist.gov/programs-projects/nistsematech-engineering-statistics-handbook\n";
inline constexpr char SERIALIZED[]="PENTAGONAL_ACAS/1|OBSERVATION>COVERAGE>CONSISTENCY>UNCERTAINTY>REVIEW";
inline constexpr char LABORATORY[]="PHYSICS>RULER_SCALE>VALIDATION>ERROR_RECOVERY>STATISTA";
inline constexpr unsigned PRONGS=5;
enum class EVIDENCE : unsigned char { UNKNOWN, SUPPORTS, CONTRADICTS };
enum class RESULT : unsigned char { HOLD, CONFLICT, REVIEWABLE };
namespace OBSERVATION {
 inline constexpr char TOPOLOGY[]="SOURCE>RECORD>PROVENANCE";
 struct RECORD { U record_id,source_family,scope_id; EVIDENCE state; };
}
namespace COVERAGE {
 inline constexpr char TOPOLOGY[]="REQUIRED_SCOPE>EXAMINED_SCOPE>MISSING_SCOPE";
}
namespace CONSISTENCY {
 inline constexpr char TOPOLOGY[]="CLAIM>COMPARISON>AGREEMENT_OR_CONFLICT";
}
namespace UNCERTAINTY {
 inline constexpr char TOPOLOGY[]="KNOWN>UNKNOWN>DEPENDENCE>LIMITATIONS";
}
namespace REVIEW {
 inline constexpr char TOPOLOGY[]="EVIDENCE>VALIDATION>HOLD_OR_REVIEWABLE";
}
struct INPUT {
 U required_scope[PRONGS];
 OBSERVATION::RECORD record[PRONGS];
 U protocol_id,review_id;
};
struct RECEIPT {
 INPUT original;
 unsigned recorded,covered,distinct_source_families,unknown,conflicts;
 REDUX::Ratio scope_fraction;
 RESULT result;
 bool independence_established,release_authorized;
};
// Scope IDs identify documentation checklist items, not physical space.
// Source-family identifiers are caller-supplied; different IDs do not prove
// independence. Coverage is a count of required checklist items only.
constexpr RECEIPT EVALUATE(INPUT in) noexcept {
 RECEIPT out{in,0,0,0,0,0,{REDUX::Status::invalid_input,false,0,0},RESULT::HOLD,false,false};
 if(!in.protocol_id)return out;
 for(unsigned i=0;i<PRONGS;++i){
  if(!in.required_scope[i])return out;
  for(unsigned j=0;j<i;++j)if(in.required_scope[j]==in.required_scope[i])return out;
 }
 bool examined[PRONGS]{};
 for(unsigned i=0;i<PRONGS;++i){
  const auto r=in.record[i];
  if(!r.record_id||!r.source_family||!r.scope_id||
     (r.state!=EVIDENCE::SUPPORTS&&r.state!=EVIDENCE::CONTRADICTS)){
   ++out.unknown;continue;
  }
  bool duplicate=false,shared=false;
  for(unsigned j=0;j<i;++j){
   const auto p=in.record[j];
   if(p.record_id==r.record_id)duplicate=true;
   if(p.record_id&&p.scope_id&&p.source_family==r.source_family&&
      (p.state==EVIDENCE::SUPPORTS||p.state==EVIDENCE::CONTRADICTS))shared=true;
  }
  if(duplicate){++out.unknown;continue;}
  ++out.recorded;
  if(!shared)++out.distinct_source_families;
  if(r.state==EVIDENCE::CONTRADICTS)++out.conflicts;
  for(unsigned j=0;j<PRONGS;++j)if(r.scope_id==in.required_scope[j])examined[j]=true;
 }
 for(unsigned i=0;i<PRONGS;++i)if(examined[i])++out.covered;
 out.scope_fraction=REDUX::fraction(out.covered,PRONGS);
 if(out.conflicts)out.result=RESULT::CONFLICT;
 else if(out.covered==PRONGS&&!out.unknown&&in.review_id)out.result=RESULT::REVIEWABLE;
 return out;
}
inline constexpr INPUT SYNTHETIC{{1,2,3,4,5},
 {{1,10,1,EVIDENCE::SUPPORTS},{2,10,2,EVIDENCE::SUPPORTS},
  {3,20,3,EVIDENCE::SUPPORTS},{4,30,4,EVIDENCE::SUPPORTS},
  {5,40,5,EVIDENCE::SUPPORTS}},1,2};
inline constexpr auto EXAMPLE=EVALUATE(SYNTHETIC);
static_assert(EXAMPLE.covered==5&&EXAMPLE.distinct_source_families==4);
static_assert(EXAMPLE.result==RESULT::REVIEWABLE&&!EXAMPLE.independence_established&&!EXAMPLE.release_authorized);
constexpr INPUT MISSING() noexcept {auto x=SYNTHETIC;x.record[4]={};return x;}
constexpr INPUT CONFLICTING() noexcept {auto x=SYNTHETIC;x.record[4].state=EVIDENCE::CONTRADICTS;return x;}
constexpr INPUT DUPLICATE() noexcept {auto x=SYNTHETIC;x.record[4]=x.record[0];return x;}
static_assert(EVALUATE(MISSING()).covered==4&&EVALUATE(MISSING()).result==RESULT::HOLD);
static_assert(EVALUATE(CONFLICTING()).result==RESULT::CONFLICT);
static_assert(EVALUATE(DUPLICATE()).result==RESULT::HOLD);
static_assert(ERROR_RECOVERY::PENTAGON::ORDER[4]==ERROR_RECOVERY::PENTAGON::PRONG::STATISTICS);
inline constexpr bool AIRCRAFT_SYSTEM_IMPLEMENTED=false;
inline constexpr bool INDEPENDENT_QUALIFICATION=false;
}
