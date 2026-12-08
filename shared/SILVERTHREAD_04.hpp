// SPDX-License-Identifier: 0BSD
#pragma once
namespace JEWLIESTLONSTAR::SILVERTHREAD_04 {
using U=unsigned long long;
enum class MODE { UNROUTED, ROUTED };
enum class DISTRIBUTION { UNICAST, MULTICAST };
struct FRAME { U datum,source,domain,revision,sequence; MODE mode; DISTRIBUTION distribution; };
struct PORT { U id,domain; bool ready; };
struct DELIVERY { FRAME frame; U destination; };
enum class STATE { HOLD, READY, COMPLETE };
template<unsigned N> class FABRIC {
 static_assert(N>0&&N<=100);
 DELIVERY ring[N]{};
 U head=0,tail=0;
public:
 constexpr U OCCUPANCY() const noexcept {return head-tail;}
 constexpr STATE FORWARD(FRAME f,const PORT (&ports)[N],unsigned count) noexcept {
  if(!f.datum||!f.source||!f.domain||!f.revision||!count||count>N||
     f.sequence!=head||count>N-OCCUPANCY()||head>~0ULL-count)return STATE::HOLD;
  if(f.mode!=MODE::UNROUTED&&f.mode!=MODE::ROUTED)return STATE::HOLD;
  if(f.distribution!=DISTRIBUTION::UNICAST&&f.distribution!=DISTRIBUTION::MULTICAST)return STATE::HOLD;
  if(f.distribution==DISTRIBUTION::UNICAST&&count!=1)return STATE::HOLD;
  for(unsigned i=0;i<count;++i){
   if(!ports[i].id||!ports[i].domain||!ports[i].ready||
      (f.mode==MODE::UNROUTED&&ports[i].domain!=f.domain))return STATE::HOLD;
   for(unsigned j=0;j<i;++j)if(ports[j].id==ports[i].id)return STATE::HOLD;
  }
  // Serial fanout; copies retain the original datum and frame sequence.
  for(unsigned i=0;i<count;++i){ring[head%N]={f,ports[i].id};++head;}
  return STATE::READY;
 }
 constexpr const DELIVERY* PEEK() const noexcept {
  return head==tail?nullptr:&ring[tail%N];
 }
 constexpr STATE COMPLETE(U ticket,U destination,U datum,U revision) noexcept {
  const auto* p=PEEK();
  if(!p||ticket!=tail||p->destination!=destination||
     p->frame.datum!=datum||p->frame.revision!=revision)return STATE::HOLD;
  ++tail;return STATE::COMPLETE;
 }
};
constexpr bool fixtures() noexcept {
 FABRIC<3> f;
 constexpr PORT p[]={{1,1,true},{2,1,true},{3,2,true}};
 FRAME a{9,7,1,1,0,MODE::UNROUTED,DISTRIBUTION::MULTICAST};
 if(f.FORWARD(a,p,3)!=STATE::HOLD||f.OCCUPANCY())return false;
 if(f.FORWARD(a,p,2)!=STATE::READY||f.OCCUPANCY()!=2)return false;
 if(f.COMPLETE(1,2,9,1)!=STATE::HOLD)return false;
 if(f.COMPLETE(0,1,9,1)!=STATE::COMPLETE)return false;
 a.sequence=2;a.mode=MODE::ROUTED;
 if(f.FORWARD(a,p,3)!=STATE::HOLD)return false;
 if(f.COMPLETE(1,2,9,1)!=STATE::COMPLETE)return false;
 if(f.FORWARD(a,p,3)!=STATE::READY)return false;
 return f.PEEK()->frame.datum==9&&f.OCCUPANCY()==3;
}
static_assert(fixtures());
}
// Logical bounded queue only: routed mode permits cross-domain delivery,
// not a route lookup or authorization. No DMA, driver, durable commit or
// empirical sample counting. Completion is caller-supplied, not authenticated.
