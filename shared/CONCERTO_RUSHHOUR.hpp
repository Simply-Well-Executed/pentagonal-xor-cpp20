// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TORNRADAM.hpp"
#include "RUSHHOUR.hpp"
namespace GLONASS::CONCERTO::TRAFFIC {
namespace A=TORNRADAM;
namespace F=::GLONASS::RUSHHOUR;
namespace T=F::T;
namespace R=F::R;
namespace H=A::H;
enum class STATUS { HOLD,REJECTED,EXACT,REVIEW };
template<unsigned N>struct ROW {
 U source{},revision{},route{},published{};
 T::OBSERVATION<N> observation{};
};
inline constexpr U SCHEMA=0x4354525553480001ULL;
// Partition is one station/direction/protocol/origin and one 300s slot.
// Publication time is the revision's availability, not the observation time.
// The digest commits all five witness references, four measurements and
// incident flag; equal revision disagreements must not silently rank away.
template<unsigned N>constexpr STATUS project(const ROW<N>& row,A::ROW& out) noexcept {
 const auto& o=row.observation;
 if(!row.source||!row.revision||!row.route||!T::valid(o)||
 row.published<o.start||row.published-o.start<F::BUCKET)return STATUS::REJECTED;
 H::Stream h;A::W::Byte w[8]{};
 const U fields[]={SCHEMA,o.scope.station,o.scope.direction,o.scope.protocol,o.scope.origin,
 o.start,row.published,U(o.witnessed),U(o.incident),N};
 for(U x:fields){A::W::B::put(w,x);if(!h.update(w,8))return STATUS::HOLD;}
 for(U x:o.source){A::W::B::put(w,x);if(!h.update(w,8))return STATUS::HOLD;}
 const T::Q<N> values[]={o.arrivals,o.speed_mph,o.occupancy,o.capacity};
 for(auto q:values){
  if(R::normalize(q)!=R::STATE::EXACT)return STATUS::HOLD;
  for(unsigned i=0;i<N;++i){
   A::W::B::put(w,U(q.numerator.limb[i])|(U(q.denominator.limb[i])<<32));
   if(!h.update(w,8))return STATUS::HOLD;
  }
 }
 H::Digest seal{};if(!h.finish(seal))return STATUS::HOLD;
 // start can be zero; bucket ordinal plus one is nonzero and cannot overflow.
 out={{A::DOMAIN::TRAFFIC,o.scope.protocol,o.scope.station,o.start/F::BUCKET+1},
 row.source,row.revision,row.route,seal};return STATUS::EXACT;
}
template<unsigned N>struct REPORT {
 A::REPORT ranking{};F::FORECAST<N> forecast{};bool forecast_present=false;
};
// Historical snapshot must exclude revisions published after as_of.
// Caller provides all eligible revisions and a separately retained anchor.
// Do not substitute current traffic observations or live network requests.
template<unsigned N,unsigned C>constexpr STATUS forecast(T::SCOPE scope,
 const ROW<N>(&rows)[C],U count,const H::Digest* anchor,
 U target,U as_of,U minimum,REPORT<N>& out) noexcept {
 static_assert(C>=1&&C<=4096);
 if(!T::valid(scope)||count>C||!minimum||target%F::BUCKET||as_of>target)
  return STATUS::REJECTED;
 const auto horizon=ANNUM::admit_epoch(as_of,as_of,target);
 if(horizon==ANNUM::CONFIDENCE::NULL_STATE)return STATUS::HOLD;
 if(horizon!=ANNUM::CONFIDENCE::TRUE_STATE)return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 A::ROW manifest[C]{};A::RANK ranks[C]{};
 for(U i=0;i<count;++i){
  if(!T::same(rows[i].observation.scope,scope)||rows[i].published>as_of)
   return STATUS::REJECTED;
  const auto s=project(rows[i],manifest[i]);if(s!=STATUS::EXACT)return s;
 }
 REPORT<N> result{};
 const auto s=A::reduxtun(manifest,count,anchor,ranks,result.ranking);
 if(s==A::STATUS::REJECTED)return STATUS::REJECTED;
 if(s!=A::STATUS::EXACT)return STATUS::HOLD;
 if(result.ranking.review){out=result;return STATUS::REVIEW;}
 T::OBSERVATION<N> selected[C]{};U n=0;
 for(U i=0;i<count;++i)if(A::radam(ranks[i].state))selected[n++]=rows[i].observation;
 const auto f=F::forecast(selected,n,scope,target,as_of,minimum,result.forecast);
 if(f==F::STATUS::REJECTED)return STATUS::REJECTED;
 if(f!=F::STATUS::EXACT)return STATUS::HOLD;
 result.forecast_present=true;out=result;return STATUS::EXACT;
}
inline constexpr bool LIVE_DATA=false,DURABLE=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
