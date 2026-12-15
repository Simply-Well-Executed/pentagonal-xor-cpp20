// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_LOT21_RECOVERY_VIEW.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21::OBJECTS {
namespace Q=QJECTS;
namespace V=RECOVERY_VIEW;
// Same canonical object, two vocabulary projections. No legal disposition,
// FOIA exemption, release authorization, or claim of PostgreSQL conformance.
enum class VIEW_KIND { DATA,CUSTODIAN };
struct KEY {U catalog{},pr{},lot{},source{},revision{};};
struct OBJECT {
 KEY key{};REQUEST request{};bool request_valid=false;
 Q::CLASS classification=Q::CLASS::QUARENTINE;
 RECOVERY journal=RECOVERY::HOLD;
 bool payload_present=false,payload_verified=false;
};
constexpr const char* label(Q::CLASS c,VIEW_KIND v) noexcept {
 if(v==VIEW_KIND::DATA)return "OBJECT";
 switch(c){
 case Q::CLASS::ACCEPTED:return "ACCEPTED";
 case Q::CLASS::QUARENTINE:return "QUARENTINE";
 case Q::CLASS::QUAGMIRE:return "QUAGMIRE";
 case Q::CLASS::QUANDRY:return "QUANDRY";
 default:return "UNKNOWN";
 }
}
constexpr bool same_key(KEY a,KEY b) noexcept {
 return a.catalog==b.catalog&&a.pr==b.pr&&a.lot==b.lot&&a.source==b.source&&a.revision==b.revision;
}
template<unsigned K> struct REPORT {
 static_assert(K>=1&&K<=P::D::LANES);
 OBJECT objects[K]{};unsigned count{};Q::ACCOUNT account{};
 bool complete=false,contradicted=false;
};
// Diagnostic scan retains every supplied source coordinate, including malformed
// requests. It does not publish an operational recovery view or release records.
// Source coordinates are manifest ordinals scoped by catalog and revision.
template<unsigned N,unsigned K> constexpr bool inspect(
 U catalog,U pr,U lot,U revision,U session,U epoch,
 const U (&members)[N+1],const V::ENTRY (&entries)[K],
 const REPLICA_CUSTODY::COPY (&copies)[K][N+1],unsigned count,
 bool complete_manifest,REPORT<K>& out) noexcept {
 static_assert(N>=1&&N<=8);
 if(!catalog||!pr||!revision||!session||!epoch||count>K)return false;
 for(unsigned i=0;i<=N;++i){
  if(!members[i])return false;
  for(unsigned j=0;j<i;++j)if(members[i]==members[j])return false;
 }
 REPORT<K> r{};r.complete=complete_manifest;U last=0;
 for(unsigned i=0;i<count;++i){
  const auto& e=entries[i];const auto& q=e.expected.intent.request;
  OBJECT obj{};obj.key={catalog,pr,lot,U(i)+1,revision};obj.request=q;
  obj.request_valid=valid(q);obj.payload_present=e.payload_present;
  bool bad=e.expected.kind!=KIND::INTENT||!valid_record(e.expected)||
   q.session!=session||q.epoch!=epoch||q.sequence<=last;
  if(q.sequence>last)last=q.sequence;
  if(!bad){
   obj.journal=REPLICA_CUSTODY::inspect<N>(e.expected,members,copies[i]).state;
   if(e.payload_present){
    H::Digest digest{};
    obj.payload_verified=e.payload.length==e.expected.intent.length&&
     P::payload_hash(e.payload.bytes,e.payload.length,digest)&&H::equal(digest,e.expected.intent.digest);
    bad=!obj.payload_verified;
   }
  }
  obj.classification=bad?Q::CLASS::QUANDRY:Q::classify(obj.journal);
  if(obj.classification==Q::CLASS::QUANDRY)r.contradicted=true;
  if(!r.account.add(obj.classification))return false;
  r.objects[r.count++]=obj;
 }
 if(!r.account.conserved()||r.account.observed!=r.count)return false;
 out=r;return true;
}
// Incomplete observation is not a zero-variance partition. Only complete
// reports enter the ranking, with their original PR/LOT identity retained.
template<unsigned K> constexpr bool partition(U pr,U lot,const REPORT<K>& r,Q::PARTITION& out) noexcept {
 if(!pr||!r.complete||!r.account.conserved()||r.count>K||r.account.observed!=r.count)return false;
 Q::ACCOUNT a{};
 for(unsigned i=0;i<r.count;++i){
  if(r.objects[i].key.pr!=pr||r.objects[i].key.lot!=lot||!a.add(r.objects[i].classification))return false;
 }
 if(a.accepted!=r.account.accepted||a.quarentines!=r.account.quarentines||
 a.quagmires!=r.account.quagmires||a.quandries!=r.account.quandries)return false;
 out={pr,lot,a};return true;
}
inline constexpr bool DISCLOSURE_AUTHORITY=false,AUTO_REPLAY=false,RELEASE_HOLD=true;
}
