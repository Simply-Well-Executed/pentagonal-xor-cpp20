// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HYBRIDIZER_SHORTCODE.hpp"
#include "GLONASS_UNICORN_PENTIBIT_MEMORYBUS.hpp"
namespace GLONASS::UNICORN::HYBRIDIZER::MINZ {
namespace H=HAODA;
namespace P=PENTIBIT;
namespace S=SHORTCODE;
// Immutable snapshot identity. Reverse means reconstruct the earlier
// revision using the same XOR, never reverse the byte order of a scalar.
struct QUERY {
 S::REQUEST request{};
 H::ID base{},next{};
 unsigned word{};
 bool reverse{};
};
constexpr bool valid(const QUERY& q) noexcept {
 return S::valid_request(q.request)&&q.request.op==S::OP::PENTIBIT&&
 H::valid(q.base,q.next)&&q.word<H::WORDS;
}
constexpr bool same(const QUERY& a,const QUERY& b) noexcept {
 return a.request.op==b.request.op&&a.request.bus==b.request.bus&&
 a.request.partition==b.request.partition&&a.request.sequence==b.request.sequence&&
 a.request.generation==b.request.generation&&H::same(a.base,b.base)&&
 H::same(a.next,b.next)&&a.word==b.word&&a.reverse==b.reverse;
}
struct PAIR {U previous{},current{};};
struct RESPONSE {QUERY query{};PAIR pair{};};
struct LOCAL_SCALAR {H::ID id{};unsigned word{};U value{};};
struct RESULT {QUERY query{};H::ID id{};U value{};};
// The source group is retained independently of the retrieval response.
// At group start the implicit previous parity is zero.
constexpr bool witness(const QUERY& q,const P::GROUP& g,RESPONSE& out) noexcept {
 if(!valid(q)||!P::canonical(g,q.word/P::WIDTH))return false;
 unsigned j=q.word%P::WIDTH;
 out={q,{j?g.parity[j-1]:0,g.parity[j]}};return true;
}
// Exactly 16 bytes of parity payload; query identity is a separate
// envelope and must be bound by the transport. No authentication here.
struct WIRE {unsigned char data[16]{};};
constexpr WIRE serialize(PAIR p) noexcept {
 WIRE w{};
 for(unsigned i=0;i<8;++i){
  w.data[i]=static_cast<unsigned char>(p.previous>>(8*i));
  w.data[8+i]=static_cast<unsigned char>(p.current>>(8*i));
 }
 return w;
}
constexpr bool deserialize(const unsigned char* data,unsigned length,PAIR& out) noexcept {
 if(!data||length!=16)return false;
 PAIR p{};
 for(unsigned i=0;i<8;++i){
  p.previous|=U(data[i])<<(8*i);p.current|=U(data[8+i])<<(8*i);
 }
 out=p;return true;
}
// UNIFIED PING: scalar endpoint. The caller must retain authenticated
// snapshot custody, independent expected response and trusted baseline.
// No central page buffer, physical I/O, concurrency or publication here.
constexpr bool retrieve(const QUERY& q,const LOCAL_SCALAR& baseline,
 const RESPONSE& received,const RESPONSE& independent,const CUSTODY& custody,
 PATH path,unsigned width,RESULT& out) noexcept {
 if(!valid(q)||!S::valid_width(width)||q.request.bus>=width||
 !same(q,received.query)||!same(q,independent.query)||
 !H::same(baseline.id,q.reverse?q.next:q.base)||baseline.word!=q.word||
 received.pair.previous!=independent.pair.previous||
 received.pair.current!=independent.pair.current||
 (q.word%P::WIDTH==0&&received.pair.previous!=0))return false;
 TICKET t{};
 if(!custody.issue(q.request.partition,path,t)||t.generation!=q.request.generation)return false;
 out={q,q.reverse?q.base:q.next,baseline.value^received.pair.previous^received.pair.current};
 return true;
}
inline bool regression() noexcept {
 H::PAGE a{},b{};a.word[0]=7;a.word[511]=21;b=a;
 b.word[0]=3;b.word[4]=9;b.word[511]=99;
 CUSTODY c;
 QUERY q{{S::OP::PENTIBIT,7,1,1,1},{9,1},{9,2},0,false};
 RESULT result{};
 // Compare every scalar with independently available target, including
 // the final two-word group and all unchanged words.
 for(unsigned i=0;i<H::WORDS;++i){
  q.word=i;q.reverse=false;q.request.sequence=i+1;
  P::GROUP g{};RESPONSE expected{},received{};
  if(!P::deflate(a,b,i/P::WIDTH,g)||!witness(q,g,expected))return false;
  auto wire=serialize(expected.pair);received.query=q;
  if(!deserialize(wire.data,16,received.pair)||
     !retrieve(q,{q.base,i,a.word[i]},received,expected,c,PATH::SOUTH,8,result)||
     result.value!=b.word[i]||!H::same(result.id,q.next))return false;
  auto bad=received;bad.pair.current^=1;
  if(retrieve(q,{q.base,i,a.word[i]},bad,expected,c,PATH::SOUTH,8,result)||
     result.value!=b.word[i]||deserialize(wire.data,15,bad.pair))return false;
  q.reverse=true;expected.query=q;received.query=q;
  if(!retrieve(q,{q.next,i,b.word[i]},received,expected,c,PATH::SOUTH,8,result)||
     result.value!=a.word[i]||!H::same(result.id,q.base))return false;
  if(retrieve(q,{q.base,i,b.word[i]},received,expected,c,PATH::SOUTH,8,result))return false;
 }
 RESPONSE e{};P::GROUP g{};
 if(!P::deflate(a,b,q.word/P::WIDTH,g)||!witness(q,g,e))return false;
 auto wrong=e;wrong.query.request.sequence++;
 if(retrieve(q,{q.next,q.word,b.word[q.word]},wrong,e,c,PATH::SOUTH,8,result))return false;
 if(!c.transfer({1,PATH::SOUTH,PATH::NORTH,1,true,true})||
 retrieve(q,{q.next,q.word,b.word[q.word]},e,e,c,PATH::SOUTH,8,result))return false;
 q.word=H::WORDS;return !witness(q,g,e);
}
inline constexpr bool NATIVE_QUALIFIED=false,REMOTE_QUALIFIED=false,RELEASE_HOLD=true;
}
