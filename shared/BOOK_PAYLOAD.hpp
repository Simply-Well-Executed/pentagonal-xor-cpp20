// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK_INTEGRITY.hpp"
namespace GLONASS::BOOK::PAYLOAD {
namespace H=D::H;
inline constexpr U PROTOCOL=0x424f4f4b00000002ULL;
// Separate v2 commitment: v1 metadata seals remain unchanged.
template<unsigned N> struct OBJECT {
 BOOK::OBJECT<N> book{};
 C::RECORD compartments[N+1]{};
 U count{};
};
template<unsigned N> constexpr bool structure(const OBJECT<N>& x) noexcept {
 if(!INTEGRITY::structure(x.book)||x.count>x.book.count)return false;
 for(unsigned i=0;i<x.count;++i){
  C::RECORD expected{};
  if(!C::locate(x.book.group,i,expected))return false;
  const auto& r=x.compartments[i];
  if(!r.bound||!T::same(r.key,expected.key)||r.begin!=expected.begin||r.extent!=expected.extent)return false;
  if(x.book.pages[i].level==LEVEL::DIMEPIECE&&
     !H::equal(r.payload,x.book.pages[i].evidence.payload))return false;
 }
 return true;
}
template<unsigned N> constexpr bool open(const BOOK::OBJECT<N>& book,OBJECT<N>& out) noexcept {
 if(!INTEGRITY::structure(book))return false;
 OBJECT<N> x{};x.book=book;out=x;return true;
}
template<unsigned N> constexpr STATUS append(OBJECT<N>& x,const H::Byte* bytes,U extent,
 const H::Digest* independent) noexcept {
 if(!structure(x)||x.count>=x.book.count)return STATUS::CONTRADICTED;
 C::RECORD r{};
 if(!C::locate(x.book.group,static_cast<unsigned>(x.count),r)||extent!=r.extent)
  return STATUS::CONTRADICTED;
 if(!bytes&&extent)return STATUS::HOLD;
 if(!C::bind(r,bytes,extent))return STATUS::CONTRADICTED;
 if(x.book.pages[x.count].level==LEVEL::DIMEPIECE&&
    !H::equal(r.payload,x.book.pages[x.count].evidence.payload))return STATUS::CONTRADICTED;
 if(!independent)return STATUS::HOLD;
 if(!H::equal(r.payload,*independent))return STATUS::CONTRADICTED;
 x.compartments[x.count]=r;++x.count;return STATUS::READY;
}
template<unsigned N> constexpr bool digest(const OBJECT<N>& x,H::Digest& out) noexcept {
 if(!structure(x)||!BOOK::complete(x.book)||x.count!=N+1)return false;
 H::Digest metadata{};
 if(!INTEGRITY::digest(x.book,metadata))return false;
 H::Stream h;
 if(!D::word(h,PROTOCOL)||!h.update(metadata.bytes,32)||!D::word(h,x.count))return false;
 for(unsigned i=0;i<=N;++i){
  const auto& r=x.compartments[i];
  const U words[]={r.key.catalog,r.key.object,r.key.revision,r.key.datum,r.begin,r.extent};
  for(U v:words)if(!D::word(h,v))return false;
  if(!h.update(r.payload.bytes,32))return false;
 }
 return h.finish(out);
}
template<unsigned N> constexpr STATUS verify(const OBJECT<N>& x,const H::Digest* independent) noexcept {
 if(!structure(x))return STATUS::CONTRADICTED;
 if(!BOOK::complete(x.book)||x.count!=N+1||!independent)return STATUS::HOLD;
 H::Digest observed{};
 return digest(x,observed)&&H::equal(observed,*independent)?STATUS::READY:STATUS::CONTRADICTED;
}
template<unsigned N> constexpr STATUS inspect(const OBJECT<N>& x,unsigned slot,
 const H::Byte* bytes,U extent,bool available,const H::Digest* independent_book) noexcept {
 const auto state=verify(x,independent_book);
 if(state!=STATUS::READY)return state;
 if(slot>N)return STATUS::CONTRADICTED;
 const auto& r=x.compartments[slot];
 const auto result=C::inspect(r,bytes,extent,available,&r.payload);
 return result==C::STATUS::READY?STATUS::READY:
 result==C::STATUS::HOLD?STATUS::HOLD:STATUS::CONTRADICTED;
}
// READY establishes content commitment only, not authenticated provenance or durability.
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
