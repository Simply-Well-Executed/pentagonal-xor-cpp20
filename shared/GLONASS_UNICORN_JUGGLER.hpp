// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_QUARTERBACK.hpp"
namespace GLONASS::UNICORN::JUGGLER {
namespace Q=QUARTERBACK;namespace E=Q::E;namespace H=Q::H;
template<unsigned N> class FLIGHT {
 E::RING<N> ring_;Q::WORK jobs_[N]{};unsigned head_{},tail_{},used_{};
public:
 explicit constexpr FLIGHT(U id) noexcept:ring_(id){}
 FLIGHT(const FLIGHT&)=delete;FLIGHT& operator=(const FLIGHT&)=delete;
 bool submit(U seq,U route,const SHADERS::JOB& j,Q::WORK& out) noexcept {
  if(used_==N)return false;
  Q::WORK w{};if(!Q::throw_work(ring_,seq,route,j,w))return false;
  jobs_[tail_]=w;tail_=(tail_+1)%N;++used_;out=w;return true;
 }
 bool complete(const Q::COMPLETION& c) noexcept {
  for(unsigned i=0;i<used_;++i){const auto& w=jobs_[(head_+i)%N];
   if(E::same(w.ticket,c.work.ticket))return Q::catch_work(ring_,w,c);
  }return false;
 }
 // BUMPMAPPING keeps the canonical job and FIFO position intact.
 bool bump(E::TICKET t,U reason,U evidence,E::BUMP& receipt) noexcept {
  return ring_.bump(t,reason,evidence,receipt);
 }
 bool retry(const E::BUMP& b,Q::WORK& out) noexcept {
  for(unsigned i=0;i<used_;++i){auto& w=jobs_[(head_+i)%N];
   if(E::same(w.ticket,b.ticket)){
    E::TICKET next{};if(!ring_.retry(b,next))return false;
    w.ticket=next;out=w;return true;
   }
  }return false;
 }
 bool discard(const E::BUMP& b) noexcept {
  if(!used_||!E::same(jobs_[head_].ticket,b.ticket)||!ring_.discard(b))return false;
  jobs_[head_]={};head_=(head_+1)%N;--used_;return true;
 }
 bool drain(E::TICKET& t,H::PAGE& p) noexcept {
  if(!used_||!ring_.consume(jobs_[head_].ticket,p))return false;
  t=jobs_[head_].ticket;jobs_[head_]={};head_=(head_+1)%N;--used_;return true;
 }
 constexpr unsigned pending() const noexcept{return used_;}
};
inline bool regression() noexcept {
 FLIGHT<2> f(1);SHADERS::JOB j{{{0,0,10,10,2,1,2},{1,2,3,255},{},1},-32,-32};
 Q::WORK a{},b{},c{};Q::COMPLETION x{},y{};E::TICKET t{};H::PAGE p{};
 if(!f.submit(1,1,j,a)||!f.submit(2,2,j,b)||f.submit(3,3,j,c)||
 !Q::execute(a,x)||!Q::execute(b,y)||!f.complete(y)||f.drain(t,p))return false;
 auto wrong=x;wrong.page.word[0]^=1;
 return !f.complete(wrong)&&f.complete(x)&&!f.complete(x)&&f.drain(t,p)&&
 t.sequence==1&&H::equal(p,x.page)&&f.drain(t,p)&&t.sequence==2&&f.pending()==0;
}
inline constexpr bool RELEASE_HOLD=true;
}
