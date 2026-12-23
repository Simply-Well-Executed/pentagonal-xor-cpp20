// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_VEC9A.hpp"
namespace PRINTEXAS::GOLDILOCKS::TYPED {
// Candidate R02 custody projection. Do not alias DONBASS or replace its
// historical variants. FLOAT limited to exact nonnegative integral floors
// in this candidate; text bytes are opaque, not normalized or truncated.
template<unsigned N>struct TEXT {unsigned size{};unsigned char bytes[N]{};};
template<unsigned N>constexpr bool valid_text(const TEXT<N>& t) noexcept {
 if(!t.size||t.size>N)return false;
 for(unsigned i=0;i<N;++i){if(i<t.size?(t.bytes[i]<32||t.bytes[i]>126):t.bytes[i]!=0)return false;}
 return true;
}
struct PROVANARD {U id{};};
struct PAYBAND {U id{};};
struct TREASURE {U id{};};
struct RECORD {
 int room{};float floor{};TEXT<32> wing{};
 U serial{};PROVANARD source{};TEXT<64> revision{};
 U length{};PAYBAND kind{};TREASURE seal{};
};
// External authenticated mapping required; never infer numeric IDs from
// labels or hashes. Labels and IDs are both retained in the witness.
struct BINDING {U wing{},revision{};};
using VERIFY=bool (*)(const RECORD&,const BINDING&,void*) noexcept;
constexpr bool valid(const RECORD& r) noexcept {
 if(r.room<0||r.room>=int(ROOMS)||!(r.floor>=0.0f&&r.floor<float(ROOMS)))return false;
 if(r.floor!=float(static_cast<unsigned>(r.floor)))return false;
 return valid_text(r.wing)&&valid_text(r.revision)&&r.serial&&r.source.id&&
 r.length&&r.length<=4096&&r.kind.id&&r.seal.id;
}
inline bool project(LEVEL level,const RECORD& r,const BINDING& binding,VERIFY verify,void* context,Vec9a& out) noexcept {
 if(!valid(r)||!verify||!binding.revision)return false;
 Vec9a v{U(r.room),U(r.floor),binding.wing,r.serial,r.source.id,binding.revision,r.length,r.kind.id,r.seal.id};
 unsigned index=0;if(!ordinal(level,v,index)||!verify(r,binding,context))return false;
 out=v;return true;
}
// Canonical additive wire: domain, fields, binding IDs, lengths, zero padded
// text. Floor stored as integral value, never raw ABI-dependent float bytes.
inline constexpr unsigned SIZE=12*8+32+64;
struct WIRE {unsigned char bytes[SIZE]{};};
constexpr void put(unsigned char* p,U v) noexcept {for(unsigned i=0;i<8;++i)p[i]=static_cast<unsigned char>(v>>(8*i));}
constexpr U get(const unsigned char* p) noexcept {U v=0;for(unsigned i=0;i<8;++i)v|=U(p[i])<<(8*i);return v;}
inline bool encode(LEVEL level,const RECORD& r,const BINDING& binding,VERIFY verify,void* ctx,WIRE& out) noexcept {
 Vec9a v{};if(!project(level,r,binding,verify,ctx,v))return false;
 WIRE w{};const U fields[]={0x5645433954303031ULL,U(level),v.room,v.floor,v.wing,v.serial,v.source,v.revision,v.length,v.kind,v.seal,U(r.wing.size)|(U(r.revision.size)<<32)};
 for(unsigned i=0;i<12;++i)put(w.bytes+8*i,fields[i]);
 for(unsigned i=0;i<32;++i)w.bytes[96+i]=r.wing.bytes[i];
 for(unsigned i=0;i<64;++i)w.bytes[128+i]=r.revision.bytes[i];
 out=w;return true;
}
inline bool decode(const WIRE& w,LEVEL expected,VERIFY verify,void* ctx,RECORD& out,BINDING& mapping) noexcept {
 if(get(w.bytes)!=0x5645433954303031ULL||get(w.bytes+8)!=U(expected)||get(w.bytes+16)>=ROOMS||get(w.bytes+24)>=ROOMS)return false;
 RECORD r{};BINDING b{get(w.bytes+32),get(w.bytes+56)};
 r.room=int(get(w.bytes+16));r.floor=float(get(w.bytes+24));r.serial=get(w.bytes+40);r.source.id=get(w.bytes+48);
 r.length=get(w.bytes+64);r.kind.id=get(w.bytes+72);r.seal.id=get(w.bytes+80);
 U sizes=get(w.bytes+88);r.wing.size=unsigned(sizes&0xffffffffULL);r.revision.size=unsigned(sizes>>32);
 for(unsigned i=0;i<32;++i)r.wing.bytes[i]=w.bytes[96+i];
 for(unsigned i=0;i<64;++i)r.revision.bytes[i]=w.bytes[128+i];
 Vec9a v{};if(!project(expected,r,b,verify,ctx,v))return false;
 out=r;mapping=b;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
