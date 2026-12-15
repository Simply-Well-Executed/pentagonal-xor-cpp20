// SPDX-License-Identifier: 0BSD
#pragma once
#include "BITTPARING.hpp"
namespace GLONASS::BITTPARING::BINDER {
namespace H=CGMPX::H;
namespace Z=CGMPX::Z;
using STATUS=CGMPX::B::STATUS;
using Byte=::GLONASS::BITTPARING::Byte;
using U=::GLONASS::BITTPARING::U;
inline constexpr U SCHEMA=0x42505442494e0001ULL, HEADER=32, MAX_FRAME=41;
struct KEY {U record{},revision{};};
struct VALUE {KEY key{};unsigned width{};U a{},b{};};
struct FRAME {Byte bytes[MAX_FRAME]{};U size{};};
constexpr bool valid(KEY k) noexcept {return k.record&&k.revision;}
constexpr void put(Byte* p,U v) noexcept {
 for(unsigned j=0;j<8;++j)p[j]=Byte(v>>(8*j));
}
constexpr U get(const Byte* p) noexcept {
 U v=0;for(unsigned j=0;j<8;++j)v|=U(p[j])<<(8*j);return v;
}
constexpr bool digest(const Byte* p,U n,H::Digest& out) noexcept {
 H::Stream h;return h.update(p,n)&&h.finish(out);
}
// BINDER subframe: schema, source record, revision, payload extent,
// followed by ZIPPER-folded canonical BITTPARING bytes.
constexpr bool encode(const VALUE& v,FRAME& out) noexcept {
 if(!valid(v.key))return false;
 FRAME f{};U n=0;
 if(!BITTPARING::encode(v.a,v.b,v.width,f.bytes+HEADER,9,n))return false;
 if(!Z::fold(f.bytes+HEADER,n,false))return false;
 put(f.bytes,SCHEMA);put(f.bytes+8,v.key.record);
 put(f.bytes+16,v.key.revision);put(f.bytes+24,n);
 f.size=HEADER+n;out=f;return true;
}
// Expected archive digest must come from independently retained custody.
// Never publish decoded data on HOLD or contradiction.
constexpr STATUS decode(const Byte* p,U n,KEY expected,
 const H::Digest* seal,VALUE& out) noexcept {
 if(!p||n<HEADER+1||n>MAX_FRAME||!valid(expected))return STATUS::CONTRADICTED;
 if(get(p)!=SCHEMA||get(p+8)!=expected.record||
 get(p+16)!=expected.revision||get(p+24)!=n-HEADER)return STATUS::CONTRADICTED;
 if(!seal)return STATUS::HOLD;
 H::Digest observed{};
 if(!digest(p,n,observed)||!H::equal(observed,*seal))return STATUS::CONTRADICTED;
 Byte scratch[9]{};
 for(U j=0;j<n-HEADER;++j)scratch[j]=p[HEADER+j];
 if(!Z::fold(scratch,n-HEADER,true))return STATUS::CONTRADICTED;
 VALUE v{expected,unsigned(scratch[0]),0,0};
 if(!BITTPARING::decode(scratch,n-HEADER,v.a,v.b))return STATUS::CONTRADICTED;
 out=v;return STATUS::READY;
}
struct ACCOUNT {CGMPX::B::BYTES original{},archive{},restored{};};
// Baseline includes the same four LE64 header words, plus two U64 values.
// External seals, outer BOOK/MAGAZINE framing and durable storage excluded.
constexpr bool account(unsigned width,ACCOUNT& out) noexcept {
 const U n=BITTPARING::extent(width);
 if(!n)return false;
 out={{HEADER+16},{HEADER+n},{HEADER+16}};return true;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
