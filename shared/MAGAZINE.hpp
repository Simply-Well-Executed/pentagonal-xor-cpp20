// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK_INTEGRITY.hpp"
namespace GLONASS::MAGAZINE {
namespace B=::GLONASS::BOOK;
namespace P=B::P;
namespace H=B::D::H;
using U=B::U;
inline constexpr U PROTOCOL=0x4d4147415a000001ULL;
struct MEMBER {
 P::KEY book{};
 U slot{},pages{},ledger{};
 H::Digest seal{};
};
template<unsigned N> struct OBJECT {
 P::OBJECT<N> group{};
 MEMBER books[N+1]{};
 U count{};
};
template<unsigned N> constexpr bool open(const P::OBJECT<N>& group,OBJECT<N>& out) noexcept {
 if(!P::valid(group))return false;
 OBJECT<N> m{};m.group=group;out=m;return true;
}
template<unsigned N> constexpr bool structure(const OBJECT<N>& m) noexcept {
 if(!P::valid(m.group)||m.count>N+1)return false;
 for(unsigned i=0;i<m.count;++i){
  const auto& b=m.books[i];
  if(!P::valid(b.book)||!b.ledger||!b.pages||b.slot!=m.group.member[i]||
     b.pages!=m.group.map.part[i].length)return false;
  if(b.book.catalog==m.group.key.catalog&&b.book.object==m.group.key.object)return false;
  for(unsigned j=0;j<i;++j){
   const auto k=m.books[j].book;
   if(k.catalog==b.book.catalog&&k.object==b.book.object)return false;
  }
 }
 return true;
}
// Membership is a reference to a complete BOOK, not a copy of its payload.
// Magazine partition lengths count BOOK pages, not bytes or timestamps.
template<unsigned N,unsigned K> constexpr B::STATUS append(OBJECT<N>& m,
 const B::OBJECT<K>& book,const H::Digest* independent_seal) noexcept {
 if(!structure(m)||m.count>N)return B::STATUS::CONTRADICTED;
 const auto state=B::INTEGRITY::verify(book,independent_seal);
 if(state!=B::STATUS::READY)return state;
 const unsigned i=static_cast<unsigned>(m.count);
 MEMBER member{book.group.key,m.group.member[i],book.count,book.ledger,*independent_seal};
 if(member.pages!=m.group.map.part[i].length||
    (member.book.catalog==m.group.key.catalog&&member.book.object==m.group.key.object))
  return B::STATUS::CONTRADICTED;
 for(unsigned j=0;j<i;++j)
  if(m.books[j].book.catalog==member.book.catalog&&m.books[j].book.object==member.book.object)
   return B::STATUS::CONTRADICTED;
 m.books[i]=member;++m.count;return B::STATUS::READY;
}
template<unsigned N> constexpr bool digest(const OBJECT<N>& m,H::Digest& out) noexcept {
 if(!structure(m)||m.count!=N+1)return false;
 H::Stream h;const auto k=m.group.key;
 const U header[]={PROTOCOL,k.catalog,k.object,k.revision,m.count,m.group.map.extent};
 for(U v:header)if(!B::D::word(h,v))return false;
 for(unsigned i=0;i<=N;++i){
  const auto& b=m.books[i];const auto& p=m.group.map.part[i];
  const U fields[]={b.slot,b.book.catalog,b.book.object,b.book.revision,b.pages,b.ledger,p.begin,p.length};
  for(U v:fields)if(!B::D::word(h,v))return false;
  if(!h.update(b.seal.bytes,32))return false;
 }
 return h.finish(out);
}
template<unsigned N> constexpr B::STATUS verify(const OBJECT<N>& m,const H::Digest* expected) noexcept {
 if(!structure(m))return B::STATUS::CONTRADICTED;
 if(m.count!=N+1||!expected)return B::STATUS::HOLD;
 H::Digest observed{};
 return digest(m,observed)&&H::equal(observed,*expected)?B::STATUS::READY:B::STATUS::CONTRADICTED;
}
template<unsigned N,unsigned K> constexpr B::STATUS resolve(const OBJECT<N>& m,unsigned slot,
 const B::OBJECT<K>& book) noexcept {
 if(!structure(m)||slot>=m.count)return B::STATUS::CONTRADICTED;
 const auto& b=m.books[slot];
 if(!P::same(b.book,book.group.key)||b.pages!=book.count||b.ledger!=book.ledger)
  return B::STATUS::CONTRADICTED;
 return B::INTEGRITY::verify(book,&b.seal);
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
