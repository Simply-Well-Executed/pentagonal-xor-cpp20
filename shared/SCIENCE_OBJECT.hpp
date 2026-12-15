// SPDX-License-Identifier: 0BSD
#pragma once
#include "PARTITION_OBJECT.hpp"
#include "../include/JSTAR_Independent_SHA256.hpp"
namespace GLONASS::SCIENCE_OBJECT {
namespace P=::GLONASS::PARTITION::OBJECTS;
namespace H=::JSTAR::IndependentSHA256;
using U=P::U;
enum class KIND { LAB,SIMULATOR,EXPERIMENT,GAME_THEORY };
enum class ROLE { MODEL,INPUT,PROTOCOL,FIXTURE,OUTPUT,EVIDENCE,ANALYSIS,CHILD_OBJECT };
enum class STATE { EXPLORATORY,HOLD,CONTRADICTED,VERIFIED };
struct MEMBER {
 U id{},source{},revision{},extent{};
 ROLE role{};
 H::Digest digest{};
 bool digest_present=false;
};
template<unsigned N> struct OBJECT {
 P::OBJECT<N> group{};
 KIND kind{};
 MEMBER members[N+1]{};
};
constexpr bool valid_kind(KIND k) noexcept{return unsigned(k)<=unsigned(KIND::GAME_THEORY);}
constexpr bool valid_member(const MEMBER& m) noexcept {
 return m.id&&m.source&&m.revision&&unsigned(m.role)<=unsigned(ROLE::CHILD_OBJECT);
}
template<unsigned N> constexpr bool valid(const OBJECT<N>& o) noexcept {
 if(!valid_kind(o.kind)||!P::valid(o.group))return false;
 for(unsigned i=0;i<=N;++i){
  const auto& m=o.members[i];
  if(!valid_member(m)||m.id!=o.group.member[i]||m.extent!=o.group.map.part[i].length)return false;
 }
 return true;
}
template<unsigned N> constexpr bool bind(P::KEY key,KIND kind,const MEMBER (&members)[N+1],OBJECT<N>& out) noexcept {
 if(!valid_kind(kind))return false;
 OBJECT<N> o{};o.kind=kind;U ids[N+1]{},lengths[N+1]{};
 for(unsigned i=0;i<=N;++i){
  if(!valid_member(members[i]))return false;
  o.members[i]=members[i];ids[i]=members[i].id;lengths[i]=members[i].extent;
 }
 if(!P::group<N>(key,ids,lengths,o.group)||!valid(o))return false;
 out=o;return true;
}
struct WITNESS {
 U member{},source{},revision{},extent{};
 H::Digest digest{};
 bool present=false;
};
struct REPORT {
 STATE state=STATE::HOLD;
 unsigned observed{},missing{},matched{},conflicts{};
};
// Integrity comparison only. Scientific validation, replication, licensing,
// actual execution and interpretation require separate evidence.
template<unsigned N> constexpr REPORT inspect(const OBJECT<N>& o,const WITNESS (&w)[N+1]) noexcept {
 REPORT r{};
 if(!valid(o)){r.state=STATE::CONTRADICTED;return r;}
 for(unsigned i=0;i<=N;++i){
  const auto& m=o.members[i];const auto& x=w[i];
  if(!x.present){++r.missing;continue;}
  ++r.observed;
  if(x.member!=m.id||x.source!=m.source||x.revision!=m.revision||x.extent!=m.extent||
     (m.digest_present&&!H::equal(m.digest,x.digest))){++r.conflicts;continue;}
  if(!m.digest_present){++r.missing;continue;}
  ++r.matched;
 }
 if(r.conflicts)r.state=STATE::CONTRADICTED;
 // A complete byte-integrity match is not scientific qualification.
 return r;
}
inline constexpr bool SCIENTIFIC_VALIDATION=false,RELEASE_HOLD=true;
}
