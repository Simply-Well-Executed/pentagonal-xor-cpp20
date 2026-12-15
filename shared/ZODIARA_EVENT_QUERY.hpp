// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA_QUAERO.hpp"
#include "SUMINSTAR_VOLATILE.hpp"
namespace GLONASS::ZODIARA::EVENT_QUERY {
namespace R=S::REGULAR;
namespace V=S::VOLATILE;
enum class MODE { HISTORICAL,LIVE };
enum class STATUS { HOLD,READY,INVALID,STALE };
struct ANSWER {
 MODE mode{};S::ROW row{};TRUTH predicate{},event{},combined{};
 U tick{};bool observed=false;
 // Historical route identifies caller-owned snapshot and its sorted position.
 U snapshot{},revision{};unsigned sorted{},slot{};
 // Live route identifies a handle within the supplied memory instance only.
 V::HANDLE handle{};
};
constexpr TRUTH truth(R::RESULT r) noexcept {
 return r==R::RESULT::MATCH?TRUTH::TRUE_VALUE:
 r==R::RESULT::NO_MATCH?TRUTH::FALSE_VALUE:TRUTH::UNKNOWN;
}
// Historical symbols are caller-supplied, explicitly bound to the selected
// snapshot row by its address and provenance. No journal authenticity claim.
struct STREAM {
 U snapshot{},revision{};unsigned address{},person{},edge{},source{};
 const unsigned* symbols{};const U* ticks{};unsigned count{};bool known=false;
};
template<unsigned N> constexpr STATUS historical(const QUAERO::SNAPSHOT<N>& db,
 unsigned pos,const KERNEL& k,const R::MACHINE& m,const STREAM& stream,ANSWER& out,
 bool initial=true) noexcept {
 if(!ZODIARA::verify(k)||!R::valid(m))return STATUS::INVALID;
 QUAERO::HIT h{};if(!db.get(pos,h))return STATUS::INVALID;
 const auto& row=h.row;
 if(stream.snapshot!=db.id()||stream.revision!=db.revision()||
 stream.address!=row.core.address||stream.person!=row.core.person||
 stream.edge!=row.core.edge||stream.source!=row.core.source)return STATUS::INVALID;
 if(stream.count>4096||(!stream.known&&(stream.count||stream.symbols||stream.ticks))||
 (stream.count&&(!stream.symbols||!stream.ticks)))return STATUS::INVALID;
 for(unsigned i=0;i<stream.count;++i){
  if(stream.symbols[i]>=16||stream.ticks[i]<row.core.tick||
  (i&&stream.ticks[i]<=stream.ticks[i-1]))return STATUS::INVALID;
 }
 ANSWER a{};a.mode=MODE::HISTORICAL;a.row=row;a.snapshot=db.id();a.revision=db.revision();
 a.sorted=pos;a.slot=h.slot;a.predicate=ZODIARA::evaluate(k,row);
 a.event=stream.known?truth(R::recognize(m,stream.symbols,stream.count,initial)):TRUTH::UNKNOWN;
 a.observed=stream.known&&stream.count!=0;a.tick=a.observed?stream.ticks[stream.count-1]:0;
 a.combined=conjunction(a.predicate,a.event);out=a;return STATUS::READY;
}
template<unsigned N> constexpr STATUS live(const V::MEMORY<N>& memory,V::HANDLE handle,
 const KERNEL& k,ANSWER& out) noexcept {
 if(!ZODIARA::verify(k))return STATUS::INVALID;
 ANSWER a{};R::RESULT result=R::RESULT::HOLD;
 const auto status=memory.observe(handle,a.row,result,a.tick,a.observed);
 if(status==V::STATUS::STALE)return STATUS::STALE;
 if(status!=V::STATUS::READY)return STATUS::HOLD;
 a.mode=MODE::LIVE;a.handle=handle;a.predicate=ZODIARA::evaluate(k,a.row);
 a.event=truth(result);a.combined=conjunction(a.predicate,a.event);
 out=a;return STATUS::READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
