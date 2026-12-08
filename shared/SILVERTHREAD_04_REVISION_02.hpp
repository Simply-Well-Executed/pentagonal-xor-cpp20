// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_04.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_04::REVISION_02 {
struct TICKET { U epoch,sequence,slot; };
struct CELL { DELIVERY delivery; TICKET ticket; };
template<unsigned N> class FABRIC {
 static_assert(N>0&&N<=100);
 CELL memory[N]{};
 U epoch,source,frame_next=0,head=0,tail=0;
public:
 constexpr FABRIC(U e,U s) noexcept:epoch(e),source(s){}
 constexpr U OCCUPANCY() const noexcept{return head-tail;}
 constexpr U NEXT_FRAME() const noexcept{return frame_next;}
 constexpr STATE FORWARD(FRAME f,const PORT (&p)[N],unsigned count) noexcept {
  if(!epoch||!source||f.source!=source||!f.datum||!f.domain||!f.revision||
     f.sequence!=frame_next||frame_next==~0ULL||!count||count>N||
     count>N-OCCUPANCY()||head>~0ULL-count)return STATE::HOLD;
  if(f.mode!=MODE::UNROUTED&&f.mode!=MODE::ROUTED)return STATE::HOLD;
  if(f.distribution!=DISTRIBUTION::UNICAST&&f.distribution!=DISTRIBUTION::MULTICAST)return STATE::HOLD;
  if(f.distribution==DISTRIBUTION::UNICAST&&count!=1)return STATE::HOLD;
  for(unsigned i=0;i<count;++i){
   if(!p[i].id||!p[i].domain||!p[i].ready||
      (f.mode==MODE::UNROUTED&&p[i].domain!=f.domain))return STATE::HOLD;
   for(unsigned j=0;j<i;++j)if(p[i].id==p[j].id)return STATE::HOLD;
  }
  for(unsigned i=0;i<count;++i){
   memory[head%N]={{f,p[i].id},{epoch,head,head%N}};++head;
  }
  ++frame_next;return STATE::READY;
 }
 constexpr const CELL* PEEK() const noexcept{return head==tail?nullptr:&memory[tail%N];}
 constexpr STATE COMPLETE(TICKET t,U destination,U datum,U revision,U frame_sequence) noexcept {
  const auto* c=PEEK();
  if(!c||t.epoch!=epoch||t.sequence!=tail||t.slot!=tail%N||
     c->delivery.destination!=destination||c->delivery.frame.datum!=datum||
     c->delivery.frame.revision!=revision||c->delivery.frame.sequence!=frame_sequence)return STATE::HOLD;
  ++tail;return STATE::COMPLETE;
 }
};
constexpr bool fixtures() noexcept {
 FABRIC<3> f{7,1};constexpr PORT p[]={{1,1,true},{2,1,true},{3,1,true}};
 FRAME a{9,1,1,1,0,MODE::UNROUTED,DISTRIBUTION::MULTICAST};
 if(f.FORWARD(a,p,3)!=STATE::READY||f.NEXT_FRAME()!=1)return false;
 a.sequence=1;if(f.FORWARD(a,p,1)!=STATE::HOLD||f.NEXT_FRAME()!=1)return false;
 if(f.COMPLETE({6,0,0},1,9,1,0)!=STATE::HOLD)return false;
 if(f.COMPLETE({7,0,0},1,9,1,0)!=STATE::COMPLETE)return false;
 if(f.FORWARD(a,p,1)!=STATE::READY||f.NEXT_FRAME()!=2)return false;
 if(f.COMPLETE({7,1,1},2,9,1,0)!=STATE::COMPLETE)return false;
 if(f.COMPLETE({7,2,2},3,9,1,0)!=STATE::COMPLETE)return false;
 if(f.COMPLETE({7,0,0},1,9,1,0)!=STATE::HOLD)return false;
 return f.COMPLETE({7,3,0},1,9,1,1)==STATE::COMPLETE;
}
static_assert(fixtures());
}
// Caller must allocate unique epochs across instances/restarts. Logical
// descriptor storage only, not authenticated receipts, DMA or actual routing.
