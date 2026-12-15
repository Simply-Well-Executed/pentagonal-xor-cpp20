// SPDX-License-Identifier: 0BSD
#pragma once
#include "MAGAZINE_PAYLOAD_BINDER.hpp"
#include "BANKED.hpp"
namespace GLONASS::MAGAZINE::METADATA_BINDER {
namespace W=::GLONASS::BOOK::PAYLOAD::BINDER;
namespace K=::GLONASS::ORTICULA::BANKED;
inline constexpr U SCHEMA=0x4d4d42494e440001ULL;
// Magazine coordinates count pages, not bytes. Child BOOK seals are references.
template<unsigned N> struct FRAME {
 static_assert(N<=4095);
 static constexpr U SIZE=48+96*U(N+1);
 H::Byte bytes[SIZE]{};
};
template<unsigned N> constexpr bool encode(const OBJECT<N>& m,FRAME<N>& out) noexcept {
 H::Digest seal{};
 if(!MAGAZINE::digest(m,seal))return false;
 FRAME<N> f{};U at=0;
 const U head[]={SCHEMA,m.group.key.catalog,m.group.key.object,m.group.key.revision,
 m.count,m.group.map.extent};
 for(U v:head)W::put(f.bytes,at,v);
 for(unsigned i=0;i<=N;++i){
  const auto& b=m.books[i];const auto& p=m.group.map.part[i];
  if(!K::valid(b.pages))return false;
  const U words[]={b.slot,b.book.catalog,b.book.object,b.book.revision,
   b.pages,b.ledger,p.begin,p.length};
  for(U v:words)W::put(f.bytes,at,v);
  W::put_digest(f.bytes,at,b.seal);
 }
 if(at!=FRAME<N>::SIZE)return false;
 out=f;return true;
}
template<unsigned N> constexpr B::STATUS decode(const H::Byte* bytes,U size,
 const H::Digest* independent,OBJECT<N>& out) noexcept {
 if(!bytes||size!=FRAME<N>::SIZE)return B::STATUS::CONTRADICTED;
 U at=0;
 if(W::get(bytes,at)!=SCHEMA)return B::STATUS::CONTRADICTED;
 P::KEY key{};
 key.catalog=W::get(bytes,at);key.object=W::get(bytes,at);key.revision=W::get(bytes,at);
 if(W::get(bytes,at)!=N+1)return B::STATUS::CONTRADICTED;
 const U total=W::get(bytes,at);
 OBJECT<N> m{};U members[N+1]{},lengths[N+1]{},cursor=0;
 for(unsigned i=0;i<=N;++i){
  auto& b=m.books[i];
  b.slot=W::get(bytes,at);members[i]=b.slot;
  b.book.catalog=W::get(bytes,at);b.book.object=W::get(bytes,at);b.book.revision=W::get(bytes,at);
  b.pages=W::get(bytes,at);b.ledger=W::get(bytes,at);
  const U begin=W::get(bytes,at);lengths[i]=W::get(bytes,at);
  if(!K::valid(b.pages)||b.pages!=lengths[i]||begin!=cursor||
     lengths[i]>~U(0)-cursor)return B::STATUS::CONTRADICTED;
  cursor+=lengths[i];b.seal=W::get_digest(bytes,at);
 }
 if(at!=size||cursor!=total||!P::group<N>(key,members,lengths,m.group))
  return B::STATUS::CONTRADICTED;
 m.count=N+1;
 const auto state=MAGAZINE::verify(m,independent);
 if(state==B::STATUS::READY)out=m;
 return state;
}
static_assert(FRAME<0>::SIZE==144);
static_assert(FRAME<4095>::SIZE==393264);
// Reconstructs reference metadata, not the referenced BOOK objects or bytes.
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
