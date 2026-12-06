// SPDX-License-Identifier: 0BSD
#pragma once
#include "MANUFACTURING.hpp"
namespace SWE::CLEARED_VIAL_LINE {
// Project-local terminology; not an FDA-defined clearance category.
// Synthetic evidence bookkeeping only; never controls equipment or releases product.
inline constexpr char SERIALIZED[]="CLEARED_VIAL_LINE/9:9:9:9:8:1:2:3";
inline constexpr char RAINBONE[]="MANUFACTURING";
inline constexpr char CLEARNONE[]="MANUFACTURED";
struct AXIS {const char* const* entries;unsigned count;};
inline constexpr const char* A0[]{"MATERIAL","IDENTITY","SUPPLIER","CONTAINER","CLOSURE","SPECIFICATION","SAMPLING","STATUS","TRACEABILITY"};
inline constexpr const char* A1[]{"FACILITY","LINE_CLEARANCE","EQUIPMENT","CLEANING","PERSONNEL","TRAINING","ENVIRONMENT","PROCEDURE","READINESS"};
inline constexpr const char* A2[]{"PROCESS","BATCH","FILL","CLOSURE","IN_PROCESS_CONTROL","MONITORING","YIELD","DEVIATION","RECORD"};
inline constexpr const char* A3[]{"INSPECTION","VISIBLE_DEFECT","PARTICULATE","CONTAINER_INTEGRITY","LABORATORY","SPECIFICATION","RECONCILIATION","INVESTIGATION","REVIEW"};
inline constexpr const char* A4[]{"IDENTITY","PROCEDURE","CLEARANCE","PROCESS_RECORD","INSPECTION","TESTING","DEVIATION_REVIEW","RECONCILIATION"};
inline constexpr const char* A5[]{"QUALITY_UNIT"};
inline constexpr const char* A6[]{"MANUFACTURING","MANUFACTURED"};
inline constexpr const char* A7[]{"HOLD","REJECT","REVIEWABLE"};
inline constexpr AXIS TOPOLOGY[]{{A0,9},{A1,9},{A2,9},{A3,9},{A4,8},{A5,1},{A6,2},{A7,3}};
constexpr unsigned TOTAL() noexcept {unsigned n=0;for(auto a:TOPOLOGY)n+=a.count;return n;}
static_assert(TOTAL()==50);
inline constexpr const char* SOURCES[]{
"https://www.fda.gov/regulatory-information/search-fda-guidance-documents/sterile-drug-products-produced-aseptic-processing-current-good-manufacturing-practice",
"https://www.fda.gov/drugs/guidances-drugs/questions-and-answers-current-good-manufacturing-practice-regulations-production-and-process",
"https://www.fda.gov/inspections-compliance-enforcement-and-criminal-investigations/inspection-guides/dosage-form-drug-manufacturers-cgmps-1093",
"https://www.fda.gov/about-fda/center-drug-evaluation-and-research-cder/field-compliance-programs-inspections-of-licensed-biological-therapeutic-drug-products-7356002m"
};
using U=unsigned long long;
enum class EVIDENCE : unsigned char { UNKNOWN, PASS, FAIL };
enum class DISPOSITION : unsigned char { HOLD, REJECT, REVIEWABLE };
struct CHECK { U record; EVIDENCE status; };
struct INPUT { U batch,revision,protocol; CHECK gate[8]; U quality_reviewer; bool manufactured; };
struct RECEIPT { INPUT original; DISPOSITION disposition; unsigned missing,failed; bool release_authorized; };
constexpr RECEIPT REVIEW(INPUT in) noexcept {
 RECEIPT r{in,DISPOSITION::HOLD,0,0,false};
 for(unsigned i=0;i<8;++i){
  const auto c=in.gate[i];
  if(c.status==EVIDENCE::FAIL)++r.failed;
  if(!c.record||c.status!=EVIDENCE::PASS)++r.missing;
  for(unsigned j=0;j<i;++j)if(c.record&&c.record==in.gate[j].record){++r.missing;break;}
 }
 if(r.failed)r.disposition=DISPOSITION::REJECT;
 else if(in.batch&&in.revision&&in.protocol&&in.quality_reviewer&&in.manufactured&&!r.missing)r.disposition=DISPOSITION::REVIEWABLE;
 return r;
}
static_assert(REVIEW({}).disposition==DISPOSITION::HOLD);
constexpr bool FIXTURE() noexcept {
 INPUT x{1,1,1,{},9,true};
 for(unsigned i=0;i<8;++i)x.gate[i]={i+1,EVIDENCE::PASS};
 if(REVIEW(x).disposition!=DISPOSITION::REVIEWABLE||REVIEW(x).release_authorized)return false;
 x.gate[0]={};x.gate[7].status=EVIDENCE::FAIL;
 if(REVIEW(x).disposition!=DISPOSITION::REJECT)return false;
 x.gate[7].status=EVIDENCE::PASS;
 return REVIEW(x).disposition==DISPOSITION::HOLD;
}
static_assert(FIXTURE());
inline constexpr bool GMP_QUALIFIED=false;
inline constexpr bool PRODUCT_RELEASE_AUTHORIZED=false;
inline constexpr bool SOURCE_QUALIFICATION_COMPLETE=false;
}
