// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK.hpp"
namespace GLONASS::BOOK::INTEGRITY {
namespace H=D::H;
inline constexpr U PROTOCOL=0x424f4f4b00000001ULL;
constexpr bool stamp_valid(const T::STAMP& s,T::KEY k) noexcept {
 return s.present&&T::same(s.key,k)&&s.protocol&&s.clock_source&&T::T::VALID(s.clock);
}
template<unsigned N> constexpr bool structure(const OBJECT<N>& b) noexcept {
 if(!P::valid(b.group)||!b.ledger||b.count>N+1)return false;
 const D::RECORD* prior=nullptr;
 for(unsigned i=0;i<b.count;++i){
  const auto& p=b.pages[i];const auto k=b.group.key;
  if(p.member!=b.group.member[i]||!T::same(p.datum,{k.catalog,k.object,k.revision,p.member})||
     unsigned(p.level)>unsigned(LEVEL::DIMEPIECE))return false;
  if(p.level==LEVEL::NONE){if(p.stamp.present)return false;}
  else if(!stamp_valid(p.stamp,p.datum))return false;
  if(p.level==LEVEL::DIMEPIECE){
   const auto& r=p.evidence;
   if(!same_stamp(p.stamp,r.stamp)||r.ledger!=b.ledger||
      r.extent!=b.group.map.part[i].length||!D::verify_seal(r))return false;
   if(prior){
    if(prior->sequence==~U(0)||r.sequence!=prior->sequence+1||
       !H::equal(r.previous,prior->seal))return false;
   }else if(r.sequence!=1||!D::zero(r.previous))return false;
   prior=&r;
  }else if(p.evidence.stamp.present||!D::zero(p.evidence.seal))return false;
 }
 return true;
}
// Complete ordered metadata commitment, not a serialization of payload bytes.
// NONE and TIMETHARVING pages have no independently bound payload in BOOK v1.
template<unsigned N> constexpr bool digest(const OBJECT<N>& b,H::Digest& out) noexcept {
 if(!complete(b)||!structure(b))return false;
 H::Stream h;const auto k=b.group.key;
 const U header[]={PROTOCOL,k.catalog,k.object,k.revision,b.ledger,b.count,b.group.map.extent};
 for(U v:header)if(!D::word(h,v))return false;
 for(unsigned i=0;i<=N;++i){
  const auto& p=b.pages[i];const auto& a=b.group.map.part[i];
  const U fields[]={p.member,a.begin,a.length,U(p.level)};
  for(U v:fields)if(!D::word(h,v))return false;
  if(p.level!=LEVEL::NONE){
   const U stamp[]={p.stamp.protocol,p.stamp.clock_source,p.stamp.clock.seconds,p.stamp.clock.femtoseconds};
   for(U v:stamp)if(!D::word(h,v))return false;
  }
  if(p.level==LEVEL::DIMEPIECE&&!h.update(p.evidence.seal.bytes,32))return false;
 }
 return h.finish(out);
}
template<unsigned N> constexpr STATUS verify(const OBJECT<N>& b,const H::Digest* expected) noexcept {
 if(!structure(b))return STATUS::CONTRADICTED;
 if(!complete(b)||!expected)return STATUS::HOLD;
 H::Digest observed{};
 return digest(b,observed)&&H::equal(observed,*expected)?STATUS::READY:STATUS::CONTRADICTED;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
