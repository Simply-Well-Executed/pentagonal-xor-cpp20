// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_CATALOG_WIRE.hpp"
namespace GLONASS::CONCERTO::WIRE_STREAM {
namespace M=CATALOG_WIRE;
namespace K=M::K;
namespace W=M::W;
namespace H=M::H;
using Byte=M::Byte;
using STATUS=M::STATUS;
// Contiguous sidecar stream in authenticated catalog order. Catalog bytes
// are separate. This is not a physical BOOK archive or durable storage.
struct SPAN {const Byte* bytes{};U size{};};
struct VIEW {U members{},consumed{};H::Digest catalog{};};
constexpr STATUS inspect(const K::ENTRY* entries,U count,const H::Digest* anchor,
 SPAN stream,VIEW& out) noexcept {
 K::ACCOUNT a{};
 if(!K::account(entries,count,0,a))return STATUS::REJECTED;
 if(stream.size!=a.sidecar_bytes||!stream.bytes)return STATUS::REJECTED;
 const auto s=K::verify(entries,count,anchor);if(s!=STATUS::EXACT)return s;
 U offset=0;
 for(U i=0;i<count;++i){
  const auto& e=entries[i];
  if(e.bytes>stream.size-offset)return STATUS::REJECTED;
  const auto q=K::inspect(stream.bytes+offset,e.bytes,e);
  if(q!=STATUS::EXACT)return q;
  offset+=e.bytes;
 }
 if(offset!=stream.size)return STATUS::REJECTED;
 out={count,offset,*anchor};return STATUS::EXACT;
}
// Resolve one slice only after revalidating the entire stream. No pointer
// survives caller mutation; input storage must remain immutable while used.
constexpr STATUS locate(const K::ENTRY* entries,U count,const H::Digest* anchor,
 SPAN stream,W::LINK link,SPAN& out) noexcept {
 if(!W::valid(link))return STATUS::REJECTED;
 VIEW v{};const auto s=inspect(entries,count,anchor,stream,v);if(s!=STATUS::EXACT)return s;
 U offset=0;
 for(U i=0;i<count;++i){
  if(K::same(entries[i].link,link)){out={stream.bytes+offset,entries[i].bytes};return STATUS::EXACT;}
  offset+=entries[i].bytes;
 }
 return STATUS::HOLD;
}
// Account only after complete stream authentication. External payload extent
// is a declared measurement; its bytes are not authenticated by this adapter.
constexpr STATUS account(const K::ENTRY* entries,U count,const H::Digest* anchor,
 SPAN stream,U external_payload,M::ACCOUNT& out) noexcept {
 VIEW v{};const auto s=inspect(entries,count,anchor,stream,v);if(s!=STATUS::EXACT)return s;
 M::ACCOUNT a{};if(!M::account(entries,count,external_payload,a))return STATUS::HOLD;
 out=a;return STATUS::EXACT;
}
inline constexpr bool DOMAIN_VALIDATED=false,DURABLE=false,RELEASE_HOLD=true;
}
