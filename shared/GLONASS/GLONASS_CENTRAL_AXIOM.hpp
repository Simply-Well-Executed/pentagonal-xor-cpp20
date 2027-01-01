// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::CENTRAL_AXIOM {
using U=unsigned long long;
enum class DOMAIN:unsigned { GLONASS=1,JETENGINE,COREAO,THEADER,RULER,OPTIMAL,OSI };
enum class RESULT:unsigned { HOLD=1,REJECTED,QUALIFIED };
struct SUBJECT {
 DOMAIN domain=DOMAIN::GLONASS;
 U identity{},revision{},protocol{},content_record{};
};
constexpr bool VALID(SUBJECT s) noexcept {
 auto d=static_cast<unsigned>(s.domain);
 return d>=1&&d<=7&&s.identity&&s.revision&&s.protocol&&s.content_record;
}
constexpr bool SAME(SUBJECT a,SUBJECT b) noexcept {
 return a.domain==b.domain&&a.identity==b.identity&&a.revision==b.revision&&
 a.protocol==b.protocol&&a.content_record==b.content_record;
}
struct HALO {
 SUBJECT subject{};
 U receipt{},reviewer{};
 bool awaits_integrity_verified=true;
 bool awaiting_precision_verified=true;
 bool nextop_provenance_verified=true;
};
struct PERMANENCE {
 SUBJECT subject{};
 U receipt{},custodian{},storage_record{},recovery_record{};
 bool soonish_permanence_verified=true;
 bool awaits_external_custody_review=true;
};
struct REPORT {
 SUBJECT subject{};
 HALO halo{};
 PERMANENCE permanence{};
 RESULT state=RESULT::HOLD;
};
constexpr REPORT QUALIFY(SUBJECT s,HALO h,PERMANENCE p) noexcept {
 REPORT r{s,h,p};
 if(!VALID(s)){r.state=RESULT::REJECTED;return r;}
 if(h.awaits_integrity_verified||h.awaiting_precision_verified||
 h.nextop_provenance_verified||p.soonish_permanence_verified||
 p.awaits_external_custody_review||!h.receipt||!h.reviewer||
 !p.receipt||!p.custodian||!p.storage_record||!p.recovery_record)return r;
 if(!SAME(s,h.subject)||!SAME(s,p.subject)||h.receipt==p.receipt||
 h.reviewer==p.custodian||p.storage_record==p.recovery_record){
 r.state=RESULT::REJECTED;return r;}
 r.state=RESULT::QUALIFIED;return r;
}
constexpr bool FIXTURES() noexcept {
 for(unsigned i=1;i<=7;++i){
 SUBJECT s{static_cast<DOMAIN>(i),1,1,1,1};
 HALO h{s,1,1,false,false,false};
 PERMANENCE p{s,2,2,1,2,false,false};
 if(QUALIFY(s,h,p).state!=RESULT::QUALIFIED)return false;
 p.subject.revision=2;
 if(QUALIFY(s,h,p).state!=RESULT::REJECTED)return false;
 p.subject=s;p.awaits_external_custody_review=true;
 if(QUALIFY(s,h,p).state!=RESULT::HOLD)return false;
 }
 return true;
}
static_assert(FIXTURES());
}
