// SPDX-License-Identifier: 0BSD
#pragma once
#include "../include/JSTAR_Independent_SHA256.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION {
namespace H=::JSTAR::IndependentSHA256;
using U=H::U64;
struct GIT_ID { H::Byte bytes[20]{}; };
constexpr bool present(const GIT_ID& x) noexcept {
 for(auto b:x.bytes)if(b)return true;return false;
}
constexpr bool present(const H::Digest& x) noexcept {
 for(auto b:x.bytes)if(b)return true;return false;
}
constexpr bool same(const GIT_ID& a,const GIT_ID& b) noexcept {
 for(unsigned j=0;j<20;++j)if(a.bytes[j]!=b.bytes[j])return false;return true;
}
struct CONTEXT {
 GIT_ID commit{},tree{};
 H::Digest configuration{},protocol{};
};
constexpr bool valid(const CONTEXT& c) noexcept {
 return present(c.commit)&&present(c.tree)&&present(c.configuration)&&present(c.protocol);
}
constexpr bool same(const CONTEXT& a,const CONTEXT& b) noexcept {
 return same(a.commit,b.commit)&&same(a.tree,b.tree)&&
 H::equal(a.configuration,b.configuration)&&H::equal(a.protocol,b.protocol);
}
enum class RESULT {NOT_RUN,PASS,FAIL,INVALID,MISSING_EVIDENCE};
struct SLOT {U target{},pass{};H::Digest executable{};};
struct RECEIPT {
 CONTEXT context{}; SLOT slot{};H::Digest log{};
 bool executed=false;U exit_code{};
};
constexpr bool same_slot(const SLOT& a,const SLOT& b) noexcept {
 return a.target==b.target&&a.pass==b.pass;
}
constexpr bool valid(const SLOT& s) noexcept {
 return s.target&&(s.pass==1||s.pass==2)&&present(s.executable);
}
constexpr RESULT assess(const CONTEXT& expected,const SLOT& slot,const RECEIPT* r) noexcept {
 if(!valid(expected)||!valid(slot))return RESULT::INVALID;
 if(!r)return RESULT::NOT_RUN;
 if(!valid(r->context)||!same(expected,r->context)||!same_slot(slot,r->slot)||
 !H::equal(slot.executable,r->slot.executable)||r->exit_code>0xffffffffULL)
  return RESULT::INVALID;
 if(!r->executed)return r->exit_code||present(r->log)?RESULT::INVALID:RESULT::NOT_RUN;
 if(!present(r->log))return RESULT::MISSING_EVIDENCE;
 return r->exit_code==0?RESULT::PASS:RESULT::FAIL;
}
struct ACCOUNT {
 U planned{},not_run{},passed{},failed{},invalid{},missing{};
 constexpr bool conserved() const noexcept {
  U remaining=planned;
  const U fields[]={not_run,passed,failed,invalid,missing};
  for(U v:fields){if(v>remaining)return false;remaining-=v;}
  return remaining==0;
 }
};
// Caller supplies the complete frozen roster, independently retained build
// digests and observed process exit receipts. No source or log authentication.
template<unsigned N> constexpr bool reconcile(const CONTEXT& expected,
 const SLOT (&slots)[N],const RECEIPT* receipts,unsigned count,ACCOUNT& out) noexcept {
 static_assert(N>0&&N<=8192);
 if(!valid(expected)||count>N||(count&&!receipts))return false;
 for(unsigned j=0;j<N;++j){
  if(!valid(slots[j]))return false;
  for(unsigned k=0;k<j;++k){
   if(same_slot(slots[j],slots[k]))return false;
   if(slots[j].target==slots[k].target&&
      !H::equal(slots[j].executable,slots[k].executable))return false;
  }
 }
 for(unsigned j=0;j<count;++j){
  bool found=false;
  for(const auto& s:slots)if(same_slot(s,receipts[j].slot))found=true;
  if(!found)return false;
  for(unsigned k=0;k<j;++k)if(same_slot(receipts[j].slot,receipts[k].slot))return false;
 }
 ACCOUNT a{};a.planned=N;
 for(const auto& s:slots){
  const RECEIPT* r=nullptr;
  for(unsigned j=0;j<count;++j)if(same_slot(s,receipts[j].slot))r=receipts+j;
  switch(assess(expected,s,r)){
  case RESULT::NOT_RUN:++a.not_run;break;
  case RESULT::PASS:++a.passed;break;
  case RESULT::FAIL:++a.failed;break;
  case RESULT::INVALID:++a.invalid;break;
  case RESULT::MISSING_EVIDENCE:++a.missing;break;
  }
 }
 if(!a.conserved())return false;
 out=a;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
