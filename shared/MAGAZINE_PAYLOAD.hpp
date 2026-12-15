// SPDX-License-Identifier: 0BSD
#pragma once
#include "MAGAZINE.hpp"
#include "BOOK_PAYLOAD.hpp"
namespace GLONASS::MAGAZINE::PAYLOAD {
namespace BP=::GLONASS::BOOK::PAYLOAD;
inline constexpr U PROTOCOL=0x4d4147415a000002ULL;
// Keep v1 page-count coordinates and metadata seals. Add byte extent
// and v2 payload commitment separately; never reinterpret page counts.
struct REFERENCE {U bytes{};H::Digest seal{};};
template<unsigned N> struct OBJECT {
 MAGAZINE::OBJECT<N> metadata{};
 REFERENCE payloads[N+1]{};
 U count{},bytes{};
};
template<unsigned N> constexpr bool structure(const OBJECT<N>& m) noexcept {
 if(!MAGAZINE::structure(m.metadata)||m.count!=m.metadata.count)return false;
 U total=0;
 for(unsigned i=0;i<m.count;++i){
  if(m.payloads[i].bytes>~U(0)-total)return false;
  total+=m.payloads[i].bytes;
 }
 return total==m.bytes;
}
template<unsigned N> constexpr bool open(const P::OBJECT<N>& group,OBJECT<N>& out) noexcept {
 OBJECT<N> m{};if(!MAGAZINE::open(group,m.metadata))return false;
 out=m;return true;
}
template<unsigned N,unsigned K> constexpr B::STATUS append(OBJECT<N>& m,
 const BP::OBJECT<K>& book,const H::Digest* independent_v1,
 const H::Digest* independent_v2) noexcept {
 if(!structure(m)||m.count>N)return B::STATUS::CONTRADICTED;
 const auto v1=B::INTEGRITY::verify(book.book,independent_v1);
 const auto v2=BP::verify(book,independent_v2);
 if(v1==B::STATUS::CONTRADICTED||v2==B::STATUS::CONTRADICTED)return B::STATUS::CONTRADICTED;
 if(v1!=B::STATUS::READY||v2!=B::STATUS::READY)return B::STATUS::HOLD;
 const U bytes=book.book.group.map.extent;
 if(bytes>~U(0)-m.bytes)return B::STATUS::CONTRADICTED;
 auto next=m.metadata;
 const auto state=MAGAZINE::append(next,book.book,independent_v1);
 if(state!=B::STATUS::READY)return state;
 m.metadata=next;m.payloads[m.count]={bytes,*independent_v2};
 ++m.count;m.bytes+=bytes;return B::STATUS::READY;
}
template<unsigned N> constexpr bool digest(const OBJECT<N>& m,H::Digest& out) noexcept {
 if(!structure(m)||m.count!=N+1)return false;
 H::Digest metadata{};
 if(!MAGAZINE::digest(m.metadata,metadata))return false;
 H::Stream h;
 if(!B::D::word(h,PROTOCOL)||!h.update(metadata.bytes,32)||
    !B::D::word(h,m.count)||!B::D::word(h,m.bytes))return false;
 for(unsigned i=0;i<=N;++i){
  const auto& b=m.metadata.books[i];const auto& r=m.payloads[i];
  const U words[]={b.slot,b.book.catalog,b.book.object,b.book.revision,r.bytes};
  for(U v:words)if(!B::D::word(h,v))return false;
  if(!h.update(r.seal.bytes,32))return false;
 }
 return h.finish(out);
}
template<unsigned N> constexpr B::STATUS verify(const OBJECT<N>& m,const H::Digest* independent) noexcept {
 if(!structure(m))return B::STATUS::CONTRADICTED;
 if(m.count!=N+1||!independent)return B::STATUS::HOLD;
 H::Digest observed{};
 return digest(m,observed)&&H::equal(observed,*independent)?B::STATUS::READY:B::STATUS::CONTRADICTED;
}
template<unsigned N,unsigned K> constexpr B::STATUS resolve(const OBJECT<N>& m,unsigned slot,
 const BP::OBJECT<K>& book,const H::Digest* independent_magazine) noexcept {
 if(!structure(m)||slot>N)return B::STATUS::CONTRADICTED;
 const auto state=verify(m,independent_magazine);
 if(state!=B::STATUS::READY)return state;
 const auto meta=MAGAZINE::resolve(m.metadata,slot,book.book);
 if(meta!=B::STATUS::READY)return meta;
 const auto& r=m.payloads[slot];
 if(r.bytes!=book.book.group.map.extent)return B::STATUS::CONTRADICTED;
 return BP::verify(book,&r.seal);
}
template<unsigned N,unsigned K> constexpr B::STATUS inspect(const OBJECT<N>& m,unsigned slot,
 const BP::OBJECT<K>& book,unsigned compartment,const H::Byte* bytes,U extent,
 bool available,const H::Digest* independent_magazine) noexcept {
 if(compartment>K)return B::STATUS::CONTRADICTED;
 const auto state=resolve(m,slot,book,independent_magazine);
 if(state!=B::STATUS::READY)return state;
 return BP::inspect(book,compartment,bytes,extent,available,&m.payloads[slot].seal);
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
