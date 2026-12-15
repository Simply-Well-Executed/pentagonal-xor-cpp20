// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_LOT21_COORDINATOR.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21::REPLICA_CUSTODY {
// Independent storage observations, not operational ODBD votes.
// Expected membership is supplied by the owner; no self-enrollment.
struct COPY {U node{};OBSERVED intent{},result{};};
struct REPORT {
 RECOVERY state=RECOVERY::HOLD;
 unsigned intents{},results{},missing{},unreadable{};
 bool agreement=false;
};
constexpr bool equal_wire(const WIRE& a,const WIRE& b) noexcept {
 for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
constexpr bool known(PRESENCE p) noexcept {
 return p==PRESENCE::MISSING||p==PRESENCE::PRESENT||p==PRESENCE::UNREADABLE;
}
template<unsigned N> constexpr REPORT inspect(const RECORD& expected,
 const U (&members)[N+1],const COPY (&copies)[N+1]) noexcept {
 static_assert(N>=1&&N<=8);
 REPORT r{};WIRE canonical{};
 if(expected.kind!=KIND::INTENT||!encode(expected,canonical)){r.state=RECOVERY::CONTRADICTED;return r;}
 WIRE result_wire{};RECOVERY result_state=RECOVERY::HOLD;
 for(unsigned i=0;i<=N;++i){
  const auto& c=copies[i];
  if(!members[i]||c.node!=members[i]||!known(c.intent.state)||!known(c.result.state)){
   r.state=RECOVERY::CONTRADICTED;return r;}
  for(unsigned j=0;j<i;++j)if(members[i]==members[j]){r.state=RECOVERY::CONTRADICTED;return r;}
  if(c.intent.state==PRESENCE::PRESENT){
   if(!equal_wire(c.intent.wire,canonical)){r.state=RECOVERY::CONTRADICTED;return r;}
   ++r.intents;
  }
  if(c.result.state==PRESENCE::PRESENT){
   RECORD b{};
   if(!decode(c.result.wire,b)||b.kind!=KIND::RESULT||!same_intent(expected,b)||
      c.intent.state==PRESENCE::MISSING){r.state=RECOVERY::CONTRADICTED;return r;}
   if(r.results&&!equal_wire(result_wire,c.result.wire)){r.state=RECOVERY::CONTRADICTED;return r;}
   result_wire=c.result.wire;
   result_state=b.receipt.result==W::RESULT::ACCEPTED?RECOVERY::ACCEPTED:
     b.receipt.result==W::RESULT::REJECTED?RECOVERY::REJECTED:RECOVERY::RECONCILE;
   // Count only paired, independently readable intent and result.
   ++r.results;
  }
  if(c.intent.state==PRESENCE::MISSING||c.result.state==PRESENCE::MISSING)++r.missing;
  if(c.intent.state==PRESENCE::UNREADABLE||c.result.state==PRESENCE::UNREADABLE)++r.unreadable;
 }
 unsigned paired=0;
 for(const auto& c:copies)if(c.intent.state==PRESENCE::PRESENT&&c.result.state==PRESENCE::PRESENT)++paired;
 r.agreement=true;
 if(r.intents<N)return r;
 r.state=paired>=N?result_state:RECOVERY::RECONCILE;
 return r;
}
// This is read-only evidence aggregation. It never grants a second send,
// repairs an external effect, or substitutes for physical storage replication.
inline constexpr bool AUTO_RETRY=false,RELEASE_HOLD=true;
}
