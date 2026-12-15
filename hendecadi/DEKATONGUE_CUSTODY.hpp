// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEKATONGUE_TSV.hpp"
#include "../include/JSTAR_Independent_SHA256.hpp"
namespace SWE::HENDECADI::DEKATONGUE::CUSTODY {
namespace H=::JSTAR::IndependentSHA256;
using U64=unsigned long long;
enum class STATE { HOLD, VERIFIED_PREFIX, EXACT, CONTRADICTED };
struct MANIFEST {U64 extent{};H::Digest digest{};bool ready{};};
struct REPORT {STATE state=STATE::HOLD;U rows{};U64 bytes{};};
constexpr bool feed(H::Stream& h,const char* data,U size) noexcept {
 for(U i=0;i<size;++i){const H::Byte b=static_cast<H::Byte>(data[i]);if(!h.update(&b,1))return false;}
 return true;
}
constexpr bool manifest(const RECORD (&records)[INTERNAL],MANIFEST& out) noexcept {
 H::Stream h;U64 extent=sizeof(HEADER)-1;
 if(!feed(h,HEADER,sizeof(HEADER)-1))return false;
 for(U lap=1;lap<=LAPS;++lap){
  ROW r{};if(!serialize(records,lap,r)||!feed(h,r.data,r.size))return false;
  extent+=r.size;
 }
 MANIFEST m{};if(!h.finish(m.digest))return false;
 m.extent=extent;m.ready=true;out=m;return true;
}
// Compare observed bytes with the exact canonical stream. A partial row
// contributes no committed row; mismatch anywhere is a contradiction.
constexpr REPORT inspect(const RECORD (&records)[INTERNAL],const char* data,U64 size) noexcept {
 for(auto r:records)if(!valid(r))return {STATE::CONTRADICTED,0,0};
 if(!data&&size)return {STATE::CONTRADICTED,0,0};
 REPORT r{};U64 at=0;
 for(U i=0;i<sizeof(HEADER)-1;++i){
  if(at==size)return r;
  if(data[at++]!=HEADER[i])return {STATE::CONTRADICTED,0,0};
 }
 r.bytes=at;r.state=STATE::VERIFIED_PREFIX;
 for(U lap=1;lap<=LAPS;++lap){
  ROW row{};if(!serialize(records,lap,row)){r.state=STATE::CONTRADICTED;return r;}
  for(U i=0;i<row.size;++i){
   if(at==size)return r;
   if(data[at++]!=row.data[i]){r.state=STATE::CONTRADICTED;return r;}
  }
  r.rows=lap;r.bytes=at;
 }
 r.state=at==size?STATE::EXACT:STATE::CONTRADICTED;return r;
}
// Backend contract: fresh exclusive staging, exact append, flush+close,
// independent readback hash/extent, no-replace publication and final
// readback. Every false return preserves custody for operator review.
// This is a protocol, not a certified Windows durable storage backend.
template<class BACKEND>
bool publish(const RECORD (&records)[INTERNAL],BACKEND& store,MANIFEST& out) noexcept {
 MANIFEST expected{};if(!manifest(records,expected))return false;
 if(!store.begin_new())return false;
 if(!store.append(HEADER,sizeof(HEADER)-1))return false;
 for(U lap=1;lap<=LAPS;++lap){
  ROW r{};if(!serialize(records,lap,r)||!store.append(r.data,r.size))return false;
 }
 if(!store.flush_close())return false;
 MANIFEST observed{};
 if(!store.read_staged(observed)||!observed.ready||observed.extent!=expected.extent||
    !H::equal(observed.digest,expected.digest))return false;
 if(!store.publish_no_replace())return false;
 observed={};
 if(!store.read_final(observed)||!observed.ready||observed.extent!=expected.extent||
    !H::equal(observed.digest,expected.digest))return false;
 out=expected;return true;
}
inline constexpr bool AUTO_RETRY=false,DURABLE=false,RELEASE_HOLD=true;
}
