// SPDX-License-Identifier: 0BSD
#pragma once
#include "DIMEPIECE_CHAIN.hpp"
namespace GLONASS::DIMEPIECE::CHAIN::PAYLOAD {
struct VIEW {const H::Byte* bytes{};U extent{};bool available=false;};
struct REPORT {CHAIN::REPORT chain{};U verified{},bytes{};};
// Rehash every historical payload. Missing evidence never becomes success.
// Inspect all supplied payloads even if an earlier one is unavailable.
constexpr STATUS inspect(const RECORD* records,const VIEW* views,U count,
 U ledger,U expected,const H::Digest* independent_tip,REPORT& out) noexcept {
 CHAIN::REPORT chain{};
 const auto state=CHAIN::inspect(records,count,ledger,expected,independent_tip,chain);
 if(state==STATUS::CONTRADICTED)return state;
 if(count&&!views)return STATUS::HOLD;
 REPORT r{};bool missing=false;
 for(U j=0;j<count;++j){
  const auto& v=views[j];const auto& record=records[j];
  if(!v.available){missing=true;continue;}
  if(v.extent!=record.extent||(v.extent&&!v.bytes)||
   v.extent>~U(0)-r.bytes)return STATUS::CONTRADICTED;
  H::Stream h;H::Digest digest{};
  if(!h.update(v.bytes,v.extent)||!h.finish(digest)||
   !H::equal(digest,record.payload))return STATUS::CONTRADICTED;
  ++r.verified;r.bytes+=v.extent;
 }
 if(state!=STATUS::INTEGRITY_READY||missing)return STATUS::HOLD;
 r.chain=chain;out=r;return STATUS::INTEGRITY_READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
