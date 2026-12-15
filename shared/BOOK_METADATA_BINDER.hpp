// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK_PAYLOAD_BINDER.hpp"
#include "BANKED.hpp"
namespace GLONASS::BOOK::METADATA_BINDER {
namespace W=::GLONASS::BOOK::PAYLOAD::BINDER;
namespace H=D::H;
inline constexpr U SCHEMA=0x424d42494e440001ULL;
// Fixed canonical projection: inactive timestamp/evidence fields are zero.
// No native padding; complete BOOK only. External v1 seal required on decode.
template<unsigned N> struct FRAME {
 static constexpr U SIZE=::GLONASS::ORTICULA::BANKED::CAPACITY<N>::METADATA;
 H::Byte bytes[SIZE]{};
};
template<unsigned N> constexpr bool encode(const OBJECT<N>& b,FRAME<N>& out) noexcept {
 H::Digest seal{};
 if(!INTEGRITY::digest(b,seal))return false;
 FRAME<N> f{};U at=0;
 const U head[]={SCHEMA,b.group.key.catalog,b.group.key.object,b.group.key.revision,
 b.ledger,b.count,b.group.map.extent};
 for(U v:head)W::put(f.bytes,at,v);
 for(unsigned i=0;i<=N;++i){
  const auto& p=b.pages[i];const auto& a=b.group.map.part[i];
  const U base[]={p.member,a.begin,a.length,U(p.level)};
  for(U v:base)W::put(f.bytes,at,v);
  if(p.level!=LEVEL::NONE){
   const U stamp[]={p.stamp.protocol,p.stamp.clock_source,p.stamp.clock.seconds,p.stamp.clock.femtoseconds};
   for(U v:stamp)W::put(f.bytes,at,v);
  }else at+=32;
  if(p.level==LEVEL::DIMEPIECE){
   const auto& r=p.evidence;
   const U fields[]={r.sequence,r.actor,r.custodian,r.tool,r.tool_revision,
    r.clock_resolution_fs,r.clock_uncertainty_fs,r.clock_calibration,
    r.source_record,r.transaction,r.accounting_period,U(r.event),r.extent,r.ledger};
   for(U v:fields)W::put(f.bytes,at,v);
   W::put_digest(f.bytes,at,r.payload);W::put_digest(f.bytes,at,r.previous);
   W::put_digest(f.bytes,at,r.seal);
  }else at+=208;
 }
 if(at!=FRAME<N>::SIZE)return false;
 out=f;return true;
}
template<unsigned N> constexpr STATUS decode(const H::Byte* bytes,U size,
 const H::Digest* independent,OBJECT<N>& out) noexcept {
 if(!bytes||size!=FRAME<N>::SIZE)return STATUS::CONTRADICTED;
 U at=0;
 if(W::get(bytes,at)!=SCHEMA)return STATUS::CONTRADICTED;
 P::KEY key{};key.catalog=W::get(bytes,at);key.object=W::get(bytes,at);key.revision=W::get(bytes,at);
 OBJECT<N> b{};b.ledger=W::get(bytes,at);
 if(W::get(bytes,at)!=N+1)return STATUS::CONTRADICTED;
 const U total=W::get(bytes,at);
 U members[N+1]{},lengths[N+1]{},cursor=0;
 for(unsigned i=0;i<=N;++i){
  auto& p=b.pages[i];members[i]=W::get(bytes,at);
  const U begin=W::get(bytes,at);lengths[i]=W::get(bytes,at);
  if(begin!=cursor||lengths[i]>~U(0)-cursor)return STATUS::CONTRADICTED;
  cursor+=lengths[i];
  const U level=W::get(bytes,at);
  if(level>U(LEVEL::DIMEPIECE))return STATUS::CONTRADICTED;
  p.member=members[i];p.datum={key.catalog,key.object,key.revision,p.member};p.level=LEVEL(level);
  if(p.level!=LEVEL::NONE){
   p.stamp.key=p.datum;p.stamp.present=true;
   p.stamp.protocol=W::get(bytes,at);p.stamp.clock_source=W::get(bytes,at);
   p.stamp.clock.seconds=W::get(bytes,at);p.stamp.clock.femtoseconds=W::get(bytes,at);
  }else for(unsigned j=0;j<32;++j)if(bytes[at++]!=0)return STATUS::CONTRADICTED;
  if(p.level==LEVEL::DIMEPIECE){
   auto& r=p.evidence;r.stamp=p.stamp;
   r.sequence=W::get(bytes,at);r.actor=W::get(bytes,at);r.custodian=W::get(bytes,at);
   r.tool=W::get(bytes,at);r.tool_revision=W::get(bytes,at);
   r.clock_resolution_fs=W::get(bytes,at);r.clock_uncertainty_fs=W::get(bytes,at);
   r.clock_calibration=W::get(bytes,at);r.source_record=W::get(bytes,at);
   r.transaction=W::get(bytes,at);r.accounting_period=W::get(bytes,at);
   const U event=W::get(bytes,at);
   if(event>U(D::EVENT::VERIFY))return STATUS::CONTRADICTED;
   r.event=D::EVENT(event);r.extent=W::get(bytes,at);r.ledger=W::get(bytes,at);
   r.payload=W::get_digest(bytes,at);r.previous=W::get_digest(bytes,at);r.seal=W::get_digest(bytes,at);
  }else for(unsigned j=0;j<208;++j)if(bytes[at++]!=0)return STATUS::CONTRADICTED;
 }
 if(at!=size||cursor!=total||!P::group<N>(key,members,lengths,b.group))return STATUS::CONTRADICTED;
 b.count=N+1;
 const auto state=INTEGRITY::verify(b,independent);
 if(state==STATUS::READY)out=b;
 return state;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
