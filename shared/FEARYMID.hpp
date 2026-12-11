// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONULONGATHOLE.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID {
using U = unsigned long long;
constexpr unsigned TOTAL=243, DIMENSIONS=5;
enum class CONDITION:unsigned { UNKNOWN, MATCH, CONFLICT };
enum class ACTION:unsigned { NONE, ACQUIRE, INVESTIGATE };
enum class STEP:unsigned { READY, DEFERRED, COMPLETE, INVALID };
struct CELL { unsigned index; CONDITION axis[DIMENSIONS]; };
struct CURSOR { U protocol; unsigned next; };
struct BUDGET { U used, limit; };
struct PLAN { ACTION axis[DIMENSIONS]; unsigned count; };
constexpr bool reserve(BUDGET& b,U amount) noexcept {
 if(b.used>b.limit||amount>b.limit-b.used)return false;
 b.used+=amount;return true;
}
constexpr bool release(BUDGET& b,U amount) noexcept {
 if(b.used>b.limit||amount>b.used)return false;
 b.used-=amount;return true;
}
constexpr bool resize(BUDGET& b,U limit,U ceiling) noexcept {
 if(b.used>b.limit||limit<b.used||limit>ceiling)return false;
 b.limit=limit;return true;
}
constexpr bool decode(unsigned index,CELL& out) noexcept {
 if(index>=TOTAL)return false;
 CELL c{};c.index=index;
 for(unsigned i=0;i<DIMENSIONS;++i){
  c.axis[i]=static_cast<CONDITION>(index%3);index/=3;
 }
 out=c;return true;
}
constexpr bool encode(const CELL& c,unsigned& out) noexcept {
 unsigned n=0,p=1;
 for(unsigned i=0;i<DIMENSIONS;++i){
  const auto d=static_cast<unsigned>(c.axis[i]);
  if(d>2)return false;
  n+=d*p;p*=3;
 }
 if(c.index!=n)return false;
 out=n;return true;
}
constexpr bool plan(const CELL& c,PLAN& out) noexcept {
 unsigned n=0;if(!encode(c,n))return false;
 PLAN p{};
 for(unsigned i=0;i<DIMENSIONS;++i){
  p.axis[i]=c.axis[i]==CONDITION::CONFLICT?ACTION::INVESTIGATE:
            c.axis[i]==CONDITION::UNKNOWN?ACTION::ACQUIRE:ACTION::NONE;
  if(p.axis[i]!=ACTION::NONE)++p.count;
 }
 out=p;return true;
}
// One outstanding cell at a time. Budget units are abstract work slots,
// not bytes. Caller supplies the authorization; planning executes nothing.
struct SESSION { CURSOR cursor; BUDGET budget; bool pending; unsigned slots; };
constexpr bool valid(const SESSION& s,U protocol) noexcept {
 return protocol!=0&&s.cursor.protocol==protocol&&s.cursor.next<=TOTAL&&
 s.budget.used<=s.budget.limit&&
 (s.pending?(s.cursor.next<TOTAL&&s.slots>=1&&s.slots<=6&&
 s.slots<=s.budget.used):s.slots==0);
}
constexpr STEP prepare(SESSION& s,U protocol,bool authorized,
 CELL& cell,PLAN& work) noexcept {
 if(!valid(s,protocol))return STEP::INVALID;
 if(s.cursor.next==TOTAL)return STEP::COMPLETE;
 if(s.pending||!authorized)return STEP::DEFERRED;
 CELL c{};PLAN p{};
 if(!decode(s.cursor.next,c)||!plan(c,p))return STEP::INVALID;
 const unsigned slots=1+p.count;
 if(!reserve(s.budget,slots))return STEP::DEFERRED;
 s.pending=true;s.slots=slots;cell=c;work=p;return STEP::READY;
}
// Durable acknowledgment is a caller assertion in this reference.
// On failure, the same pending cell is retained; no cursor advancement.
constexpr STEP acknowledge(SESSION& s,U protocol,unsigned index,
 bool durable) noexcept {
 if(!valid(s,protocol)||!s.pending||index!=s.cursor.next)return STEP::INVALID;
 if(!durable)return STEP::DEFERRED;
 if(!release(s.budget,s.slots))return STEP::INVALID;
 s.pending=false;s.slots=0;++s.cursor.next;
 return s.cursor.next==TOTAL?STEP::COMPLETE:STEP::READY;
}
// Reconstruct only from an externally validated acknowledged cursor.
// No assertion of durable storage or authenticated checkpoint is made.
constexpr bool resume(SESSION& out,CURSOR c,U protocol,U capacity) noexcept {
 if(!protocol||c.protocol!=protocol||c.next>TOTAL)return false;
 out={c,{0,capacity},false,0};return true;
}
constexpr bool fixtures() noexcept {
 SESSION s{{7,0},{0,0},false,0};CELL c{};PLAN p{};
 if(prepare(s,7,true,c,p)!=STEP::DEFERRED||s.cursor.next!=0)return false;
 if(!resize(s.budget,6,6)||resize(s.budget,7,6))return false;
 if(prepare(s,7,false,c,p)!=STEP::DEFERRED)return false;
 for(unsigned i=0;i<TOTAL;++i){
  if(prepare(s,7,true,c,p)!=STEP::READY||c.index!=i)return false;
  unsigned j=TOTAL;if(!encode(c,j)||j!=i)return false;
  if(prepare(s,7,true,c,p)!=STEP::DEFERRED)return false;
  if(acknowledge(s,7,i,false)!=STEP::DEFERRED||s.cursor.next!=i)return false;
  if(acknowledge(s,7,i+1,true)!=STEP::INVALID)return false;
  if(resize(s.budget,0,6))return false;
  const auto r=acknowledge(s,7,i,true);
  if(r!=(i+1==TOTAL?STEP::COMPLETE:STEP::READY)||s.budget.used)return false;
  SESSION recovered{};
  if(!resume(recovered,s.cursor,7,6))return false;
  s=recovered;
 }
 if(prepare(s,7,true,c,p)!=STEP::COMPLETE||decode(TOTAL,c))return false;
 if(resume(s,{8,0},7,6)||resume(s,{7,244},7,6))return false;
 BUDGET b{~U{0}-1,~U{0}};
 if(reserve(b,2)||!reserve(b,1)||reserve(b,1))return false;
 return !release(b,0- U{0})?false:!resize(b,0,~U{0});
}
static_assert(fixtures());
}
