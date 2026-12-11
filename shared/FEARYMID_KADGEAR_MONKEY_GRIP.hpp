// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_VAULT_WIRE.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MONKEY_GRIP {
namespace R01=VAULT_WIRE;
namespace P=R01::P;namespace A=R01::A;namespace T=R01::T;
namespace V=R01::V;namespace Q=R01::Q;namespace C=R01::C;
using OBJECT=R01::OBJECT;using NAME=R01::NAME;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr U PROTOCOL=R01::PROTOCOL;
constexpr unsigned HEADER=R01::HEADER,ROW_META=R01::ROW_META,LIMIT=R01::LIMIT;
constexpr unsigned WORKSPACE=ROW_META+A::ROW_LIMIT;
enum class STATUS { HOLD,REJECTED,MATCH };
constexpr bool name(P::KEY k,NAME& n) noexcept {return R01::name(k,n);}
// Sink stages bytes at absolute offsets. It must not publish on failure.
// No complete wire temporary; existing logical object remains caller-owned.
template<class Sink> constexpr bool encode_stream(const OBJECT& o,Sink& sink,unsigned& size) noexcept {
 if(!R01::valid(o))return false;
 unsigned char h[HEADER]{};const auto& k=o.value.key;const auto& b=o.value.boundary;
 const U fields[]{PROTOCOL,k.manifest,k.epoch,k.first,k.count,b.before.last_receipt,
 o.predecessor_watermark,b.watermark};
 for(unsigned i=0;i<8;++i)C::put(h+8*i,fields[i]);
 if(!sink(0,h,HEADER))return false;
 unsigned at=HEADER;
 for(U i=0;i<k.count;++i){
  const auto& s=o.value.segment.rows[i];const auto& cp=s.checkpoint;
  A::ROW row{};if(!A::row(k.manifest,k.first+i,s.entry,cp,row))return false;
  unsigned char m[ROW_META]{};
  const U meta[]{row.size,cp.primary,cp.witness,cp.receipts.write,cp.receipts.flush,
   cp.receipts.readback,cp.receipts.close};
  for(unsigned j=0;j<7;++j)C::put(m+8*j,meta[j]);
  if(!sink(at,m,ROW_META)||!sink(at+ROW_META,row.bytes,row.size))return false;
  at+=ROW_META+row.size;
 }
 size=at;return true;
}
// Source returns exact requested bytes: 0 unavailable, 1 exact, other conflict.
// The source must expose an independently established immutable snapshot.
template<class Source> constexpr STATUS decode_stream(Source& source,unsigned size,OBJECT& out) noexcept {
 if(size<HEADER||size>LIMIT)return STATUS::REJECTED;
 unsigned char h[HEADER]{};auto s=source(0,h,HEADER);
 if(s!=1)return s==0?STATUS::HOLD:STATUS::REJECTED;
 if(C::get(h)!=PROTOCOL)return STATUS::REJECTED;
 OBJECT o{};auto& k=o.value.key;
 k={C::get(h+8),C::get(h+16),C::get(h+24),C::get(h+32)};
 if(!P::valid_key(k))return STATUS::REJECTED;
 o.predecessor_watermark=C::get(h+48);
 auto& seg=o.value.segment;seg.manifest=k.manifest;seg.first=k.first;seg.count=k.count;
 auto& b=o.value.boundary;b.manifest=k.manifest;b.first=k.first;b.count=k.count;b.watermark=C::get(h+56);
 unsigned at=HEADER;
 for(U i=0;i<k.count;++i){
  if(size-at<ROW_META)return STATUS::REJECTED;
  unsigned char m[ROW_META]{};s=source(at,m,ROW_META);
  if(s!=1)return s==0?STATUS::HOLD:STATUS::REJECTED;
  U n=C::get(m);if(n<A::ROW_HEADER||n>A::ROW_LIMIT||n>size-at-ROW_META)return STATUS::REJECTED;
  A::ROW row{};row.size=static_cast<unsigned>(n);s=source(at+ROW_META,row.bytes,row.size);
  if(s!=1)return s==0?STATUS::HOLD:STATUS::REJECTED;
  auto& slot=seg.rows[i];
  if(!R01::read_row(row.bytes,row.size,k.manifest,k.first+i,slot))return STATUS::REJECTED;
  slot.checkpoint.primary=C::get(m+8);slot.checkpoint.witness=C::get(m+16);
  slot.checkpoint.receipts={C::get(m+24),C::get(m+32),C::get(m+40),C::get(m+48)};
  V::REQUEST r{};bool root=false;
  if(!Q::decode(slot.entry.primary,r,root))return STATUS::REJECTED;
  if(!i)b.before={k.epoch,k.first,C::get(h+40),r.tx.before};
  b.after={k.epoch,k.first+i+1,slot.entry.trace.close,r.tx.after};
  at+=ROW_META+row.size;
 }
 if(at!=size||!R01::valid(o))return STATUS::REJECTED;
 // Re-encode against source to confirm canonical exact bytes, one chunk at a time.
 STATUS result=STATUS::MATCH;
 auto compare=[&](unsigned offset,const unsigned char* p,unsigned n) constexpr noexcept {
  unsigned char actual[WORKSPACE]{};
  if(n>WORKSPACE){result=STATUS::REJECTED;return false;}
  unsigned r=source(offset,actual,n);
  if(r!=1){result=r?STATUS::REJECTED:STATUS::HOLD;return false;}
  for(unsigned i=0;i<n;++i)if(actual[i]!=p[i]){result=STATUS::REJECTED;return false;}
  return true;
 };
 unsigned total=0;
 if(!encode_stream(o,compare,total))return result==STATUS::MATCH?STATUS::REJECTED:result;
 if(total!=size)return STATUS::REJECTED;
 out=o;return STATUS::MATCH;
}
}
