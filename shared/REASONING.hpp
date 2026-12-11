// SPDX-License-Identifier: 0BSD
#pragma once
#include "INCLINATION.hpp"
#include "CABESA.hpp"
namespace SWE::REASONING {
using U=unsigned long long;
using VERDICT=CABESA::VERDICT;
inline constexpr char SERIALIZED[]="REASONING>REASON>CABESA>MCQ9>REASONABLE";
struct REASON { U claim,revision,protocol,evidence; VERDICT proposed; };
struct INPUT { REASON reason; CABESA::PASS pass[CABESA::MAX_PASSES]; unsigned count; };
enum class STATUS : unsigned char { HOLD, CONFLICT, REASONABLE };
struct RECEIPT { INPUT original; CABESA::RECEIPT review; STATUS status; };
// Reasonable means provisionally supported, not legally cleared or absolute truth.
constexpr RECEIPT REVIEW(INPUT in) noexcept {
 RECEIPT r{in,{},STATUS::HOLD};
 const auto x=in.reason;
 if(!x.claim||!x.revision||!x.protocol||!x.evidence||in.count>CABESA::MAX_PASSES)return r;
 for(unsigned i=0;i<in.count;++i){
  const auto p=in.pass[i];
  if(p.claim!=x.claim||p.revision!=x.revision||p.protocol!=x.protocol){
   r.status=STATUS::CONFLICT;return r;
  }
 }
 r.review=CABESA::REVIEW(in.pass,in.count);
 if(r.review.conflict){r.status=STATUS::CONFLICT;return r;}
 if(r.review.verdict!=VERDICT::UNKNOWN&&r.review.verdict==x.proposed)
  r.status=STATUS::REASONABLE;
 return r;
}
constexpr INPUT FIXTURE() noexcept {
 INPUT in{};in.reason={1,1,1,1,VERDICT::AFFIRMED};in.count=2;
 for(unsigned i=0;i<2;++i){
  auto& p=in.pass[i];p.claim=1;p.revision=1;p.protocol=1;p.evidence=i+2;p.reviewer=i+1;
  p.current=true;p.independent=true;p.verdict=VERDICT::AFFIRMED;
  for(unsigned j=0;j<9;++j)p.answers[j]=LEGAL::COPYRIGHT::MCQ9::KEY[j];
 }
 return in;
}
static_assert(REVIEW({}).status==STATUS::HOLD);
static_assert(REVIEW(FIXTURE()).status==STATUS::REASONABLE);
constexpr bool NEGATIVE() noexcept {
 auto in=FIXTURE();in.pass[1].revision=2;
 if(REVIEW(in).status!=STATUS::CONFLICT)return false;
 in=FIXTURE();in.pass[1].reviewer=1;
 if(REVIEW(in).status!=STATUS::HOLD)return false;
 in=FIXTURE();in.pass[1].contradiction=true;
 return REVIEW(in).status==STATUS::CONFLICT;
}
static_assert(NEGATIVE());
inline constexpr bool SELF_TEST_IS_INDEPENDENT=false;
inline constexpr bool AUTOMATIC_REPEAT=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
