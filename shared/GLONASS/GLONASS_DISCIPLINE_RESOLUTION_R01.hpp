// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DISCIPLINE_EVIDENCE_R01.hpp"
// Offline caller-supplied resolver boundary. No network or trust bootstrap.
namespace GLONASS::DISCIPLINE_RESOLUTION {
namespace E=::GLONASS::DISCIPLINE_EVIDENCE;
namespace R=E::R;
using REF=R::REF;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class STATE { MISSING, MATCH, CONFLICT };
enum class ROLE { SOURCE, DEFINITION, UNIT, QUANTITY, PROTOCOL, SCOPE, EVIDENCE, REASON, REVIEW, REVIEWER, AUTHORITY, CONFLICT_DISCLOSURE };
enum class SCIENCE { UNASSESSED, SUPPORTS, CONTRADICTS, EXCLUDED };
struct DIGEST {unsigned char byte[32]{};};
constexpr bool same(DIGEST a,DIGEST b) noexcept {
 for(unsigned i=0;i<32;++i)if(a.byte[i]!=b.byte[i])return false;
 return true;
}
constexpr bool present(DIGEST d) noexcept {for(auto b:d.byte)if(b)return true;return false;}
struct SOURCE {REF id{},snapshot{},resolver{};ROLE role{ROLE::SOURCE};DIGEST digest{};};
// Expected manifest and observed resolver must be supplied separately by trusted caller.
// Digest is SHA-256 of exact external bytes; this adapter compares, does not hash bytes.
template<class Manifest,class Resolver>
constexpr STATE resolve(REF id,ROLE role,Manifest& manifest,Resolver& resolver,SOURCE& out) noexcept {
 if(!R::valid(id))return STATE::CONFLICT;
 SOURCE expected{},observed{};
 auto a=manifest(id,role,expected),b=resolver(id,role,observed);
 if(a==STATE::CONFLICT||b==STATE::CONFLICT)return STATE::CONFLICT;
 if(a!=STATE::MATCH||b!=STATE::MATCH)return STATE::MISSING;
 if(!R::same(id,expected.id)||!R::same(id,observed.id)||expected.role!=role||observed.role!=role||
 !R::valid(expected.snapshot)||!R::valid(observed.snapshot)||!R::valid(expected.resolver)||!R::valid(observed.resolver)||
 !present(expected.digest)||!present(observed.digest)||!same(expected.digest,observed.digest)||
 !R::same(expected.snapshot,observed.snapshot)||R::same(expected.resolver,observed.resolver))return STATE::CONFLICT;
 out=observed;return STATE::MATCH;
}
struct REVIEW {
 REF id{},reviewer{},authority{},disclosure{},record{},protocol{},scope{},evidence{},reason{};
 unsigned cell{};
 SCIENCE conclusion{SCIENCE::UNASSESSED};
};
constexpr bool same(const REVIEW& a,const REVIEW& b) noexcept {
 return R::same(a.id,b.id)&&R::same(a.reviewer,b.reviewer)&&R::same(a.authority,b.authority)&&
 R::same(a.disclosure,b.disclosure)&&R::same(a.record,b.record)&&R::same(a.protocol,b.protocol)&&
 R::same(a.scope,b.scope)&&R::same(a.evidence,b.evidence)&&R::same(a.reason,b.reason)&&
 a.cell==b.cell&&a.conclusion==b.conclusion;
}
struct CELL {STATE integrity{STATE::MISSING};SCIENCE reported{SCIENCE::UNASSESSED};REVIEW review{};};
struct REPORT {
 E::REPORT metadata{};STATE source_integrity{STATE::MISSING},integrity{STATE::MISSING};
 CELL cell[E::CELLS]{};
 // Never infer independent scientific validity from matching references.
 SCIENCE scientific_validity{SCIENCE::UNASSESSED};
};
constexpr bool known(STATE s) noexcept {return s==STATE::MATCH||s==STATE::MISSING||s==STATE::CONFLICT;}
constexpr STATE combine(STATE a,STATE b) noexcept {
 if(!known(a)||!known(b))return STATE::CONFLICT;
 return a==STATE::CONFLICT||b==STATE::CONFLICT?STATE::CONFLICT:
 a==STATE::MISSING||b==STATE::MISSING?STATE::MISSING:STATE::MATCH;
}
template<class Manifest,class Resolver,class ReviewManifest,class ReviewResolver>
constexpr REPORT audit(const E::RECORD& record,const R::NODE& node,const E::POLICY& policy,
 Manifest& manifest,Resolver& resolver,ReviewManifest& rm,ReviewResolver& rr) noexcept {
 REPORT r{};r.metadata=E::assess(record,node,policy);
 if(r.metadata.result==E::RESULT::INVALID){r.integrity=STATE::CONFLICT;return r;}
 auto check=[&](REF id,ROLE role) constexpr noexcept {
  SOURCE s{};return resolve(id,role,manifest,resolver,s);
 };
 STATE base=STATE::MATCH;
 base=combine(base,check(node.source,ROLE::SOURCE));
 base=combine(base,check(node.definition,ROLE::DEFINITION));
 base=combine(base,check(policy.protocol,ROLE::PROTOCOL));
 base=combine(base,check(policy.scope,ROLE::SCOPE));
 if(node.kind==R::KIND::quantitative){
  base=combine(base,check(node.unit.definition,ROLE::UNIT));
  base=combine(base,check(node.unit.quantity,ROLE::QUANTITY));
 }
 r.source_integrity=r.integrity=base;
 for(unsigned i=0;i<E::CELLS;++i){
  const auto& c=record.cell[i];auto& w=r.cell[i];
  if(c.state==E::STATE::MISSING){
   if(!policy.applicable[i])w.integrity=combine(STATE::MISSING,check(policy.rationale[i],ROLE::REASON));
   r.integrity=combine(r.integrity,w.integrity);continue;
  }
  STATE s=check(c.review,ROLE::REVIEW);
  if(!E::empty(c.evidence))s=combine(s,check(c.evidence,ROLE::EVIDENCE));
  if(!E::empty(c.reason))s=combine(s,check(c.reason,ROLE::REASON));
  if(!policy.applicable[i]&&!R::same(c.reason,policy.rationale[i]))
   s=combine(s,check(policy.rationale[i],ROLE::REASON));
  REVIEW a{},b{};
  auto x=rm(c.review,a),y=rr(c.review,b);
  s=combine(s,combine(x,y));
  if(x==STATE::MATCH&&y==STATE::MATCH){
   SCIENCE expected=c.state==E::STATE::VERIFIED?SCIENCE::SUPPORTS:
     c.state==E::STATE::CONTRADICTED?SCIENCE::CONTRADICTS:SCIENCE::EXCLUDED;
   if(!same(a,b)||!R::same(b.id,c.review)||!R::same(b.record,node.identity)||
    !R::same(b.protocol,policy.protocol)||!R::same(b.scope,policy.scope)||
    !R::same(b.evidence,c.evidence)||!R::same(b.reason,c.reason)||b.cell!=i||b.conclusion!=expected||
    !R::valid(b.reviewer)||!R::valid(b.authority)||!R::valid(b.disclosure))s=STATE::CONFLICT;
   else {
    s=combine(s,check(b.reviewer,ROLE::REVIEWER));
    s=combine(s,check(b.authority,ROLE::AUTHORITY));
    s=combine(s,check(b.disclosure,ROLE::CONFLICT_DISCLOSURE));
    w.review=b;
    if(s==STATE::MATCH)w.reported=b.conclusion;
   }
  }
  w.integrity=s;r.integrity=combine(r.integrity,s);
 }
 return r;
}
// Minimal synthetic resolver fixture: mismatch, missing, same resolver and exact match.
// No actual publications or reviewers asserted by fixture.
constexpr bool fixtures() noexcept {
 constexpr REF id{1,2,3};
 auto manifest=[](REF i,ROLE role,SOURCE& s) constexpr noexcept {
  s={i,{2,1,1},{3,1,1},role,{}};s.digest.byte[0]=1;return STATE::MATCH;
 };
 auto resolver=[&](REF i,ROLE role,SOURCE& s) constexpr noexcept {
  manifest(i,role,s);s.resolver={4,1,1};return STATE::MATCH;
 };
 SOURCE s{};
 if(resolve(id,ROLE::SOURCE,manifest,resolver,s)!=STATE::MATCH)return false;
 auto changed=[&](REF i,ROLE role,SOURCE& t) constexpr noexcept {
  resolver(i,role,t);t.digest.byte[0]=2;return STATE::MATCH;
 };
 auto missing=[](REF,ROLE,SOURCE&) constexpr noexcept {return STATE::MISSING;};
 return resolve(id,ROLE::SOURCE,manifest,changed,s)==STATE::CONFLICT&&
 resolve(id,ROLE::SOURCE,manifest,manifest,s)==STATE::CONFLICT&&
 resolve(id,ROLE::SOURCE,manifest,missing,s)==STATE::MISSING&&
 s.digest.byte[0]==1;
}
// Callable fixture authored only; no native execution or scientific qualification.
}
