// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_RATIONAL_PHASE.hpp"
#include "BITTPARING_BINDER.hpp"
#include "BACKCAP.hpp"
namespace GLONASS::CONCERTO::TEMPORAL_WIRE {
namespace X=TEMPORAL;
namespace B=::GLONASS::BITTPARING::BINDER;
namespace P=::GLONASS::BITTPARING;
namespace K=::GLONASS::ORTICULA::BANKED;
namespace A=::GLONASS::ORTICULA::BACKCAP;
namespace H=B::H;
using Byte=B::Byte;
using STATUS=X::STATUS;
inline constexpr U SCHEMA=0x4354574952450001ULL,WORDS=16,HEADER=32,SIZE=HEADER+WORDS*8;
struct FRAME {Byte bytes[SIZE]{};};
struct LINK {U record{},revision{};};
constexpr bool valid(LINK k) noexcept{return k.record&&k.revision;}
// Fixed-width reversible interleave of the two 32-bit halves of each U64.
// No variable width, native padding, compression claim or discarded bits.
constexpr bool put_word(Byte* p,U v) noexcept {
 U packed=0;if(!P::pair(v&0xffffffffULL,v>>32,32,packed))return false;
 B::put(p,packed);return true;
}
constexpr bool get_word(const Byte* p,U& v) noexcept {
 U low=0,high=0;if(!P::unpair(B::get(p),32,low,high))return false;
 v=low|(high<<32);return true;
}
constexpr STATUS encode(const X::RECORD& r,LINK link,FRAME& out) noexcept {
 if(!valid(link))return STATUS::REJECTED;
 const auto s=X::assess(r);if(s==STATUS::REJECTED)return s;
 // Explicit absence is serialized as zero time with presence=0.
 FRAME f{};B::put(f.bytes,SCHEMA);B::put(f.bytes+8,link.record);
 B::put(f.bytes+16,link.revision);B::put(f.bytes+24,WORDS*8);
 const auto k=r.identity.key;
 const U words[WORDS]={k.catalog,k.object,k.revision,k.datum,
 r.identity.source,r.identity.revision,U(r.identity.role),r.basis.origin,
 r.basis.clock_source,r.basis.protocol,U(r.basis.scale),r.elapsed.seconds,
 r.elapsed.femtoseconds,U(r.present),0,0};
 for(unsigned i=0;i<WORDS;++i)if(!put_word(f.bytes+HEADER+8*i,words[i]))return STATUS::REJECTED;
 if(!B::Z::fold(f.bytes+HEADER,WORDS*8,false))return STATUS::REJECTED;
 out=f;return STATUS::EXACT;
}
constexpr bool digest(const FRAME& f,H::Digest& out) noexcept {
 return B::digest(f.bytes,SIZE,out);
}
// Verify independent outer commitment before exposing a decoded record.
// EXACT denotes successful serialization, not timestamp presence.
constexpr STATUS decode(const Byte* bytes,U size,LINK link,const H::Digest* expected,
 X::RECORD& out) noexcept {
 if(!bytes||size!=SIZE||!valid(link)||B::get(bytes)!=SCHEMA||
 B::get(bytes+8)!=link.record||B::get(bytes+16)!=link.revision||
 B::get(bytes+24)!=WORDS*8)return STATUS::REJECTED;
 Byte body[WORDS*8]{};
 for(U i=0;i<WORDS*8;++i)body[i]=bytes[HEADER+i];
 if(!B::Z::fold(body,WORDS*8,true))return STATUS::REJECTED;
 U w[WORDS]{};
 for(unsigned i=0;i<WORDS;++i)if(!get_word(body+8*i,w[i]))return STATUS::REJECTED;
 if(w[13]>1||w[14]||w[15])return STATUS::REJECTED;
 X::RECORD r{{{w[0],w[1],w[2],w[3]},w[4],w[5],X::ROLE(w[6])},
 {w[7],w[8],w[9],X::SCALE(w[10])},{w[11],w[12]},w[13]==1};
 if(X::assess(r)==STATUS::REJECTED)return STATUS::REJECTED;
 if(!expected)return STATUS::HOLD;
 H::Digest actual{};if(!B::digest(bytes,size,actual)||!H::equal(actual,*expected))return STATUS::REJECTED;
 out=r;return STATUS::EXACT;
}
struct ACCOUNT {U members{},sidecar_bytes{},payload_bytes{},archive_bytes{};};
// BANKED metadata and BACKCAP archive framing are unchanged. Sidecars
// are additional payload bytes, not physical shelf length or compression.
constexpr bool account(U members,U existing_payload,ACCOUNT& out) noexcept {
 if(!K::valid(members)||members>~U(0)/SIZE)return false;
 const U extra=members*SIZE;
 if(existing_payload>~U(0)-extra)return false;
 A::BYTES result{};
 if(!A::archive(members,{existing_payload+extra},result))return false;
 out={members,extra,existing_payload+extra,result.value};return true;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
