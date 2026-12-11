// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_OCTOBER11_LADDERDI_R02.hpp"
namespace GLONASS::OCTOBER11_LADDERDI_R03 {
namespace H=::GLONASS::OCTOBER11_LADDERDI;
using H::ROUTE;using H::STATUS;using H::RUNGS;using H::U;
inline constexpr char32_t SYMBOL=::GLONASS::LINKING_TWIST::SYMBOL;
inline constexpr unsigned REVISION=3;
// Candidate logical crossing: move each adjacent pair's two bit positions.
// Physical conductor identity and polarity are not changed by this model.
constexpr unsigned crossing(unsigned v,unsigned turns) noexcept {
 return turns%2?((v&0xAAu)>>1)|((v&0x55u)<<1):v;
}
struct RUNG { H::RUNG evidence{}; unsigned crossed{}; };
struct TRACE { ROUTE route{}; RUNG rung[RUNGS]{}; unsigned terminal{},completed{}; };
constexpr STATUS step(unsigned word,unsigned i,const ROUTE& route,RUNG& out) noexcept {
 H::RUNG r{};auto s=H::step(word,i,route,r);if(s!=STATUS::EXACT)return s;
 // Retain VE, GE and LINKING custody; R02 rotation is historical evidence only.
 out={r,crossing(r.ge.branch[0].word|r.ge.branch[1].word,route.turns[i])};
 return STATUS::EXACT;
}
constexpr STATUS begin(const ROUTE& route,TRACE& out) noexcept {
 if(!H::valid(route))return STATUS::INVALID;
 TRACE t{};t.route=route;t.terminal=::GLONASS::OCTOBER11::BOOKMARK;out=t;return STATUS::EXACT;
}
constexpr STATUS verify(const TRACE& t,const ROUTE& route) noexcept {
 if(!H::valid(route)||t.completed>RUNGS)return STATUS::INVALID;
 if(!H::same(t.route,route))return STATUS::CONTRADICTED;
 unsigned v=::GLONASS::OCTOBER11::BOOKMARK;
 for(unsigned i=0;i<t.completed;++i){
  const auto& a=t.rung[i];if(!a.evidence.present)return STATUS::HOLD;
  RUNG e{};if(step(v,i,route,e)!=STATUS::EXACT)return STATUS::INVALID;
  const auto& r=a.evidence;const auto& q=e.evidence;H::L::PAIR p{};
  if(r.layer!=q.layer||r.input!=q.input||r.output!=q.output||r.route!=q.route||
   !H::same(r.ve,q.ve)||!H::same(r.ge,q.ge)||!H::same(r.twisted,q.twisted)||
   H::L::recover(r.linking,{1,2},q.linking.route,p)!=H::L::STATUS::EXACT||
   a.crossed!=e.crossed)return STATUS::CONTRADICTED;
  v=a.crossed;
 }
 for(unsigned i=t.completed;i<RUNGS;++i)if(t.rung[i].evidence.present)return STATUS::CONTRADICTED;
 return t.terminal==v?STATUS::EXACT:STATUS::CONTRADICTED;
}
constexpr STATUS advance(TRACE& t,const ROUTE& route) noexcept {
 auto s=verify(t,route);if(s!=STATUS::EXACT)return s;
 if(t.completed==RUNGS)return STATUS::HOLD;
 RUNG r{};s=step(t.terminal,t.completed,route,r);if(s!=STATUS::EXACT)return s;
 t.rung[t.completed++]=r;t.terminal=r.crossed;return STATUS::EXACT;
}
constexpr STATUS recover(const TRACE& t,const ROUTE& route,unsigned& out) noexcept {
 auto s=verify(t,route);if(s!=STATUS::EXACT)return s;
 if(t.completed!=RUNGS)return STATUS::HOLD;
 unsigned v=t.terminal;
 for(unsigned i=RUNGS;i>0;--i){
  v=crossing(v,route.turns[i-1]);
  if(v!=t.rung[i-1].evidence.input)return STATUS::CONTRADICTED;
 }
 if(v!=::GLONASS::OCTOBER11::BOOKMARK)return STATUS::CONTRADICTED;
 out=v;return STATUS::EXACT;
}
constexpr STATUS execute(const ROUTE& route,TRACE& out) noexcept {
 TRACE t{};auto s=begin(route,t);if(s!=STATUS::EXACT)return s;
 for(unsigned i=0;i<RUNGS;++i){s=advance(t,route);if(s!=STATUS::EXACT)return s;}
 unsigned recovered=0;s=recover(t,route,recovered);if(s==STATUS::EXACT)out=t;return s;
}
constexpr bool fixtures() noexcept {
 if(SYMBOL!=U'\u0142')return false;
 for(unsigned v=0;v<256;++v)if(crossing(crossing(v,1),1)!=v||crossing(v,2)!=v)return false;
 ROUTE r{1,3,{1,2,3,4,5,6,7},{1,1,1,1,1,1,1}};
 TRACE t{};unsigned v=0;
 if(execute(r,t)!=STATUS::EXACT||recover(t,r,v)!=STATUS::EXACT||v!=190||t.terminal!=125)return false;
 t.rung[0].crossed^=1;return recover(t,r,v)==STATUS::CONTRADICTED;
}
static_assert(fixtures());
}
