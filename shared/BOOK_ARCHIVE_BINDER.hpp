// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK_METADATA_BINDER.hpp"
#include "BACKCAP.hpp"
namespace GLONASS::BOOK::ARCHIVE_BINDER {
namespace K=::GLONASS::ORTICULA::BANKED;
namespace M=::GLONASS::BOOK::METADATA_BINDER;
namespace P=::GLONASS::BOOK::PAYLOAD;
namespace W=P::BINDER;
namespace H=D::H;
inline constexpr U SCHEMA=0x424142494e440001ULL;
namespace BC=::GLONASS::ORTICULA::BACKCAP;
inline constexpr U HEADER=BC::ARCHIVE_HEADER;
// Caller owns storage and guarantees readable, immutable, non-overlapping
// input/output ranges for each operation. No allocation or native I/O here.
template<unsigned N> constexpr bool extent(U payload,U& out) noexcept {
 BC::BYTES result{};
 if(!BC::archive(K::CAPACITY<N>::MEMBERS,{payload},result))return false;
 out=result.value;return true;
}
template<unsigned N> struct SCRATCH {
 M::FRAME<N> metadata{};
 W::FRAME<N> manifest{};
 BOOK::OBJECT<N> book{};
 P::OBJECT<N> committed{};
};
// Validate every compartment against the externally retained BOOK v2 seal.
// A zero-length payload may have a null address.
template<unsigned N> constexpr STATUS check(const P::OBJECT<N>& book,
 const H::Byte* payload,U length,const H::Digest* independent) noexcept {
 if(!P::structure(book))return STATUS::CONTRADICTED;
 if(length!=book.book.group.map.extent)return STATUS::CONTRADICTED;
 const auto status=P::verify(book,independent);
 if(status!=STATUS::READY)return status;
 if(!payload&&length)return STATUS::HOLD;
 for(unsigned i=0;i<=N;++i){
  const auto& r=book.compartments[i];
  const auto* part=payload?payload+r.begin:nullptr;
  const auto s=C::inspect(r,part,r.extent,true,&r.payload);
  if(s!=C::STATUS::READY)return STATUS::CONTRADICTED;
 }
 return STATUS::READY;
}
// Header: schema, count, metadata extent, manifest extent, payload extent,
// total archive extent. Then canonical metadata, manifest, raw bytes.
template<unsigned N> constexpr STATUS encode(const P::OBJECT<N>& book,
 const H::Byte* payload,U length,const H::Digest* independent,
 H::Byte* output,U capacity,U& written,SCRATCH<N>& scratch) noexcept {
 U total{};
 if(!extent<N>(length,total)||!output||capacity<total)return STATUS::CONTRADICTED;
 const auto state=check(book,payload,length,independent);
 if(state!=STATUS::READY)return state;
 if(!M::encode(book.book,scratch.metadata)||!W::encode(book,scratch.manifest))
  return STATUS::CONTRADICTED;
 U at=0;
 const U words[]={SCHEMA,U(N)+1,M::FRAME<N>::SIZE,W::FRAME<N>::SIZE,length,total};
 for(U v:words)W::put(output,at,v);
 for(U i=0;i<M::FRAME<N>::SIZE;++i)output[at++]=scratch.metadata.bytes[i];
 for(U i=0;i<W::FRAME<N>::SIZE;++i)output[at++]=scratch.manifest.bytes[i];
 for(U i=0;i<length;++i)output[at++]=payload[i];
 written=at;return STATUS::READY;
}
struct VIEW {const H::Byte* bytes{};U length{};};
// Zero-copy payload view borrows archive storage; caller must preserve its
// lifetime and immutability. Neither view nor object changes on rejection.
template<unsigned N> constexpr STATUS decode(const H::Byte* archive,U size,
 const H::Digest* independent_v1,const H::Digest* independent_v2,
 P::OBJECT<N>& out,VIEW& view,SCRATCH<N>& scratch) noexcept {
 constexpr U base=HEADER+K::CAPACITY<N>::COMBINED;
 if(!archive||size<base)return STATUS::CONTRADICTED;
 U at=0;
 if(W::get(archive,at)!=SCHEMA||W::get(archive,at)!=U(N)+1||
 W::get(archive,at)!=M::FRAME<N>::SIZE||W::get(archive,at)!=W::FRAME<N>::SIZE)
  return STATUS::CONTRADICTED;
 const U length=W::get(archive,at),declared=W::get(archive,at);
 U total{};
 if(!extent<N>(length,total)||total!=size||declared!=size)return STATUS::CONTRADICTED;
 const auto meta=M::decode(archive+at,M::FRAME<N>::SIZE,independent_v1,scratch.book);
 if(meta!=STATUS::READY)return meta;
 at+=M::FRAME<N>::SIZE;
 const auto manifest=W::decode(archive+at,W::FRAME<N>::SIZE,scratch.book,
 independent_v2,scratch.committed);
 if(manifest!=STATUS::READY)return manifest;
 at+=W::FRAME<N>::SIZE;
 const auto result=check(scratch.committed,archive+at,length,independent_v2);
 if(result!=STATUS::READY)return result;
 out=scratch.committed;view={archive+at,length};return STATUS::READY;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
