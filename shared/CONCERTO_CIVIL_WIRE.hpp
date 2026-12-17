// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_PERIOD_WIRE.hpp"
#include "CONCERTO_CHINA_SCHEDULE.hpp"
namespace GLONASS::CONCERTO::CIVIL_WIRE {
namespace W=TEMPORAL_WIRE;
namespace X=TEMPORAL;
namespace G=GREGORIAN;
namespace S=CHINA_SCHEDULE;
namespace H=W::H;
using Byte=W::Byte;
using STATUS=X::STATUS;
enum class KIND:U { GREGORIAN=1,IMPORTED_SCHEDULE=2 };
inline constexpr U SCHEMA=0x4354434956490001ULL,HEADER=32,WORDS=24,
 BODY=HEADER+W::SIZE,SIZE=BODY+WORDS*8+32;
struct FRAME {Byte bytes[SIZE]{};};
constexpr bool digest(const FRAME& f,H::Digest& out) noexcept {
 return W::B::digest(f.bytes,SIZE,out);
}
constexpr STATUS assemble(const X::RECORD& r,W::LINK link,const G::VIEW& g,
 const S::VIEW* schedule,FRAME& out) noexcept {
 W::FRAME inner{};const auto q=W::encode(r,link,inner);if(q!=STATUS::EXACT)return q;
 FRAME f{};
 W::B::put(f.bytes,SCHEMA);
 W::B::put(f.bytes+8,U(schedule?KIND::IMPORTED_SCHEDULE:KIND::GREGORIAN));
 W::B::put(f.bytes+16,W::SIZE);W::B::put(f.bytes+24,WORDS*8+32);
 for(U i=0;i<W::SIZE;++i)f.bytes[HEADER+i]=inner.bytes[i];
 U words[WORDS]={g.epoch.midnight.year,g.epoch.midnight.month,g.epoch.midnight.day,
 g.epoch.source,g.epoch.revision,g.civil.date.year,g.civil.date.month,g.civil.date.day,
 g.civil.second,g.civil.femtosecond};
 if(schedule){
  const auto& s=*schedule;
  const U fields[]={U(s.kind),s.schedule,s.source,s.revision,s.protocol,s.jurisdiction,
   s.row,s.day,s.year,s.month,U(s.intercalary),U(s.work)};
  for(unsigned i=0;i<12;++i)words[10+i]=fields[i];
  for(unsigned i=0;i<32;++i)f.bytes[BODY+WORDS*8+i]=s.commitment.bytes[i];
 }
 for(unsigned i=0;i<WORDS;++i)
  if(!W::put_word(f.bytes+BODY+i*8,words[i]))return STATUS::REJECTED;
 if(!W::B::Z::fold(f.bytes+BODY,WORDS*8,false))return STATUS::REJECTED;
 out=f;return STATUS::EXACT;
}
constexpr STATUS encode(const X::RECORD& r,W::LINK link,const G::EPOCH& epoch,FRAME& out) noexcept {
 G::VIEW g{};const auto q=G::project(r,epoch,g);if(q!=STATUS::EXACT)return q;
 return assemble(r,link,g,nullptr,out);
}
constexpr STATUS encode(const X::RECORD& r,W::LINK link,const G::EPOCH& epoch,
 const S::TABLE& table,const H::Digest* table_seal,FRAME& out) noexcept {
 if(table.protocol!=r.basis.protocol)return STATUS::INCOMPARABLE;
 S::VIEW s{};const auto q=S::project(r,epoch,table,table_seal,s);if(q!=STATUS::EXACT)return q;
 return assemble(r,link,s.civil,&s,out);
}
struct CONTENT {X::RECORD record{};KIND kind{};G::VIEW civil{};S::VIEW schedule{};};
// Independently retained epoch, table and commitments are caller inputs.
// A self-consistent frame alone cannot establish the correct epoch or source.
constexpr STATUS decode(const Byte* bytes,U size,W::LINK link,const G::EPOCH& epoch,
 const S::TABLE* table,const H::Digest* table_seal,const H::Digest* frame_seal,
 CONTENT& out) noexcept {
 if(!bytes||size!=SIZE||!W::valid(link)||!G::valid(epoch)||
 W::B::get(bytes)!=SCHEMA||W::B::get(bytes+16)!=W::SIZE||
 W::B::get(bytes+24)!=WORDS*8+32)return STATUS::REJECTED;
 const U kind=W::B::get(bytes+8);
 if(kind!=U(KIND::GREGORIAN)&&kind!=U(KIND::IMPORTED_SCHEDULE))return STATUS::REJECTED;
 if(!frame_seal)return STATUS::HOLD;
 H::Digest actual{},inner{};
 if(!W::B::digest(bytes,size,actual)||!H::equal(actual,*frame_seal)||
 !W::B::digest(bytes+HEADER,W::SIZE,inner))return STATUS::REJECTED;
 CONTENT c{};c.kind=KIND(kind);
 const auto q=W::decode(bytes+HEADER,W::SIZE,link,&inner,c.record);
 if(q!=STATUS::EXACT)return q;
 if(X::assess(c.record)!=STATUS::EXACT)return STATUS::REJECTED;
 FRAME canonical{};STATUS s=STATUS::REJECTED;
 if(c.kind==KIND::GREGORIAN){
  if(table||table_seal)return STATUS::REJECTED;
  s=G::project(c.record,epoch,c.civil);if(s!=STATUS::EXACT)return s;
  s=encode(c.record,link,epoch,canonical);
 }else{
  if(!table||!table_seal)return STATUS::HOLD;
  s=S::project(c.record,epoch,*table,table_seal,c.schedule);if(s!=STATUS::EXACT)return s;
  c.civil=c.schedule.civil;
  s=encode(c.record,link,epoch,*table,table_seal,canonical);
 }
 if(s!=STATUS::EXACT)return s;
 for(U i=0;i<SIZE;++i)if(canonical.bytes[i]!=bytes[i])return STATUS::REJECTED;
 out=c;return STATUS::EXACT;
}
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
