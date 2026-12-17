// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK_PAYLOAD.hpp"
#include "MAGAZINE.hpp"
#include "CONCERTO_SESSION_WIRE.hpp"
namespace GLONASS::CONCERTO::MPEGi {
namespace B=::GLONASS::BOOK;
namespace G=::GLONASS::MAGAZINE;
namespace S=WIRE_STREAM;
namespace W=S::W;
namespace K=S::K;
namespace X=TEMPORAL;
namespace H=S::H;
using STATUS=X::STATUS;
// D07 attachment preserves original compartment offsets and payload seals.
// V1 rule: one temporal sidecar per page, same order, external BINDER link
// explicitly defined as (datum, book revision). Full key also checked.
struct VIEW {U pages{},payload_bytes{},sidecar_bytes{};H::Digest book{},payload{},catalog{};};
template<unsigned N>constexpr STATUS attach(const B::PAYLOAD::OBJECT<N>& b,
 const H::Digest* book_seal,const H::Digest* payload_seal,const S::SESSION& session,
 VIEW& out) noexcept {
 static_assert(N<W::K::MAX);
 if(!B::PAYLOAD::structure(b)||session.count!=N+1)return STATUS::REJECTED;
 const auto m=B::INTEGRITY::verify(b.book,book_seal);
 const auto p=B::PAYLOAD::verify(b,payload_seal);
 if(m==B::STATUS::CONTRADICTED||p==B::STATUS::CONTRADICTED)return STATUS::REJECTED;
 S::VIEW v{};const auto s=S::inspect(session,v);
 if(s==STATUS::REJECTED)return s;
 if(m!=B::STATUS::READY||p!=B::STATUS::READY||s!=STATUS::EXACT)return STATUS::HOLD;
 U offset=0;
 for(U i=0;i<session.count;++i){
  const auto& e=session.entries[i];const auto& page=b.book.pages[i];
  const auto& compartment=b.compartments[i];
  if(!K::same(e.link,{compartment.key.datum,compartment.key.revision}))return STATUS::REJECTED;
  const U inner=e.kind==K::KIND::TEMPORAL?0:32;
  const auto* bytes=session.stream.bytes+offset+inner;
  H::Digest d{};X::RECORD r{};
  if(!W::B::digest(bytes,W::SIZE,d)||W::decode(bytes,W::SIZE,e.link,&d,r)!=STATUS::EXACT||
   !B::T::same(r.identity.key,compartment.key))return STATUS::REJECTED;
  // A page's existing stamp is not silently replaced by a sidecar.
  if(page.level!=B::LEVEL::NONE){
   B::T::STAMP stamp{};
   if(X::stamp(r,stamp)!=STATUS::EXACT||!B::same_stamp(stamp,page.stamp))return STATUS::REJECTED;
  }
  offset+=e.bytes;
 }
 out={session.count,b.book.group.map.extent,v.consumed,*book_seal,*payload_seal,*session.anchor};
 return STATUS::EXACT;
}
// Magazine membership must be anchored independently of the supplied BOOK.
template<unsigned M,unsigned N>constexpr STATUS attach(const G::OBJECT<M>& magazine,unsigned slot,
 const H::Digest* magazine_seal,const B::PAYLOAD::OBJECT<N>& book,
 const H::Digest* book_seal,const H::Digest* payload_seal,const S::SESSION& session,
 VIEW& out) noexcept {
 const auto g=G::verify(magazine,magazine_seal);
 if(g==B::STATUS::CONTRADICTED)return STATUS::REJECTED;
 if(g!=B::STATUS::READY)return STATUS::HOLD;
 const auto r=G::resolve(magazine,slot,book.book);
 if(r==B::STATUS::CONTRADICTED)return STATUS::REJECTED;
 if(r!=B::STATUS::READY)return STATUS::HOLD;
 return attach(book,book_seal,payload_seal,session,out);
}
inline constexpr bool DURABLE=false,DOMAIN_VALIDATED=false,RELEASE_HOLD=true;
}
