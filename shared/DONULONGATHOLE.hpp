// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_TEE_TAIL.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::DONULONGATHOLE {
namespace T = JEWLIESTLONSTAR::SILVERTHREAD_TEE_TAIL;
using U = T::U;
enum class RESULT { UNVERIFIED, CONTRADICTED, STALE, BOUNDED_MATCH };
struct CHECKPOINT {
 T::RECORD terminal;
 U count, observer;
 bool present;
};
struct BOND { bool payload, continuity, checkpoint; RESULT result; };
// Exact comparison of supplied records only. No authenticity or durable
// storage claim. Checkpoint observer labels do not prove independence.
template<unsigned N> constexpr BOND FUSION_BOND(
 const T::RECORD (&source)[N], const T::RECORD (&mirror)[N],
 const CHECKPOINT& c, bool fresh) noexcept {
 bool payload=true;
 for(unsigned i=0;i<N;++i)payload=payload&&T::same(source[i],mirror[i]);
 const bool continuity=T::continuous(source)&&T::continuous(mirror);
 const bool checkpoint=c.present&&c.count==N&&
   T::same(source[N-1],c.terminal);
 BOND b{payload,continuity,checkpoint,RESULT::UNVERIFIED};
 if(!payload||!continuity||(c.present&&!checkpoint))
  b.result=RESULT::CONTRADICTED;
 else if(!c.present||!c.observer||source[0].custody==mirror[0].custody||
         c.observer==source[0].custody||c.observer==mirror[0].custody||
         c.terminal.custody!=c.observer)
  b.result=RESULT::UNVERIFIED;
 else if(!fresh)b.result=RESULT::STALE;
 else b.result=RESULT::BOUNDED_MATCH;
 return b;
}
constexpr bool fixtures() noexcept {
 T::RECORD a[]{ {1,1,1,1,0,0,1,T::EDGE::START,{65}},
                {1,1,1,1,1,1,1,T::EDGE::CONTINUE,{66}} };
 T::RECORD b[]{a[0],a[1]};
 for(auto& r:b)r.custody=2;
 CHECKPOINT c{a[1],2,3,true}; c.terminal.custody=3;
 if(FUSION_BOND(a,b,c,true).result!=RESULT::BOUNDED_MATCH)return false;
 if(FUSION_BOND(a,b,c,false).result!=RESULT::STALE)return false;
 c.present=false;
 if(FUSION_BOND(a,b,c,true).result!=RESULT::UNVERIFIED)return false;
 c.present=true;c.count=1;
 if(FUSION_BOND(a,b,c,true).result!=RESULT::CONTRADICTED)return false;
 c.count=2;c.observer=2;c.terminal.custody=2;
 if(FUSION_BOND(a,b,c,true).result!=RESULT::UNVERIFIED)return false;
 c.observer=3;c.terminal.custody=3;
 c.terminal.bytes[0]=0;
 if(FUSION_BOND(a,b,c,true).result!=RESULT::CONTRADICTED)return false;
 c.terminal=a[1];c.terminal.custody=3;
 b[0].bytes[0]=0;
 if(FUSION_BOND(a,b,c,true).payload)return false;
 b[0]=a[0];b[0].custody=2;
 a[1].offset=2;b[1].offset=2;
 return !FUSION_BOND(a,b,c,true).continuity;
}
static_assert(fixtures());
}
