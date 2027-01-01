// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_SYMBOL_SEQUENCE_R01.hpp"
// TUCKUFFIN COMMON_SCIENCE_FOLD: draft metadata adapter, not scientific unification.
namespace GLONASS::DISCIPLINE_REGISTRY {
namespace X=::GLONASS::SYMBOL_SEQUENCE;
namespace S=X::S; namespace F=X::F; namespace G=X::G;
using U=X::U;using STATUS=X::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr unsigned CAPACITY=252;
enum class FAMILY:unsigned { mathematics,logic,statistics,computer_science,systems_science,
 physics,chemistry,astronomy,earth_science,biology,ecology,psychology,sociology,
 anthropology,economics,political_science,linguistics,engineering,medicine,
 agricultural_science,environmental_science };
enum class KIND:unsigned { unknown,formal,categorical,quantitative };
struct REF {U catalog{},record{},revision{};};
constexpr bool valid(REF r) noexcept {return r.catalog&&r.record&&r.revision;}
constexpr bool same(REF a,REF b) noexcept {return a.catalog==b.catalog&&a.record==b.record&&a.revision==b.revision;}
// Unit reference identifies exact definition, including scale/offset, quantity kind and convention.
// SI exponent tuple order: length,mass,time,current,temperature,amount,luminous intensity.
struct UNIT {REF definition{},quantity{};int dimension[7]{};};
constexpr bool valid(const UNIT& u) noexcept {
 if(!valid(u.definition)||!valid(u.quantity))return false;
 for(int d:u.dimension)if(d<-32||d>32)return false;
 return true;
}
constexpr bool same(const UNIT& a,const UNIT& b) noexcept {
 if(!same(a.definition,b.definition)||!same(a.quantity,b.quantity))return false;
 for(unsigned i=0;i<7;++i)if(a.dimension[i]!=b.dimension[i])return false;
 return true;
}
constexpr bool empty(const UNIT& u) noexcept {
 if(u.definition.catalog||u.definition.record||u.definition.revision||
 u.quantity.catalog||u.quantity.record||u.quantity.revision)return false;
 for(int d:u.dimension)if(d)return false;
 return true;
}
struct NODE {
 REF identity{},source{},definition{};
 U parent{}; // zero root; otherwise record ID within this registry namespace
 FAMILY family{}; KIND kind{KIND::unknown}; UNIT unit{};
 unsigned slot{}; // zero root; 1..12 child routing address
};
constexpr bool same(const NODE& a,const NODE& b) noexcept {
 return same(a.identity,b.identity)&&same(a.source,b.source)&&same(a.definition,b.definition)&&
 a.parent==b.parent&&a.family==b.family&&a.kind==b.kind&&a.slot==b.slot&&same(a.unit,b.unit);
}
struct REGISTRY {U catalog{},revision{};unsigned count{};NODE node[CAPACITY]{};};
constexpr bool valid(const REGISTRY& r) noexcept {
 if(!r.catalog||!r.revision||!r.count||r.count>CAPACITY)return false;
 bool roots[21]{};
 for(unsigned i=0;i<r.count;++i){
  const auto& n=r.node[i];unsigned f=unsigned(n.family);
  if(f>=21||!valid(n.identity)||!valid(n.source)||!valid(n.definition)||
     n.identity.catalog!=r.catalog||n.identity.revision!=r.revision)return false;
  if(n.kind==KIND::quantitative){if(!valid(n.unit))return false;}
  else if(n.kind==KIND::formal||n.kind==KIND::categorical){if(!empty(n.unit))return false;}
  else return false;
  for(unsigned j=0;j<i;++j)if(r.node[j].identity.record==n.identity.record)return false;
  if(!n.parent){if(n.slot||roots[f])return false;roots[f]=true;}
  else {
   if(!n.slot||n.slot>X::POSITIONS)return false;
   bool found=false;
   for(unsigned j=0;j<i;++j)if(r.node[j].identity.record==n.parent&&r.node[j].family==n.family)found=true;
   if(!found)return false; // parent precedes child; acyclic
  }
 }
 return true;
}
constexpr bool same(const REGISTRY& a,const REGISTRY& b) noexcept {
 if(!valid(a)||!valid(b)||a.catalog!=b.catalog||a.revision!=b.revision||a.count!=b.count)return false;
 for(unsigned i=0;i<a.count;++i)if(!same(a.node[i],b.node[i]))return false;
 return true;
}
// A binding is a view; multiple disciplines may reference a slot without merging identities.
struct LINK {NODE node{};X::BINDING symbol{};};
struct VIEW {U catalog{},revision{};unsigned count{};LINK link[CAPACITY]{};STATUS state{STATUS::HOLD};};
constexpr STATUS build(const REGISTRY& r,FAMILY family,const X::RECORD& symbols,
 G::CUSTODY custody,const S::PLAN& plan,U binding_revision,VIEW& out) noexcept {
 if(!valid(r)||unsigned(family)>=21)return STATUS::INVALID;
 F::SEGMENT parent{};
 auto status=X::verify(symbols,unsigned(family),custody,plan,binding_revision,parent);
 if(status!=STATUS::EXACT)return status;
 VIEW v{};v.catalog=r.catalog;v.revision=r.revision;
 for(unsigned i=0;i<r.count;++i){
  const auto& n=r.node[i];if(n.family!=family)continue;
  auto& l=v.link[v.count++];l.node=n;
  if(n.parent)l.symbol=symbols.binding[n.slot-1];
 }
 if(!v.count)return STATUS::HOLD;
 v.state=STATUS::EXACT;out=v;return STATUS::EXACT;
}
constexpr STATUS recover(const VIEW& v,const REGISTRY& expected,FAMILY family,
 const X::RECORD& symbols,G::CUSTODY custody,const S::PLAN& plan,U binding_revision,
 REGISTRY& out) noexcept {
 VIEW e{};auto status=build(expected,family,symbols,custody,plan,binding_revision,e);
 if(status!=STATUS::EXACT)return status;
 if(v.state!=STATUS::EXACT||v.catalog!=e.catalog||v.revision!=e.revision||v.count!=e.count)return STATUS::CONTRADICTED;
 REGISTRY r{};r.catalog=v.catalog;r.revision=v.revision;r.count=v.count;
 for(unsigned i=0;i<v.count;++i){
  const auto& a=v.link[i];const auto& b=e.link[i];
  if(!same(a.node,b.node))return STATUS::CONTRADICTED;
  if(a.node.parent&&(!X::same(a.symbol.slot,b.symbol.slot)||!S::same(a.symbol.child,b.symbol.child)))return STATUS::CONTRADICTED;
  r.node[i]=a.node;
 }
 if(!valid(r))return STATUS::CONTRADICTED;
 out=r;return STATUS::EXACT; // selected family only, not full registry
}
// Same unit definition is necessary here, not sufficient for scientific comparability.
// No automatic conversion or arithmetic; quantity and unit definitions external.
constexpr bool same_quantity_unit(const NODE& a,const NODE& b) noexcept {
 return a.kind==KIND::quantitative&&b.kind==KIND::quantitative&&valid(a.unit)&&valid(b.unit)&&same(a.unit,b.unit);
}
constexpr bool fixtures() noexcept {
 constexpr G::CUSTODY custody{23,9,1,1};
 S::PLAN p{};if(S::uniform(12,1,p)!=STATUS::EXACT)return false;
 for(unsigned f=0;f<21;++f){
  X::RECORD x{};if(X::bind(X::CANONICAL,f,custody,p,1,x)!=STATUS::EXACT)return false;
  REGISTRY r{};r.catalog=1;r.revision=1;r.count=3;
  r.node[0]={{1,1,1},{2,1,1},{3,1,1},0,FAMILY(f),KIND::formal,{},0};
  r.node[1]={{1,2,1},{2,2,1},{3,2,1},1,FAMILY(f),KIND::quantitative,{{4,1,1},{5,1,1},{1,0,0,0,0,0,0}},1};
  r.node[2]={{1,3,1},{2,3,1},{3,3,1},2,FAMILY(f),KIND::categorical,{},12};
  VIEW v{};REGISTRY restored{};
  if(build(r,FAMILY(f),x,custody,p,1,v)!=STATUS::EXACT||
     recover(v,r,FAMILY(f),x,custody,p,1,restored)!=STATUS::EXACT||!same(r,restored))return false;
  auto bad=v;++bad.link[1].node.unit.definition.record;
  if(recover(bad,r,FAMILY(f),x,custody,p,1,restored)!=STATUS::CONTRADICTED||!same(r,restored))return false;
  bad=v;++bad.link[2].node.source.record;
  if(recover(bad,r,FAMILY(f),x,custody,p,1,restored)!=STATUS::CONTRADICTED)return false;
  bad=v;bad.link[2].symbol.slot.id=11;
  if(recover(bad,r,FAMILY(f),x,custody,p,1,restored)!=STATUS::CONTRADICTED)return false;
  auto invalid=r;invalid.node[1].parent=3;
  if(build(invalid,FAMILY(f),x,custody,p,1,v)!=STATUS::INVALID)return false;
  invalid=r;invalid.node[2].identity=invalid.node[1].identity;
  if(valid(invalid))return false;
  invalid=r;invalid.node[1].unit={};
  if(valid(invalid))return false;
 }
 return true;
}
// Callable fixtures only. Source references are opaque IDs, not verified source contents.
}
