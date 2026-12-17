// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_MPEGf.hpp"
namespace GLONASS::CONCERTO::QUERY {
namespace F=MPEGf;
namespace I=F::I;
namespace X=TEMPORAL;
namespace S=WIRE_STREAM;
namespace W=S::W;
namespace H=S::H;
using STATUS=X::STATUS;
// Read-only lookup; absence is distinct from unavailable evidence.
enum class MATCH { ABSENT,FOUND };
struct RESULT {MATCH match{};I::ENTRY entry{};};
constexpr STATUS lookup(const I::R::TOPOLOGY<I::O::COUNT>& topology,
 const I::O::BINDING(&areas)[I::O::COUNT],const I::ENTRY* index,U count,
 const H::Digest* anchor,U pr,U lot,RESULT& out) noexcept {
 unsigned partition=0;
 if(!I::O::L::lookup(pr,lot,partition))return STATUS::REJECTED;
 I::REPORT r{};const auto s=I::verify(topology,areas,index,count,anchor,r);
 if(s!=STATUS::EXACT)return s;
 RESULT v{};U lo=0,hi=count;
 while(lo<hi){const U mid=lo+(hi-lo)/2;
  if(index[mid].partition<partition)lo=mid+1;else hi=mid;}
 if(lo<count&&index[lo].partition==partition)v={MATCH::FOUND,index[lo]};
 out=v;return STATUS::EXACT;
}
// Chronological order is scoped by basis and role. Stable ties preserve
// original route order; no reordering of canonical SESSION storage.
struct ROW {W::LINK link{};X::RECORD record{};U source_slot{};};
template<unsigned N>constexpr STATUS order(const S::SESSION& session,
 const X::BASIS& basis,X::ROLE role,ROW(&out)[N],U& found) noexcept {
 static_assert(N>=1&&N<=W::K::MAX);
 if(!X::valid(basis)||U(role)<1||U(role)>4)return STATUS::REJECTED;
 S::VIEW v{};const auto s=S::inspect(session,v);if(s!=STATUS::EXACT)return s;
 if(session.count>N)return STATUS::HOLD;
 ROW scratch[N]{};U n=0,offset=0;
 for(U i=0;i<session.count;++i){
  const auto& e=session.entries[i];
  const auto* bytes=session.stream.bytes+offset+(e.kind==S::K::KIND::TEMPORAL?0:32);
  H::Digest seal{};X::RECORD r{};
  if(!W::B::digest(bytes,W::SIZE,seal)||
   W::decode(bytes,W::SIZE,e.link,&seal,r)!=STATUS::EXACT)return STATUS::REJECTED;
  if(r.present&&X::same(r.basis,basis)&&r.identity.role==role){
   ROW row{e.link,r,i};U j=n;
   while(j){int cmp=0;
    if(X::compare(row.record,scratch[j-1].record,cmp)!=STATUS::EXACT)return STATUS::REJECTED;
    if(cmp>=0)break;
    scratch[j]=scratch[j-1];--j;
   }
   scratch[j]=row;++n;
  }
  offset+=e.bytes;
 }
 for(U i=0;i<n;++i)out[i]=scratch[i];
 found=n;return STATUS::EXACT;
}
// Migration is a new root proposal, not in-place editing. A v1 migration
// preserves every descriptor and route exactly; schema changes require a
// separately specified migration protocol. Independent old anchor required.
struct MIGRATION {F::R::ROOT before{},after{};U entries{};};
constexpr STATUS migrate(const I::R::TOPOLOGY<I::O::COUNT>& topology,
 const I::O::BINDING(&areas)[I::O::COUNT],const I::ENTRY* index,U count,
 const H::Digest* anchor,U revision,MIGRATION& out) noexcept {
 if(!revision||revision==~U(0))return STATUS::REJECTED;
 I::REPORT r{};const auto s=I::verify(topology,areas,index,count,anchor,r);
 if(s!=STATUS::EXACT)return s;
 out={{revision,r.seal},{revision+1,r.seal},count};return STATUS::EXACT;
}
inline constexpr bool DURABLE=false,DOMAIN_VALIDATED=false,RELEASE_HOLD=true;
}
