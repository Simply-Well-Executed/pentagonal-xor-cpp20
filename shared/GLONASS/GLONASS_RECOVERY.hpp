// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_CENTRAL_AXIOM.hpp"
#include "../RULER.hpp"
#include "../OPTIMAL_TIMELINE.hpp"
namespace GLONASS::RECOVERY {
namespace C=CENTRAL_AXIOM;
namespace R=SWE::physical_sciences::RULER;
namespace O=DAVINCI::OPTIMAL::TIMELINE;
using C::U;
enum class RESULT:unsigned { HOLD=1,CONTRADICTION,MATCHED };
struct RECORD {
 C::SUBJECT subject{};
 U original_record{},recovered_record{};
 C::REPORT qualification{};
 RESULT state=RESULT::HOLD;
};
constexpr bool EXACT(const R::VALUE& a,const R::VALUE& b) noexcept {
 if(!R::VALID(a)||!R::VALID(b)||a.exact.status!=b.exact.status||
 a.exact.negative!=b.exact.negative||a.exact.numerator!=b.exact.numerator||
 a.exact.denominator!=b.exact.denominator||a.unit!=b.unit||a.kind!=b.kind||
 a.source_id!=b.source_id||a.protocol_id!=b.protocol_id||
 a.uncertainty_id!=b.uncertainty_id||a.calibration_id!=b.calibration_id)return false;
 for(unsigned i=0;i<7;++i)if(a.dimension.exponent[i]!=b.dimension.exponent[i])return false;
 return true;
}
constexpr RECORD RULER(const R::VALUE& original,const R::VALUE& recovered,C::SUBJECT s,C::HALO h,C::PERMANENCE p) noexcept {
 RECORD r{s,p.storage_record,p.recovery_record,C::QUALIFY(s,h,p)};
 if(s.domain!=C::DOMAIN::RULER||original.protocol_id!=s.protocol||
 !EXACT(original,recovered)||r.qualification.state==C::RESULT::REJECTED){
 r.state=RESULT::CONTRADICTION;return r;}
 if(r.qualification.state==C::RESULT::QUALIFIED)r.state=RESULT::MATCHED;
 return r;
}
// A clock projection is not a full world snapshot or durable save.
struct CLOCK_VIEW { O::CLOCK clock{}; U revision{}; };
constexpr CLOCK_VIEW PROJECT(const O::SNAPSHOT& s) noexcept {return {s.clock,s.revision};}
constexpr RECORD OPTIMAL_CLOCK(CLOCK_VIEW a,CLOCK_VIEW b,C::SUBJECT s,C::HALO h,C::PERMANENCE p) noexcept {
 RECORD r{s,p.storage_record,p.recovery_record,C::QUALIFY(s,h,p)};
 if(s.domain!=C::DOMAIN::OPTIMAL||s.revision!=a.revision||
 !O::VALID(a.clock)||!O::VALID(b.clock)||a.revision!=b.revision||
 a.clock.seconds!=b.clock.seconds||a.clock.femtoseconds!=b.clock.femtoseconds||
 r.qualification.state==C::RESULT::REJECTED)r.state=RESULT::CONTRADICTION;
 // Deliberately HOLD even on a clock match: world recovery is not established.
 return r;
}
constexpr bool FIXTURES() noexcept {
 auto a=R::LENGTH_POWER(7,1,1,1);
 C::SUBJECT s{C::DOMAIN::RULER,1,1,1,1};
 C::HALO h{s,1,1,false,false,false};C::PERMANENCE p{s,2,2,1,2,false,false};
 if(RULER(a,a,s,h,p).state!=RESULT::MATCHED)return false;
 auto b=a;b.dimension.exponent[0]=2;
 if(RULER(a,b,s,h,p).state!=RESULT::CONTRADICTION)return false;
 b=a;b.source_id=2;
 if(RULER(a,b,s,h,p).state!=RESULT::CONTRADICTION)return false;
 p.awaits_external_custody_review=true;
 if(RULER(a,a,s,h,p).state!=RESULT::HOLD)return false;
 s.domain=C::DOMAIN::OPTIMAL;h.subject=s;p.subject=s;p.awaits_external_custody_review=false;
 CLOCK_VIEW x{{1,2},1},y=x;
 if(OPTIMAL_CLOCK(x,y,s,h,p).state!=RESULT::HOLD)return false;
 y.clock.femtoseconds=3;
 return OPTIMAL_CLOCK(x,y,s,h,p).state==RESULT::CONTRADICTION;
}
static_assert(FIXTURES());
}
