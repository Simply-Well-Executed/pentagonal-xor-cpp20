// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TEMPORAL_WIRE.hpp"
namespace GLONASS::CONCERTO::TORNRADAM {
namespace W=TEMPORAL_WIRE;
namespace H=W::H;
using STATUS=W::STATUS;
enum class DOMAIN:U { ACCOUNTING=1,NETWORK=2,TRAFFIC=3,GRAPHICS=4,DOCUMENT=5,PAGEFILE=6,HISTORY=7,SESSION=8,INDEX=9 };
// Partition semantics are caller-declared and scoped by protocol.
// Row identity is not partition identity; source route remains distinct.
struct KEY {DOMAIN domain{};U protocol{},scope{},datum{};};
struct ROW {KEY key{};U source{},revision{},route{};H::Digest payload{};};
// RADAM is the selected representative within an explicitly scoped partition.
// RODAM remains distinct terminology; no new semantics are inferred here.
enum class CLASS { CURRENT,SUPERSEDED,REVIEW,RADAM=CURRENT };
constexpr bool radam(CLASS state) noexcept {return state==CLASS::RADAM;}
struct RANK {U slot{},rank{};CLASS state{};};
struct REPORT {U rows{},current{},superseded{},review{};H::Digest seal{};};
constexpr bool same(KEY a,KEY b) noexcept {
 return a.domain==b.domain&&a.protocol==b.protocol&&a.scope==b.scope&&a.datum==b.datum;
}
constexpr bool valid(const ROW& r) noexcept {
 if(U(r.key.domain)<1||U(r.key.domain)>9||!r.key.protocol||!r.key.scope||
 !r.key.datum||!r.source||!r.revision||!r.route)return false;
 for(auto b:r.payload.bytes)if(b)return true;return false;
}
// Input manifest commitment retains original order and provenance.
// Preserve the original manifest schema and commitments through the rename.
inline constexpr U SCHEMA=0x43545343524c0001ULL;
constexpr bool digest(const ROW* rows,U count,H::Digest& out) noexcept {
 if(!rows||!count||count>4096)return false;
 H::Stream h;W::Byte w[8]{};
 const U header[]={SCHEMA,count};
 for(U x:header){W::B::put(w,x);if(!h.update(w,8))return false;}
 for(U i=0;i<count;++i){
  const auto& r=rows[i];if(!valid(r))return false;
  const U fields[]={U(r.key.domain),r.key.protocol,r.key.scope,r.key.datum,r.source,r.revision,r.route};
  for(U x:fields){W::B::put(w,x);if(!h.update(w,8))return false;}
  if(!h.update(r.payload.bytes,32))return false;
 }
 return h.finish(out);
}
// REDUXTUN: one bounded, bespoke read-only reconciliation after a change.
// Equal revisions with different payloads block selection for the partition.
// Equal revisions with identical payloads retain every route; representative
// is lowest source then route. Exact repeated identity uses original slot.
constexpr bool earlier(const ROW& a,U ai,const ROW& b,U bi) noexcept {
 if(a.revision!=b.revision)return a.revision>b.revision;
 if(a.source!=b.source)return a.source<b.source;
 if(a.route!=b.route)return a.route<b.route;
 return ai<bi;
}
template<unsigned N>constexpr STATUS reduxtun(const ROW* rows,U count,
 const H::Digest* anchor,RANK(&out)[N],REPORT& report) noexcept {
 static_assert(N>=1&&N<=4096);
 H::Digest seal{};
 if(!digest(rows,count,seal))return STATUS::REJECTED;
 if(!anchor)return STATUS::HOLD;
 if(!H::equal(seal,*anchor))return STATUS::REJECTED;
 if(count>N)return STATUS::HOLD;
 RANK ranks[N]{};bool conflicts[N]{};REPORT r{count,0,0,0,seal};
 // Identify conflicting rows once, then propagate by partition in ranking.
 // Quadratic bounded work rather than repeating pair checks for every row.
 for(U i=0;i<count;++i)for(U j=0;j<i;++j)
  if(same(rows[i].key,rows[j].key)&&rows[i].revision==rows[j].revision&&
     !H::equal(rows[i].payload,rows[j].payload))conflicts[i]=conflicts[j]=true;
 for(U i=0;i<count;++i){
  U rank=1;bool conflict=false;
  for(U j=0;j<count;++j){
   if(!same(rows[i].key,rows[j].key))continue;
   if(earlier(rows[j],j,rows[i],i))++rank;
   conflict|=conflicts[j];
  }
  const auto state=conflict?CLASS::REVIEW:rank==1?CLASS::CURRENT:CLASS::SUPERSEDED;
  ranks[i]={i,rank,state};
  if(state==CLASS::REVIEW)++r.review;
  else if(state==CLASS::CURRENT)++r.current;
  else ++r.superseded;
 }
 for(U i=0;i<count;++i)out[i]=ranks[i];
 report=r;return STATUS::EXACT;
}
// REDUXTAZE is repeatable reconciliation, not a scheduler or deletion loop.
inline constexpr bool DESTRUCTIVE=false,DURABLE=false,RELEASE_HOLD=true;
}
