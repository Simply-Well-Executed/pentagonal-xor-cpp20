// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_LOT21_REPLICA.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21::REPLICATED_STORE {
// Fixed primary, no automatic promotion. Backend must provide genuinely
// distinct stable stores, exclusive primary publication, and exact readback.
// No quorum can authorize a resend after any pre-existing intent.
enum class WRITE { NEW,EXISTS,FAILED };
template<unsigned N,class BACKEND> class STORE {
 static_assert(N>=1&&N<=8);
 BACKEND& backend_;
 U members_[N+1]{};
 bool armed_=false,spent_=false;
 RECORD initial_{};
 unsigned intent_count_{},result_count_{};
 bool membership() const noexcept {
  for(unsigned i=0;i<=N;++i){
   if(!members_[i])return false;
   for(unsigned j=0;j<i;++j)if(members_[i]==members_[j])return false;
  }
  return true;
 }
 bool exact(unsigned i,KIND k,const WIRE& expected) noexcept {
  const auto o=backend_.observe(members_[i],initial_,k);
  return o.state==PRESENCE::PRESENT&&REPLICA_CUSTODY::equal_wire(o.wire,expected);
 }
public:
 STORE(BACKEND& b,const U (&members)[N+1]) noexcept:backend_(b){
  for(unsigned i=0;i<=N;++i)members_[i]=members[i];
 }
 STORE(const STORE&)=delete;STORE& operator=(const STORE&)=delete;
 unsigned intent_count() const noexcept{return intent_count_;}
 unsigned result_count() const noexcept{return result_count_;}
 bool persist_new(const RECORD& r) noexcept {
  WIRE w{};if(!membership()||!encode(r,w))return false;
  if(r.kind==KIND::INTENT){
   if(spent_)return false;spent_=true;initial_=r;
   // Refuse a previously observed intent/result on any member.
   // Unreadable spare also holds admission: safety over availability.
   for(unsigned i=0;i<=N;++i)
    if(backend_.observe(members_[i],r,KIND::INTENT).state!=PRESENCE::MISSING||
       backend_.observe(members_[i],r,KIND::RESULT).state!=PRESENCE::MISSING)return false;
   // Only a fresh primary create grants a candidate permit.
   if(backend_.publish(members_[0],r)!=WRITE::NEW||!exact(0,KIND::INTENT,w))return false;
   intent_count_=1;
   for(unsigned i=1;i<=N;++i){
    const auto status=backend_.publish(members_[i],r);
    if(status==WRITE::EXISTS)return false;
    if(status==WRITE::NEW){if(!exact(i,KIND::INTENT,w))return false;++intent_count_;}
   }
   armed_=intent_count_>=N;return armed_;
  }
  if(!armed_||!same_intent(initial_,r))return false;
  armed_=false;
  WIRE expected_intent{};if(!encode(initial_,expected_intent))return false;
  // Primary result must be persisted before secondary result publication.
  if(!exact(0,KIND::INTENT,expected_intent)||
     backend_.publish(members_[0],r)!=WRITE::NEW||!exact(0,KIND::RESULT,w))return false;
  result_count_=1;
  for(unsigned i=1;i<=N;++i){
   if(!exact(i,KIND::INTENT,expected_intent))continue;
   const auto status=backend_.publish(members_[i],r);
   if(status==WRITE::EXISTS)return false;
   if(status==WRITE::NEW){if(!exact(i,KIND::RESULT,w))return false;++result_count_;}
  }
  return result_count_>=N;
 }
};
inline constexpr bool AUTO_PROMOTION=false,AUTO_RETRY=false,RELEASE_HOLD=true;
}
