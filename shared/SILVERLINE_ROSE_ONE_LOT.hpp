// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_ROSE.hpp"
#include "SILVERLINE_ONE_LOT_REVIEW.hpp"
namespace GLONASS::SILVERLINE::ROSE::ONE_LOT {
namespace L=::GLONASS::SILVERLINE::ONE_LOT;
namespace Q=L::REVIEW::Q;
inline constexpr unsigned COUNT=L::N+1;
// Explicit mapping, not inferred from PR number or LOT identity.
// Each area represents one logical custody partition, not a person.
struct BINDING {U area{},pr{},lot{};};
struct ROUTE {U executive{},area{},partition{};};
constexpr bool valid(const TOPOLOGY<COUNT>& t,const BINDING (&b)[COUNT]) noexcept {
 U total=0;if(!extent(t,total)||total!=COUNT)return false;
 bool seen[COUNT]{},areas[COUNT]{};
 for(const auto& x:b){
  unsigned index=0;
  if(!L::lookup(x.pr,x.lot,index)||seen[index])return false;
  seen[index]=true;
  bool found=false;
  for(unsigned j=0;j<COUNT;++j)if(t.areas[j].id==x.area){
   if(areas[j]||t.areas[j].extent!=1)return false;
   areas[j]=true;found=true;break;
  }
  if(!found)return false;
 }
 return true;
}
constexpr bool resolve(const TOPOLOGY<COUNT>& t,const BINDING (&b)[COUNT],
 U pr,U lot,ROUTE& out) noexcept {
 if(!valid(t,b))return false;
 unsigned index=0;if(!L::lookup(pr,lot,index))return false;
 for(const auto& x:b)if(x.pr==pr&&x.lot==lot){
  out={t.executive,x.area,index};return true;
 }
 return false;
}
struct REPORT {
 L::REVIEW::REPORT evidence{};
 unsigned open{},partial{},hold{},verified{};
};
constexpr bool reconcile(const TOPOLOGY<COUNT>& t,const BINDING (&b)[COUNT],
 const Q::GIT_ID (&expected)[COUNT],const L::REVIEW::WITNESS* witnesses,
 unsigned count,REPORT& out) noexcept {
 if(!valid(t,b))return false;
 REPORT r{};
 if(!L::REVIEW::review(expected,witnesses,count,r.evidence))return false;
 for(const auto& p:L::roster)switch(p.state){
 case L::P::STATE::OPEN:++r.open;break;
 case L::P::STATE::PARTIAL:++r.partial;break;
 case L::P::STATE::HOLD:++r.hold;break;
 case L::P::STATE::VERIFIED:++r.verified;break;
 }
 if(r.open+r.partial+r.hold+r.verified!=COUNT||
 r.evidence.matched+r.evidence.missing+r.evidence.contradicted!=COUNT)return false;
 out=r;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
