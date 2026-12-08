// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_04_REVISION_02.hpp"
#include "SILVERTHREAD_03.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_04::REVISION_03 {
namespace R=REVISION_02;
namespace J=JEWLIESTLONSTAR::SILVERTHREAD_03;
struct RECEIPT { R::TICKET ticket; U fabric,source,destination,datum,revision,frame; };
template<unsigned N> class FABRIC {
 R::FABRIC<N> queue;
 U identity,source;
public:
 constexpr FABRIC(U id,U epoch,U s) noexcept:queue(epoch,s),identity(id),source(s){}
 FABRIC(const FABRIC&)=delete;
 FABRIC& operator=(const FABRIC&)=delete;
 constexpr U OCCUPANCY() const noexcept{return queue.OCCUPANCY();}
 constexpr STATE FORWARD(FRAME f,const J::JEWEL& j,const PORT (&p)[N],unsigned count) noexcept {
  if(!identity||f.source!=j.source||f.datum!=j.datum||f.revision!=j.revision||
     j.value<-1000000LL||j.value>1000000LL)return STATE::HOLD;
  return queue.FORWARD(f,p,count);
 }
 constexpr RECEIPT PEEK() const noexcept {
  auto c=queue.PEEK();if(!c)return {};
  const auto& f=c->delivery.frame;
  return {c->ticket,identity,f.source,c->delivery.destination,f.datum,f.revision,f.sequence};
 }
 constexpr STATE COMPLETE(RECEIPT r) noexcept {
  if(!identity||r.fabric!=identity||r.source!=source)return STATE::HOLD;
  return queue.COMPLETE(r.ticket,r.destination,r.datum,r.revision,r.frame);
 }
};
constexpr bool fixtures() noexcept {
 FABRIC<2> a{1,7,3},b{2,7,3};
 constexpr PORT p[]={{1,1,true},{2,1,true}};
 FRAME f{9,3,1,1,0,MODE::UNROUTED,DISTRIBUTION::MULTICAST};
 J::JEWEL j{3,9,1,4};
 if(a.FORWARD(f,j,p,2)!=STATE::READY||b.FORWARD(f,j,p,2)!=STATE::READY)return false;
 auto r=a.PEEK();if(b.COMPLETE(r)!=STATE::HOLD||a.OCCUPANCY()!=2)return false;
 if(a.COMPLETE(r)!=STATE::COMPLETE||a.COMPLETE(r)!=STATE::HOLD)return false;
 auto wrong=j;wrong.revision=2;f.sequence=1;
 return a.FORWARD(f,wrong,p,1)==STATE::HOLD&&a.OCCUPANCY()==1;
}
static_assert(fixtures());
}
// Identity/revision matching only, not payload transport or authenticated receipt.
// Caller allocates distinct fabric identities and epochs; no durable uniqueness claim.
