// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_WINDOWS_LIMITS.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
namespace W=WINDOWS_LIMITS;
inline constexpr U SCHEMA=0x4243504657410001ULL,BODY=112,SIZE=144;
enum class KIND:U {INTENT=1,COMMIT=2};
struct RECORD {KIND kind{};U sequence{};PAGE page{};};
struct WIRE {F::Byte bytes[SIZE]{};};
constexpr bool valid_record(const RECORD& r) noexcept {
 return r.sequence&&valid(r.page)&&r.page.offset%W::PAGE_BYTES==0&&
 r.page.offset<=~U(0)-W::PAGE_BYTES&&
 (r.kind==KIND::INTENT||r.kind==KIND::COMMIT);
}
constexpr bool matches(const RECORD& a,const RECORD& b) noexcept {
 return a.sequence==b.sequence&&T::same(a.page.key,b.page.key)&&
 a.page.offset==b.page.offset&&a.page.extent==b.page.extent&&
 a.page.generation==b.page.generation&&H::equal(a.page.seal,b.page.seal);
}
constexpr bool encode(const RECORD& r,WIRE& out) noexcept {
 if(!valid_record(r))return false;
 WIRE w{};const auto& p=r.page;
 const U words[]={SCHEMA,U(r.kind),r.sequence,p.key.catalog,p.key.object,
 p.key.revision,p.key.datum,p.offset,p.extent,p.generation};
 for(unsigned j=0;j<10;++j)F::put(w.bytes+8*j,words[j]);
 for(unsigned j=0;j<32;++j)w.bytes[80+j]=p.seal.bytes[j];
 H::Digest d{};if(!F::digest(w.bytes,BODY,d))return false;
 for(unsigned j=0;j<32;++j)w.bytes[BODY+j]=d.bytes[j];
 out=w;return true;
}
constexpr bool decode(const WIRE& w,RECORD& out) noexcept {
 H::Digest d{},stored{};
 for(unsigned j=0;j<32;++j)stored.bytes[j]=w.bytes[BODY+j];
 if(!F::digest(w.bytes,BODY,d)||!H::equal(d,stored)||F::get(w.bytes)!=SCHEMA)return false;
 RECORD r{};r.kind=KIND(F::get(w.bytes+8));r.sequence=F::get(w.bytes+16);
 r.page.key={F::get(w.bytes+24),F::get(w.bytes+32),F::get(w.bytes+40),F::get(w.bytes+48)};
 r.page.offset=F::get(w.bytes+56);r.page.extent=F::get(w.bytes+64);
 r.page.generation=F::get(w.bytes+72);
 for(unsigned j=0;j<32;++j)r.page.seal.bytes[j]=w.bytes[80+j];
 r.page.state=STATE::WRITEBACK_PENDING;
 if(!valid_record(r))return false;
 out=r;return true;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
