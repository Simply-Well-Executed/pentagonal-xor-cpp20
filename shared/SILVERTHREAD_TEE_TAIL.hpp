// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_02.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_TEE_TAIL {
using U = unsigned long long;
enum class STATUS { UNVERIFIED, OBSERVED, CORROBORATED, VERIFIED, STALE, CONTRADICTED };
enum class EDGE { START, CONTINUE, ROTATE };
struct RECORD {
 U source, lineage, custody, generation, sequence, offset, size;
 EDGE edge;
 unsigned char bytes[64];
};
// Bounded synthetic reference; no collection, cryptographic or storage backend.
constexpr bool admissible(const RECORD& r) noexcept {
 return r.source && r.lineage && r.custody && r.generation &&
        r.size && r.size <= 64 && r.offset <= ~U{0}-r.size;
}
constexpr bool same(const RECORD& a,const RECORD& b) noexcept {
 if(!admissible(a)||!admissible(b)||a.source!=b.source||
    a.lineage!=b.lineage||a.generation!=b.generation||
    a.sequence!=b.sequence||a.offset!=b.offset||a.size!=b.size||
    a.edge!=b.edge)return false;
 for(U i=0;i<a.size;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
constexpr bool follows(const RECORD& a,const RECORD& b) noexcept {
 if(!admissible(a)||!admissible(b)||a.source!=b.source||
    a.lineage!=b.lineage||a.custody!=b.custody||
    a.sequence==~U{0}||b.sequence!=a.sequence+1)return false;
 if(b.edge==EDGE::CONTINUE)
  return b.generation==a.generation&&b.offset==a.offset+a.size;
 if(b.edge==EDGE::ROTATE)
  return a.generation!=~U{0}&&b.generation==a.generation+1&&b.offset==0;
 return false;
}
template<unsigned N> constexpr bool continuous(const RECORD (&r)[N]) noexcept {
 if(!admissible(r[0])||r[0].edge!=EDGE::START||r[0].offset!=0||r[0].sequence!=0)return false;
 for(unsigned i=1;i<N;++i)if(!follows(r[i-1],r[i]))return false;
 return true;
}
// Distinct custody labels are not proof of independent administration.
// VERIFIED is bounded byte/coordinate reconciliation, never source authenticity.
template<unsigned N> constexpr STATUS reconcile(const RECORD (&a)[N],
 const RECORD (&b)[N],bool fresh) noexcept {
 if(!continuous(a)||!continuous(b))return STATUS::CONTRADICTED;
 for(unsigned i=0;i<N;++i)if(!same(a[i],b[i]))return STATUS::CONTRADICTED;
 if(!fresh)return STATUS::STALE;
 if(a[0].custody==b[0].custody)return STATUS::OBSERVED;
 return STATUS::VERIFIED;
}
constexpr bool fixtures() noexcept {
 RECORD a[]{ {1,1,1,1,0,0,1,EDGE::START,{65}},
             {1,1,1,1,1,1,1,EDGE::CONTINUE,{66}},
             {1,1,1,2,2,0,1,EDGE::ROTATE,{67}} };
 RECORD b[]{a[0],a[1],a[2]};
 if(reconcile(a,b,true)!=STATUS::OBSERVED)return false;
 for(auto& r:b)r.custody=2;
 if(reconcile(a,b,true)!=STATUS::VERIFIED||
    reconcile(a,b,false)!=STATUS::STALE)return false;
 b[1].bytes[0]=0;
 if(reconcile(a,b,true)!=STATUS::CONTRADICTED)return false;
 b[1]=a[1];b[1].custody=2;b[1].offset=2;
 if(continuous(b))return false;
 b[1].offset=1;b[2].sequence=3;
 if(continuous(b))return false;
 b[2].sequence=2;b[2].generation=1;
 if(continuous(b))return false;
 b[2].generation=2;b[2].size=65;
 return !continuous(b);
}
static_assert(fixtures());
}
