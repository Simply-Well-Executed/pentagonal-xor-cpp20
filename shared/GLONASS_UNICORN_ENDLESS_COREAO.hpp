// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_SHADERS.hpp"
namespace GLONASS::UNICORN::ENDLESS_COREAO {
namespace H=::GLONASS::UNICORN::HAODA;
namespace M=H::MEMORYGON;
using U=H::U;
enum class STATE {EMPTY,FLIGHT,CAUGHT};
struct TICKET {U sequence{},source{};M::TOKEN token{};H::ID id{};};
constexpr bool same(TICKET a,TICKET b) noexcept {
 return a.sequence==b.sequence&&a.source==b.source&&a.token.pool==b.token.pool&&
 a.token.slot==b.token.slot&&a.token.generation==b.token.generation&&H::same(a.id,b.id);
}
// Serialized coordinator. No OS concurrency or durability implied.
template<unsigned N> class RING {
 static_assert(N>=1&&N<=64);
 M::POOL<N> pool_;
 struct SLOT {TICKET t{};STATE state{};};
 SLOT s_[N]{};unsigned head_{},tail_{},used_{};U last_{};bool hold_{};
public:
 explicit constexpr RING(U pool) noexcept:pool_(pool){}
 RING(const RING&)=delete;RING& operator=(const RING&)=delete;
 constexpr unsigned pending() const noexcept{return used_;}
 constexpr bool dispatch(U sequence,U source,H::ID id,TICKET& out) noexcept {
  if(hold_||used_==N||!sequence||sequence<=last_||!source||!id.route||!id.revision)return false;
  M::TOKEN t{};if(!pool_.reserve(t))return false;
  TICKET x{sequence,source,t,id};s_[tail_]={x,STATE::FLIGHT};
  tail_=(tail_+1)%N;++used_;last_=sequence;out=x;return true;
 }
 constexpr bool catch_page(TICKET t,const H::PAGE& p,const H::PAGE& expected) noexcept {
  if(hold_||!H::equal(p,expected))return false;
  for(unsigned i=0;i<used_;++i){auto& s=s_[(head_+i)%N];
   if(s.state==STATE::FLIGHT&&same(s.t,t)){
    if(!pool_.publish(t.token,t.id,p)){hold_=true;return false;}
    s.state=STATE::CAUGHT;return true;
   }
  }return false;
 }
 constexpr bool front(TICKET& out) const noexcept {
  if(hold_||!used_||s_[head_].state!=STATE::CAUGHT)return false;
  out=s_[head_].t;return true;
 }
 // Single synchronous consumer copy, then recycle. No escaping page pointer.
 constexpr bool consume(TICKET t,H::PAGE& out) noexcept {
  TICKET f{};if(!front(f)||!same(f,t))return false;
  M::LEASE l{};H::PAGE p{};
  if(!pool_.acquire(t.token,0,l)||!pool_.read(l,t.id,p)||
     !pool_.release(l)||!pool_.retire(t.token)||!pool_.recycle(t.token)){
   hold_=true;return false;
  }
  s_[head_]={};head_=(head_+1)%N;--used_;out=p;return true;
 }
};
constexpr bool regression() noexcept {
 RING<2> r(1);TICKET a{},b{},c{};H::PAGE x{},y{},o{};x.word[0]=3;y.word[0]=7;
 if(!r.dispatch(1,1,{1,1},a)||!r.dispatch(2,1,{1,2},b)||r.dispatch(3,1,{1,3},c)||
 !r.catch_page(b,y,y)||r.consume(b,o)||r.catch_page(a,x,y)||!r.catch_page(a,x,x)||
 r.catch_page(a,x,x)||!r.consume(a,o)||!H::equal(o,x)||!r.dispatch(3,1,{1,3},c)||
 r.catch_page(a,x,x)||!r.consume(b,o)||!H::equal(o,y))return false;
 return r.catch_page(c,x,x)&&r.consume(c,o)&&r.pending()==0;
}
static_assert(regression());
inline constexpr bool RELEASE_HOLD=true;
}
