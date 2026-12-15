// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PRECISION_COLLECT.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION::REVIEW {
inline constexpr unsigned TARGETS=ROSTER::automatic_count+1;
inline constexpr unsigned RUNS=2*TARGETS;
struct BUILD {U target{};H::Digest executable{};};
struct EVIDENCE {
 RECEIPT receipt{};
 const wchar_t* log{};
};
struct REPORT {
 ACCOUNT account{};
 U checked_logs{},unavailable_logs{},contradicted_logs{};
 bool complete=false;
};
// Build roster is independently retained. Every target must occur once.
// Manual target retains its separate execution policy.
constexpr bool slots(const BUILD (&builds)[TARGETS],SLOT (&out)[RUNS]) noexcept {
 SLOT candidate[RUNS]{};
 for(unsigned j=0;j<TARGETS;++j){
  const U id=j<ROSTER::automatic_count?U(j)+1:ROSTER::manual_id;
  const BUILD* found=nullptr;
  for(const auto& b:builds)if(b.target==id){
   if(found)return false;
   found=&b;
  }
  if(!found||!present(found->executable))return false;
  candidate[2*j]={id,1,found->executable};
  candidate[2*j+1]={id,2,found->executable};
 }
 for(unsigned j=0;j<RUNS;++j)out[j]=candidate[j];
 return true;
}
// Detached review never changes original receipts. Log verification is
// distinct from structural admission and does not authenticate execution.
template<class HASHER> bool review(HASHER& hash,const CONTEXT& context,
 const BUILD (&builds)[TARGETS],const EVIDENCE* evidence,unsigned count,
 REPORT& out) noexcept {
 if(count>RUNS||(count&&!evidence))return false;
 SLOT roster[RUNS]{};
 if(!slots(builds,roster))return false;
 RECEIPT receipts[RUNS]{};
 for(unsigned j=0;j<count;++j)receipts[j]=evidence[j].receipt;
 REPORT r{};
 if(!reconcile(context,roster,receipts,count,r.account))return false;
 for(unsigned j=0;j<count;++j){
  const auto& e=evidence[j];
  const SLOT* expected=nullptr;
  for(const auto& s:roster)if(same_slot(s,e.receipt.slot))expected=&s;
  if(!expected)return false;
  const auto result=assess(context,*expected,&e.receipt);
  if(result!=RESULT::PASS&&result!=RESULT::FAIL)continue;
  H::Digest observed{};
  if(!e.log||!*e.log||hash(e.log,observed)!=NATIVE::IO::OBSERVED)
   ++r.unavailable_logs;
  else if(!H::equal(observed,e.receipt.log))++r.contradicted_logs;
  else ++r.checked_logs;
 }
 r.complete=r.account.passed+r.account.failed==RUNS&&r.checked_logs==RUNS;
 out=r;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
