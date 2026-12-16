// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TEMPORAL_WIRE.hpp"
namespace GLONASS::CONCERTO::PERIOD_WIRE {
namespace W=TEMPORAL_WIRE;
namespace X=TEMPORAL;
namespace D=DENOMINATION;
namespace P=RATIONAL_PHASE;
namespace H=W::H;
using Byte=W::Byte;
using STATUS=X::STATUS;
enum class KIND:U { DENOMINATION=1,RATIONAL=2 };
inline constexpr U SCHEMA=0x4354504552490001ULL,HEADER=32,WORDS=20,
 BODY=HEADER+W::SIZE,SIZE=BODY+WORDS*8;
struct FRAME {Byte bytes[SIZE]{};};
constexpr bool same(const FRAME& a,const Byte* b) noexcept {
 for(U i=0;i<SIZE;++i)if(a.bytes[i]!=b[i])return false;
 return true;
}
constexpr bool digest(const FRAME& f,H::Digest& out) noexcept {
 return W::B::digest(f.bytes,SIZE,out);
}
constexpr STATUS assemble(const X::RECORD& r,W::LINK link,KIND kind,
 const U(&words)[WORDS],FRAME& out) noexcept {
 W::FRAME temporal{};const auto s=X::assess(r);if(s!=STATUS::EXACT)return s;
 const auto q=W::encode(r,link,temporal);if(q!=STATUS::EXACT)return q;
 FRAME f{};
 W::B::put(f.bytes,SCHEMA);W::B::put(f.bytes+8,U(kind));
 W::B::put(f.bytes+16,W::SIZE);W::B::put(f.bytes+24,WORDS*8);
 for(U i=0;i<W::SIZE;++i)f.bytes[HEADER+i]=temporal.bytes[i];
 for(unsigned i=0;i<WORDS;++i)
  if(!W::put_word(f.bytes+BODY+8*i,words[i]))return STATUS::REJECTED;
 if(!W::B::Z::fold(f.bytes+BODY,WORDS*8,false))return STATUS::REJECTED;
 out=f;return STATUS::EXACT;
}
constexpr STATUS encode(const X::RECORD& r,W::LINK link,const D::PERIOD& p,FRAME& out) noexcept {
 D::VIEW v{};const auto s=D::project(r,p,v);if(s!=STATUS::EXACT)return s;
 const U words[WORDS]={U(p.kind),p.source,p.revision,p.protocol,p.span,
 v.cycle,v.day,v.second,v.femtosecond};
 return assemble(r,link,KIND::DENOMINATION,words,out);
}
// Fixed eight 32-bit limbs per natural; little-endian limb order.
constexpr void pack(const R::NAT<8>& n,U* out) noexcept {
 for(unsigned i=0;i<4;++i)out[i]=U(n.limb[2*i])|(U(n.limb[2*i+1])<<32);
}
constexpr STATUS encode(const X::RECORD& r,W::LINK link,const P::PERIOD& p,FRAME& out) noexcept {
 P::VIEW<8> v{};const auto s=P::project(r,p,v);if(s!=STATUS::EXACT)return s;
 const auto q=P::verify(r,p,v);if(q!=STATUS::EXACT)return q;
 const auto t=p.reference;
 U words[WORDS]={U(t.domain),t.source,p.revision,t.protocol,t.numerator_seconds,
 t.denominator,U(t.approximate),0};
 pack(v.phase.cycle,words+8);
 pack(v.phase.fraction.numerator,words+12);
 pack(v.phase.fraction.denominator,words+16);
 return assemble(r,link,KIND::RATIONAL,words,out);
}
struct CONTENT {
 X::RECORD record{};KIND kind{};
 D::PERIOD denomination{};P::PERIOD rational{};
 D::VIEW denomination_view{};P::VIEW<8> rational_view{};
};
// Outer independently retained commitment binds the embedded temporal
// frame and period. Recompute every derived coordinate and require the
// complete canonical byte sequence, including reserved words, to match.
constexpr STATUS decode(const Byte* bytes,U size,W::LINK link,
 const H::Digest* expected,CONTENT& out) noexcept {
 if(!bytes||size!=SIZE||!W::valid(link)||W::B::get(bytes)!=SCHEMA||
 W::B::get(bytes+16)!=W::SIZE||W::B::get(bytes+24)!=WORDS*8)return STATUS::REJECTED;
 const U kind=W::B::get(bytes+8);
 if(kind!=U(KIND::DENOMINATION)&&kind!=U(KIND::RATIONAL))return STATUS::REJECTED;
 if(!expected)return STATUS::HOLD;
 H::Digest actual{},inner{};
 if(!W::B::digest(bytes,size,actual)||!H::equal(actual,*expected)||
 !W::B::digest(bytes+HEADER,W::SIZE,inner))return STATUS::REJECTED;
 CONTENT c{};
 const auto s=W::decode(bytes+HEADER,W::SIZE,link,&inner,c.record);
 if(s!=STATUS::EXACT)return s;
 if(X::assess(c.record)!=STATUS::EXACT)return STATUS::REJECTED;
 Byte body[WORDS*8]{};
 for(U i=0;i<WORDS*8;++i)body[i]=bytes[BODY+i];
 if(!W::B::Z::fold(body,WORDS*8,true))return STATUS::REJECTED;
 U w[WORDS]{};
 for(unsigned i=0;i<WORDS;++i)if(!W::get_word(body+8*i,w[i]))return STATUS::REJECTED;
 c.kind=KIND(kind);FRAME canonical{};STATUS q=STATUS::REJECTED;
 if(c.kind==KIND::DENOMINATION){
  c.denomination={D::KIND(w[0]),w[1],w[2],w[3],w[4]};
  q=encode(c.record,link,c.denomination,canonical);
  if(q!=STATUS::EXACT)return q;
  q=D::project(c.record,c.denomination,c.denomination_view);
 }else{
  // DOMAIN has default int underlying type; validate before conversion.
  if(w[0]>U(CONCERTO::DOMAIN::TROPICAL_REFERENCE)||w[6]>1)return STATUS::REJECTED;
  c.rational={{CONCERTO::DOMAIN(w[0]),w[4],w[5],w[1],w[3],w[6]==1},w[2]};
  q=encode(c.record,link,c.rational,canonical);
  if(q!=STATUS::EXACT)return q;
  q=P::project(c.record,c.rational,c.rational_view);
 }
 if(q!=STATUS::EXACT)return q;
 if(!same(canonical,bytes))return STATUS::REJECTED;
 out=c;return STATUS::EXACT;
}
// One period sidecar per member, replacing (not adding to) the 160-byte
// temporal-only sidecar. Existing payload and external commitments separate.
constexpr bool account(U members,U existing_payload,W::ACCOUNT& out) noexcept {
 if(!W::K::valid(members)||members>~U(0)/SIZE)return false;
 const U extra=members*SIZE;
 if(existing_payload>~U(0)-extra)return false;
 W::A::BYTES total{};
 if(!W::A::archive(members,{existing_payload+extra},total))return false;
 out={members,extra,existing_payload+extra,total.value};return true;
}
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
