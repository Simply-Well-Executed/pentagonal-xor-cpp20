// SPDX-License-Identifier: 0BSD
#pragma once
#include "SCIENCE_OBJECT.hpp"
#include "ALLISEE_QJECTS.hpp"
namespace GLONASS::SCIENCE_OBJECT::CUSTODY {
namespace Q=::GLONASS::ALLISEE::ODBD::LOT21::QJECTS;
enum class EVIDENCE { MISSING,MATCHED,CONFLICT,UNRESOLVED };
template<unsigned N> struct REPORT {
 P::KEY key{};
 Q::ACCOUNT account{};
 EVIDENCE evidence[N+1]{};
 bool complete=false;
};
template<unsigned N> constexpr bool inspect(const OBJECT<N>& o,
 const WITNESS (&w)[N+1],bool complete_manifest,REPORT<N>& out) noexcept {
 if(!valid(o))return false;
 REPORT<N> r{};r.key=o.group.key;r.complete=complete_manifest;
 for(unsigned i=0;i<=N;++i){
  const auto& m=o.members[i];const auto& x=w[i];
  EVIDENCE e=EVIDENCE::MISSING;
  Q::CLASS c=Q::CLASS::QUARENTINE;
  if(x.present){
   if(x.member!=m.id||x.source!=m.source||x.revision!=m.revision||x.extent!=m.extent||
      (m.digest_present&&!H::equal(m.digest,x.digest))){
    e=EVIDENCE::CONFLICT;c=Q::CLASS::QUANDRY;
   }else if(!m.digest_present){e=EVIDENCE::UNRESOLVED;c=Q::CLASS::QUAGMIRE;}
   else{e=EVIDENCE::MATCHED;c=Q::CLASS::ACCEPTED;}
  }
  r.evidence[i]=e;if(!r.account.add(c))return false;
 }
 if(!r.account.conserved()||r.account.observed!=N+1)return false;
 out=r;return true;
}
// Rank complete object inventories by member-level integrity variance.
// Unique object keys are required; revisions must not be counted twice.
struct SUMMARY {P::KEY key{};Q::ACCOUNT account{};bool complete=false;};
template<unsigned N> constexpr bool summarize(const REPORT<N>& r,SUMMARY& out) noexcept {
 if(!P::valid(r.key)||!r.complete||!r.account.conserved()||r.account.observed!=N+1)return false;
 Q::ACCOUNT a{};
 for(auto e:r.evidence){
  switch(e){
   case EVIDENCE::MISSING:if(!a.add(Q::CLASS::QUARENTINE))return false;break;
   case EVIDENCE::MATCHED:if(!a.add(Q::CLASS::ACCEPTED))return false;break;
   case EVIDENCE::CONFLICT:if(!a.add(Q::CLASS::QUANDRY))return false;break;
   case EVIDENCE::UNRESOLVED:if(!a.add(Q::CLASS::QUAGMIRE))return false;break;
   default:return false;
  }
 }
 if(a.accepted!=r.account.accepted||a.quarentines!=r.account.quarentines||
 a.quagmires!=r.account.quagmires||a.quandries!=r.account.quandries)return false;
 out={r.key,a,true};return true;
}
template<unsigned N> constexpr bool rank(const SUMMARY (&s)[N+1],Q::RANK (&out)[N+1]) noexcept {
 static_assert(N<=4095);
 Q::RANK rows[N+1]{};
 for(unsigned i=0;i<=N;++i){
  if(!P::valid(s[i].key)||!s[i].complete||!s[i].account.conserved())return false;
  for(unsigned j=0;j<i;++j)
   if(s[i].key.catalog==s[j].key.catalog&&s[i].key.object==s[j].key.object)return false;
  rows[i]={i,s[i].account.variance()};
 }
 Q::quicksort(rows,0,static_cast<int>(N));
 for(unsigned i=0;i<=N;++i)out[i]=rows[i];
 return true;
}
// ACCEPTED here is member integrity agreement only, not experimental success.
inline constexpr bool SCIENTIFIC_VALIDATION=false,RELEASE_HOLD=true;
}
