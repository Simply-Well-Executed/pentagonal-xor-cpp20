// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DISCIPLINE_DISPLAY_WIRE_R02.hpp"
#include "GLONASS_MEMORYGON_CORE_DDR.hpp"
#include "../THAIZARKEEPERS.hpp"
// Reversible byte custody, not native durable storage.
namespace GLONASS::LINKING_CUSTODY {
namespace W=::GLONASS::DISCIPLINE_DISPLAY_WIRE;
namespace M=::GLONASS::MEMORYGON;
namespace J=M::J;
namespace H=::DAVINCI::OPTIMAL::THAIZARKEEPERS;
using U=J::U64;
using STATUS=J::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr U PROTOCOL=0x4C4E4B4D00000001ULL;
inline constexpr unsigned BLOCK=M::N, CAPACITY=(W::MAX_BYTES+BLOCK-1)/BLOCK;
struct KEY {U stream{},sequence{},previous{};};
constexpr bool valid(KEY k) noexcept {
 return k.stream&&k.sequence&&k.previous==k.sequence-1;
}
constexpr bool same(KEY a,KEY b) noexcept {
 return a.stream==b.stream&&a.sequence==b.sequence&&a.previous==b.previous;
}
struct FRAME {
 U protocol{};KEY key{};unsigned length{},count{};
 M::BYTES block[CAPACITY]{};
};
// Full snapshot mode, no reference XOR. Reuse actual MEMORYGON THRICE_MAP
// independently per padded block; no compression or encryption claim.
constexpr STATUS pack(const W::FRAME& source,KEY key,FRAME& out) noexcept {
 if(!valid(key)||source.size<W::HEADER||source.size>W::MAX_BYTES)return STATUS::REJECTED;
 const auto map=M::THRICE_MAP();if(map.status!=STATUS::PASS)return STATUS::REJECTED;
 FRAME f{};f.protocol=PROTOCOL;f.key=key;f.length=source.size;
 f.count=(f.length+BLOCK-1)/BLOCK;
 for(unsigned b=0;b<f.count;++b)for(unsigned i=0;i<BLOCK;++i){
  unsigned p=b*BLOCK+map.map.source_at[i];
  f.block[b].data[i]=p<f.length?source.byte[p]:0;
 }
 out=f;return STATUS::PASS;
}
constexpr STATUS unpack(const FRAME& f,KEY expected,W::FRAME& out) noexcept {
 if(!valid(expected)||!same(f.key,expected)||f.protocol!=PROTOCOL||
 f.length<W::HEADER||f.length>W::MAX_BYTES||f.count!=(f.length+BLOCK-1)/BLOCK||
 f.count>CAPACITY)return STATUS::REJECTED;
 const auto map=M::THRICE_MAP();if(map.status!=STATUS::PASS)return STATUS::REJECTED;
 W::FRAME b{};b.size=f.length;
 for(unsigned k=0;k<f.count;++k)for(unsigned i=0;i<BLOCK;++i){
  const unsigned p=k*BLOCK+map.map.source_at[i];const auto v=f.block[k].data[i];
  if(p<b.size)b.byte[p]=v;else if(v)return STATUS::REJECTED;
 }
 // Inactive blocks outside logical object, never interpreted.
 out=b;return STATUS::PASS;
}
constexpr STATUS verify(const FRAME& f,KEY key,const W::R::REGISTRY& expected,
 W::R::FAMILY family,const W::X::RECORD& symbols,W::G::CUSTODY custody,
 const W::S::PLAN& plan,U revision,const J::EVIDENCE& evidence,W::V::VIEW& out) noexcept {
 W::FRAME bytes{};if(unpack(f,key,bytes)!=STATUS::PASS)return STATUS::REJECTED;
 W::V::VIEW v{};auto s=W::decode(bytes,expected,family,symbols,custody,plan,revision,v);
 if(s==W::STATUS::HOLD)return J::PENTAGONAL_XAND(evidence)==STATUS::REJECTED?STATUS::REJECTED:STATUS::HOLD;
 if(s!=W::STATUS::EXACT)return STATUS::REJECTED;
 auto gate=J::PENTAGONAL_XAND(evidence);
 if(gate!=STATUS::PASS)return gate;
 out=v;return STATUS::PASS;
}
struct ACK {
 KEY key{};U receipt{};H::CLOCK observed{};
 H::SAVE_STATUS status{H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED};
 J::WITNESS flush{},readback{};
 FRAME bytes{};
};
class WATERMARK {
 U stream_{},last_{},receipt_{};H::CLOCK time_{};
public:
 constexpr explicit WATERMARK(U stream) noexcept:stream_(stream){}
 constexpr U claimed_sequence()const noexcept{return last_;}
 constexpr H::SAVE_STATUS native_persistence()const noexcept {
  return H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;
 }
 constexpr STATUS admit(const ACK& a,const W::R::REGISTRY& expected,W::R::FAMILY family,
 const W::X::RECORD& symbols,W::G::CUSTODY custody,const W::S::PLAN& plan,
 U revision,const J::EVIDENCE& evidence,W::V::VIEW& out) noexcept {
  if(!stream_||last_==~U(0)||!same(a.key,{stream_,last_+1,last_})||
   !H::VALID(a.observed)||(last_&&H::LESS(a.observed,time_))||
   (a.receipt&&a.receipt<=receipt_)||
   unsigned(a.flush)>unsigned(J::WITNESS::VERIFIED)||
   unsigned(a.readback)>unsigned(J::WITNESS::VERIFIED)||
   unsigned(a.status)>unsigned(H::SAVE_STATUS::NATIVE_ACKNOWLEDGED))return STATUS::REJECTED;
  W::V::VIEW v{};auto s=verify(a.bytes,a.key,expected,family,symbols,custody,plan,revision,evidence,v);
  if(s==STATUS::REJECTED)return s;
  if(s!=STATUS::PASS||!a.receipt||a.flush!=J::WITNESS::VERIFIED||
   a.readback!=J::WITNESS::VERIFIED||a.status!=H::SAVE_STATUS::NATIVE_ACKNOWLEDGED)return STATUS::HOLD;
  last_=a.key.sequence;receipt_=a.receipt;time_=a.observed;out=v;
  return STATUS::PASS; // external claim reconciliation only
 }
};
constexpr bool fixtures() noexcept {
 constexpr W::G::CUSTODY c{23,9,1,1};constexpr KEY key{1,1,0};
 W::S::PLAN p{};if(W::S::uniform(12,1,p)!=W::STATUS::EXACT)return false;
 W::X::RECORD x{};if(W::X::bind(W::X::CANONICAL,0,c,p,1,x)!=W::STATUS::EXACT)return false;
 W::R::REGISTRY r{};r.catalog=1;r.revision=1;r.count=2;
 r.node[0]={{1,1,1},{2,1,1},{3,1,1},0,W::R::FAMILY::mathematics,W::R::KIND::formal,{},0};
 r.node[1]={{1,2,1},{2,2,1},{3,2,1},1,W::R::FAMILY::mathematics,W::R::KIND::categorical,{},10};
 W::FRAME b{},restored{};FRAME f{};W::V::VIEW v{};
 if(W::encode(r,W::R::FAMILY::mathematics,x,c,p,1,b)!=W::STATUS::EXACT||
 pack(b,key,f)!=STATUS::PASS||unpack(f,key,restored)!=STATUS::PASS||!W::equal(b,restored))return false;
 J::EVIDENCE e{};for(auto& lane:e.lane)lane=J::WITNESS::VERIFIED;
 WATERMARK mark{1};ACK a{};a.key=key;a.bytes=f;
 auto admit=[&]() constexpr noexcept {return mark.admit(a,r,W::R::FAMILY::mathematics,x,c,p,1,e,v);};
 if(admit()!=STATUS::HOLD||mark.claimed_sequence())return false;
 a.receipt=1;a.flush=a.readback=J::WITNESS::VERIFIED;a.status=H::SAVE_STATUS::NATIVE_ACKNOWLEDGED;
 a.bytes.block[0].data[0]^=1;
 if(admit()!=STATUS::REJECTED||mark.claimed_sequence())return false;
 a.bytes=f;
 if(admit()!=STATUS::PASS||mark.claimed_sequence()!=1||v.label[1].region_code_point!=0x0142||
 mark.native_persistence()!=H::SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED)return false;
 return admit()==STATUS::REJECTED&&mark.claimed_sequence()==1;
}
// No native writes, flushes, authentication or durable ACK issuance.
}
