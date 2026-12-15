// SPDX-License-Identifier: 0BSD
#pragma once
#include "MAGAZINE_PAYLOAD.hpp"
#include "BOOK_PAYLOAD_WIRE.hpp"
namespace GLONASS::MAGAZINE::PAYLOAD::WIRE {
namespace W=::GLONASS::BOOK::PAYLOAD::WIRE;
inline constexpr U SCHEMA=0x4d50574952450001ULL;
// LE64 schema/count/total bytes, metadata digest, then ordered references.
// Page-count coordinates and v1 child seals remain in supplied metadata.
template<unsigned N> struct FRAME {
 static_assert(N<=4095);
 static constexpr U SIZE=56+72*U(N+1);
 H::Byte bytes[SIZE]{};
};
template<unsigned N> constexpr bool encode(const OBJECT<N>& m,FRAME<N>& out) noexcept {
 H::Digest seal{},meta{};
 if(!PAYLOAD::digest(m,seal)||!MAGAZINE::digest(m.metadata,meta))return false;
 FRAME<N> f{};U at=0;
 W::put(f.bytes,at,SCHEMA);W::put(f.bytes,at,m.count);
 W::put(f.bytes,at,m.bytes);W::put_digest(f.bytes,at,meta);
 for(unsigned i=0;i<=N;++i){
  const auto& b=m.metadata.books[i];const auto& r=m.payloads[i];
  const U words[]={b.slot,b.book.catalog,b.book.object,b.book.revision,r.bytes};
  for(U v:words)W::put(f.bytes,at,v);
  W::put_digest(f.bytes,at,r.seal);
 }
 if(at!=FRAME<N>::SIZE)return false;
 out=f;return true;
}
template<unsigned N> constexpr B::STATUS decode(const H::Byte* bytes,U size,
 const MAGAZINE::OBJECT<N>& metadata,const H::Digest* independent,
 OBJECT<N>& out) noexcept {
 if(!bytes||size!=FRAME<N>::SIZE)return B::STATUS::CONTRADICTED;
 if(!MAGAZINE::structure(metadata))return B::STATUS::CONTRADICTED;
 if(metadata.count!=N+1)return B::STATUS::HOLD;
 H::Digest meta{};
 if(!MAGAZINE::digest(metadata,meta))return B::STATUS::CONTRADICTED;
 U at=0;
 if(W::get(bytes,at)!=SCHEMA||W::get(bytes,at)!=N+1)return B::STATUS::CONTRADICTED;
 const U total=W::get(bytes,at);
 if(!H::equal(W::get_digest(bytes,at),meta))return B::STATUS::CONTRADICTED;
 OBJECT<N> m{};m.metadata=metadata;
 for(unsigned i=0;i<=N;++i){
  const auto& b=metadata.books[i];
  if(W::get(bytes,at)!=b.slot||W::get(bytes,at)!=b.book.catalog||
     W::get(bytes,at)!=b.book.object||W::get(bytes,at)!=b.book.revision)
   return B::STATUS::CONTRADICTED;
  const U extent=W::get(bytes,at);
  if(extent>~U(0)-m.bytes)return B::STATUS::CONTRADICTED;
  m.payloads[i]={extent,W::get_digest(bytes,at)};
  m.bytes+=extent;++m.count;
 }
 if(at!=size||m.bytes!=total)return B::STATUS::CONTRADICTED;
 const auto state=PAYLOAD::verify(m,independent);
 if(state==B::STATUS::READY)out=m;
 return state;
}
// Restores commitments only. Child BOOK data must be resolved separately.
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
