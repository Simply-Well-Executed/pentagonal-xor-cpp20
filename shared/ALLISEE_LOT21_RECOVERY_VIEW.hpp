// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_QJECTS.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21::RECOVERY_VIEW {
enum class STATE { HOLD,READY,CONTRADICTED };
enum class ACTION { QUARANTINE,RECORDED_ACCEPTANCE,RECORDED_REJECTION };
struct ENTRY {RECORD expected{};L::DOCUMENT payload{};bool payload_present=false;};
struct ROW {REQUEST request{};unsigned lane{};ACTION action{};bool payload_verified=false;};
template<unsigned K> struct VIEW {
 static_assert(K>=1&&K<=P::D::LANES);
 ROW rows[K]{};unsigned count{},quarantined{},accepted{},rejected{};
 STATE state=STATE::HOLD;
 QJECTS::ACCOUNT qjects{};
};
// Source manifest must be independently retained and complete. This view is
// not an operational queue: even missing intents cannot imply safe replay.
template<unsigned N,unsigned K> constexpr STATE reconstruct(
 U session,U epoch,const U (&members)[N+1],const ENTRY (&entries)[K],
 const REPLICA_CUSTODY::COPY (&copies)[K][N+1],unsigned count,
 bool complete_manifest,VIEW<K>& out) noexcept {
 if(!session||!epoch||count>K)return STATE::CONTRADICTED;
 if(!complete_manifest)return STATE::HOLD;
 VIEW<K> v{};U last=0;
 for(unsigned i=0;i<count;++i){
  const auto& e=entries[i];const auto& q=e.expected.intent.request;
  if(e.expected.kind!=KIND::INTENT||!valid_record(e.expected)||
     q.session!=session||q.epoch!=epoch||q.sequence<=last)return STATE::CONTRADICTED;
  last=q.sequence;
  const auto r=REPLICA_CUSTODY::inspect<N>(e.expected,members,copies[i]);
  if(r.state==RECOVERY::CONTRADICTED)return STATE::CONTRADICTED;
  if(!v.qjects.add(QJECTS::classify(r.state)))return STATE::CONTRADICTED;
  ROW row{q,e.expected.intent.lane,ACTION::QUARANTINE,false};
  if(e.payload_present){
   H::Digest d{};
   if(e.payload.length!=e.expected.intent.length||
      !P::payload_hash(e.payload.bytes,e.payload.length,d)||
      !H::equal(d,e.expected.intent.digest))return STATE::CONTRADICTED;
   row.payload_verified=true;
  }
  if(r.state==RECOVERY::ACCEPTED){row.action=ACTION::RECORDED_ACCEPTANCE;++v.accepted;}
  else if(r.state==RECOVERY::REJECTED){row.action=ACTION::RECORDED_REJECTION;++v.rejected;}
  else ++v.quarantined;
  v.rows[v.count++]=row;
 }
 if(!v.qjects.conserved()||v.qjects.recovered()!=v.accepted)return STATE::CONTRADICTED;
 v.state=STATE::READY;out=v;return v.state;
}
// No hydration of PRINT_COORDINATOR, no fabricated QEASER receipts,
// no dispatch permission or physical completion.
inline constexpr bool AUTO_REPLAY=false,RELEASE_HOLD=true;
}
