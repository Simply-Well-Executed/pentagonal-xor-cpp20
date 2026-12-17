// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_CIVIL_WIRE.hpp"
#include "CONCERTO_DOGMA.hpp"
#include "CONCERTO_PROFILE_WIRE.hpp"
namespace GLONASS::CONCERTO::WIRE_CATALOG {
namespace W=TEMPORAL_WIRE;
namespace H=W::H;
using Byte=W::Byte;
using STATUS=W::STATUS;
enum class KIND:U { TEMPORAL=1,DENOMINATION=2,RATIONAL=3,GREGORIAN=4,SCHEDULE=5,TRAVEL=6,ACTIVITY=7 };
constexpr U extent(KIND k) noexcept {
 switch(k){
 case KIND::TEMPORAL:return W::SIZE;
 case KIND::DENOMINATION:case KIND::RATIONAL:return PERIOD_WIRE::SIZE;
 case KIND::GREGORIAN:case KIND::SCHEDULE:return CIVIL_WIRE::SIZE;
 case KIND::TRAVEL:return PROFILE_WIRE::TRAVEL_FRAME::SIZE;
 case KIND::ACTIVITY:return PROFILE_WIRE::ACTIVITY_FRAME::SIZE;
 default:return 0;
 }
}
struct ENTRY {KIND kind{};W::LINK link{};U bytes{};H::Digest seal{};};
constexpr bool same(W::LINK a,W::LINK b) noexcept{return a.record==b.record&&a.revision==b.revision;}
constexpr bool valid(const ENTRY& e) noexcept {
 if(!W::valid(e.link)||!extent(e.kind)||e.bytes!=extent(e.kind))return false;
 for(auto b:e.seal.bytes)if(b)return true;
 return false;
}
// Structural routing only, never substitutes for domain decode or authorization.
constexpr bool header(const Byte* p,U n,KIND k,W::LINK link) noexcept {
 if(!p||!W::valid(link)||!extent(k)||n!=extent(k))return false;
 const U schema=W::B::get(p);
 const Byte* inner=p;
 if(k!=KIND::TEMPORAL){
  U expected=0,tag=0;
  switch(k){
  case KIND::DENOMINATION:expected=PERIOD_WIRE::SCHEMA;tag=1;break;
  case KIND::RATIONAL:expected=PERIOD_WIRE::SCHEMA;tag=2;break;
  case KIND::GREGORIAN:expected=CIVIL_WIRE::SCHEMA;tag=1;break;
  case KIND::SCHEDULE:expected=CIVIL_WIRE::SCHEMA;tag=2;break;
  case KIND::TRAVEL:expected=PROFILE_WIRE::SCHEMA;tag=2;break;
  case KIND::ACTIVITY:expected=PROFILE_WIRE::SCHEMA;tag=1;break;
  default:return false;
  }
  if(schema!=expected||W::B::get(p+8)!=tag||W::B::get(p+16)!=W::SIZE||
   W::B::get(p+24)!=n-32-W::SIZE)return false;
  inner=p+32;
 }
 return W::B::get(inner)==W::SCHEMA&&W::B::get(inner+8)==link.record&&
 W::B::get(inner+16)==link.revision&&W::B::get(inner+24)==W::SIZE-W::HEADER;
}
constexpr STATUS inspect(const Byte* p,U n,const ENTRY& e) noexcept {
 if(!valid(e)||!header(p,n,e.kind,e.link))return STATUS::REJECTED;
 H::Digest d{};return W::B::digest(p,n,d)&&H::equal(d,e.seal)?STATUS::EXACT:STATUS::REJECTED;
}
// One independently retained descriptor per BANKED member. Mixed extents
// are counted exactly; this is planning, not proof of persisted bytes.
struct ACCOUNT {U members{},sidecar_bytes{},existing_payload{},archive_bytes{};};
constexpr bool account(const ENTRY* entries,U count,U payload,ACCOUNT& out) noexcept {
 if(!entries||!W::K::valid(count))return false;
 U total=0;
 for(U i=0;i<count;++i){
  if(!valid(entries[i]))return false;
  for(U j=0;j<i;++j)if(same(entries[i].link,entries[j].link))return false;
  if(entries[i].bytes>~U(0)-total)return false;
  total+=entries[i].bytes;
 }
 if(payload>~U(0)-total)return false;
 DOGMA::ACCOUNT archive{};
 if(!DOGMA::account(count,total,payload,archive))return false;
 out={count,total,payload,archive.archive_bytes};return true;
}
// Canonical manifest commitment retains caller order and all route identities.
// No hidden sorting, deduplication or embedded-frame double counting.
inline constexpr U SCHEMA=0x4354434154410001ULL;
constexpr bool digest(const ENTRY* entries,U count,H::Digest& out) noexcept {
 ACCOUNT a{};if(!account(entries,count,0,a))return false;
 H::Stream h;Byte w[8]{};
 const U prefix[]={SCHEMA,count};
 for(U v:prefix){W::B::put(w,v);if(!h.update(w,8))return false;}
 for(U i=0;i<count;++i){
  const auto& e=entries[i];const U fields[]={U(e.kind),e.link.record,e.link.revision,e.bytes};
  for(U v:fields){W::B::put(w,v);if(!h.update(w,8))return false;}
  if(!h.update(e.seal.bytes,32))return false;
 }
 return h.finish(out);
}
constexpr STATUS verify(const ENTRY* entries,U count,const H::Digest* expected) noexcept {
 H::Digest d{};if(!digest(entries,count,d))return STATUS::REJECTED;
 if(!expected)return STATUS::HOLD;
 return H::equal(d,*expected)?STATUS::EXACT:STATUS::REJECTED;
}
inline constexpr bool DOMAIN_VALIDATED=false,DURABLE=false,RELEASE_HOLD=true;
}
