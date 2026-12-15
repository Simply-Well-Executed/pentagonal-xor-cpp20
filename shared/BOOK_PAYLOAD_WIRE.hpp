// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK_PAYLOAD.hpp"
#include "BANKED.hpp"
namespace GLONASS::BOOK::PAYLOAD::WIRE {
inline constexpr U SCHEMA=0x4250574952450001ULL;
// Manifest only: BOOK v1 metadata is supplied separately, never inferred.
// LE64 schema, count, metadata digest, then canonical compartment records.
template<unsigned N> struct FRAME {
 static constexpr U SIZE=::GLONASS::ORTICULA::BANKED::CAPACITY<N>::MANIFEST;
 H::Byte bytes[SIZE]{};
};
constexpr void put(H::Byte* p,U& at,U v) noexcept {
 for(unsigned j=0;j<8;++j)p[at++]=H::Byte(v>>(8*j));
}
constexpr U get(const H::Byte* p,U& at) noexcept {
 U v=0;for(unsigned j=0;j<8;++j)v|=U(p[at++])<<(8*j);return v;
}
constexpr void put_digest(H::Byte* p,U& at,const H::Digest& d) noexcept {
 for(unsigned j=0;j<32;++j)p[at++]=d.bytes[j];
}
constexpr H::Digest get_digest(const H::Byte* p,U& at) noexcept {
 H::Digest d{};for(unsigned j=0;j<32;++j)d.bytes[j]=p[at++];return d;
}
template<unsigned N> constexpr bool encode(const OBJECT<N>& x,FRAME<N>& out) noexcept {
 H::Digest seal{},meta{};
 if(!PAYLOAD::digest(x,seal)||!INTEGRITY::digest(x.book,meta))return false;
 FRAME<N> f{};U at=0;
 put(f.bytes,at,SCHEMA);put(f.bytes,at,x.count);put_digest(f.bytes,at,meta);
 for(unsigned i=0;i<=N;++i){
  const auto& r=x.compartments[i];
  const U words[]={r.key.catalog,r.key.object,r.key.revision,r.key.datum,r.begin,r.extent};
  for(U v:words)put(f.bytes,at,v);
  put_digest(f.bytes,at,r.payload);
 }
 if(at!=FRAME<N>::SIZE)return false;out=f;return true;
}
// Reconstruct only the commitment manifest, not payload bytes or external
// provenance. Require the original metadata and an independent BOOK v2 seal.
template<unsigned N> constexpr STATUS decode(const H::Byte* bytes,U size,
 const BOOK::OBJECT<N>& metadata,const H::Digest* independent,OBJECT<N>& out) noexcept {
 if(!bytes||size!=FRAME<N>::SIZE)return STATUS::CONTRADICTED;
 H::Digest meta{};
 if(!INTEGRITY::structure(metadata))return STATUS::CONTRADICTED;
 if(!BOOK::complete(metadata))return STATUS::HOLD;
 if(!INTEGRITY::digest(metadata,meta))return STATUS::CONTRADICTED;
 U at=0;
 if(get(bytes,at)!=SCHEMA||get(bytes,at)!=N+1||
    !H::equal(get_digest(bytes,at),meta))return STATUS::CONTRADICTED;
 OBJECT<N> x{};x.book=metadata;
 for(unsigned i=0;i<=N;++i){
  C::RECORD r{};
  r.key.catalog=get(bytes,at);r.key.object=get(bytes,at);
  r.key.revision=get(bytes,at);r.key.datum=get(bytes,at);
  r.begin=get(bytes,at);r.extent=get(bytes,at);
  r.payload=get_digest(bytes,at);r.bound=true;
  x.compartments[i]=r;++x.count;
 }
 if(at!=size)return STATUS::CONTRADICTED;
 const auto state=PAYLOAD::verify(x,independent);
 if(state==STATUS::READY)out=x;
 return state;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
