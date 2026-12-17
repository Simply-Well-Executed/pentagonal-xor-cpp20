// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_WIRE_CATALOG.hpp"
namespace GLONASS::CONCERTO::CATALOG_WIRE {
namespace K=WIRE_CATALOG;
namespace W=K::W;
namespace H=K::H;
using Byte=K::Byte;
using STATUS=K::STATUS;
inline constexpr U HEADER=16,DESCRIPTOR=64;
constexpr U extent(U n) noexcept {
 return W::K::valid(n)?HEADER+DESCRIPTOR*n:0;
}
// Exact byte stream already defined by WIRE_CATALOG::digest.
// No new schema, no padding, no ZIPPER on the catalog itself.
constexpr void put(Byte* p,const K::ENTRY& e) noexcept {
 W::B::put(p,U(e.kind));W::B::put(p+8,e.link.record);
 W::B::put(p+16,e.link.revision);W::B::put(p+24,e.bytes);
 for(unsigned i=0;i<32;++i)p[32+i]=e.seal.bytes[i];
}
constexpr K::ENTRY get(const Byte* p) noexcept {
 K::ENTRY e{K::KIND(W::B::get(p)),{W::B::get(p+8),W::B::get(p+16)},W::B::get(p+24)};
 for(unsigned i=0;i<32;++i)e.seal.bytes[i]=p[32+i];
 return e;
}
template<unsigned N>struct FRAME {
 static_assert(N>=1&&N<=W::K::MAX);
 static constexpr U SIZE=HEADER+DESCRIPTOR*U(N);
 Byte bytes[SIZE]{};
};
template<unsigned N>constexpr STATUS encode(const K::ENTRY(&entries)[N],FRAME<N>& out) noexcept {
 K::ACCOUNT a{};if(!K::account(entries,N,0,a))return STATUS::REJECTED;
 FRAME<N> f{};W::B::put(f.bytes,K::SCHEMA);W::B::put(f.bytes+8,N);
 for(U i=0;i<N;++i)put(f.bytes+HEADER+DESCRIPTOR*i,entries[i]);
 out=f;return STATUS::EXACT;
}
// Fixed caller capacity; no allocation or output on HOLD/contradiction.
// Validate each descriptor and unique links before publishing any output.
template<unsigned N>constexpr STATUS decode(const Byte* p,U n,const H::Digest* expected,
 K::ENTRY(&out)[N]) noexcept {
 static_assert(N>=1&&N<=W::K::MAX);
 if(!p||n!=extent(N)||W::B::get(p)!=K::SCHEMA||W::B::get(p+8)!=N)return STATUS::REJECTED;
 if(!expected)return STATUS::HOLD;
 H::Digest actual{};
 if(!W::B::digest(p,n,actual)||!H::equal(actual,*expected))return STATUS::REJECTED;
 for(U i=0;i<N;++i){
  const auto e=get(p+HEADER+DESCRIPTOR*i);
  if(!K::valid(e))return STATUS::REJECTED;
  for(U j=0;j<i;++j)
   if(K::same(e.link,get(p+HEADER+DESCRIPTOR*j).link))return STATUS::REJECTED;
 }
 for(U i=0;i<N;++i)out[i]=get(p+HEADER+DESCRIPTOR*i);
 return STATUS::EXACT;
}
// Input/output buffers must not overlap; caller retains immutable source
// throughout decode. Structural integrity does not establish domain validity.
struct ACCOUNT {K::ACCOUNT archive{};U catalog_bytes{},external_payload{};};
constexpr bool account(const K::ENTRY* entries,U n,U payload,ACCOUNT& out) noexcept {
 const U bytes=extent(n);
 if(!bytes||payload>~U(0)-bytes)return false;
 K::ACCOUNT a{};if(!K::account(entries,n,payload+bytes,a))return false;
 out={a,bytes,payload};return true;
}
inline constexpr bool DURABLE=false,DOMAIN_VALIDATED=false,RELEASE_HOLD=true;
}
