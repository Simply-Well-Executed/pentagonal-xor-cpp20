// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA_PENTASTAR.hpp"
#include "SUMINSTAR_REGULAR.hpp"
namespace GLONASS::ZODIARA::QUAERO {
enum class ROUTE { SCAN,PREFIX };
struct HIT {unsigned sorted{},slot{};S::ROW row{};};
template<unsigned N> struct ANSWER {
 U snapshot{},revision{};KERNEL query{};HIT hit[N]{};
 unsigned count{},unknown{},examined{},excluded{},prefix_dimensions{};
 ROUTE route=ROUTE::SCAN;bool ready=false;
};
// A verified query is evaluated with all five typed adapters. No reparse per row.
namespace detail {
constexpr bool eval(const KERNEL& k,const S::ROW& r,TRUTH& out) noexcept {
 TRUTH v[128]{};
 for(unsigned i=0;i<k.count;++i){
  const auto n=k.node[i];
  switch(n.op){
   case P::OP::ALL:v[i]=TRUTH::TRUE_VALUE;break;
   case P::OP::NOT:v[i]=negate(v[n.left]);break;
   case P::OP::AND:v[i]=conjunction(v[n.left],v[n.right]);break;
   case P::OP::OR:v[i]=disjunction(v[n.left],v[n.right]);break;
   case P::OP::PREDICATE:if(!PENTASTAR::dispatch(n,r,v[i]))return false;break;
  }
 }
 out=v[k.root];return true;
}
// Extract only required equalities on known axes 0..4. An equality
// beneath OR or NOT is not mandatory. Conflicts fall back to full scan.
constexpr bool collect(const KERNEL& k,unsigned i,bool (&has)[5],U (&value)[5]) noexcept {
 const auto n=k.node[i];
 if(n.op==P::OP::AND)return collect(k,n.left,has,value)&&collect(k,n.right,has,value);
 if(n.op!=P::OP::PREDICATE||n.axis>=5||n.unknown)return true;
 if(has[n.axis]&&value[n.axis]!=n.value)return false;
 has[n.axis]=true;value[n.axis]=n.value;return true;
}
}
template<unsigned N> class SNAPSHOT {
 static_assert(N>0&&N<=4096);
 S::REGULAR::SEARCH<N> index{};unsigned size_{};U id_{},revision_{};
public:
 constexpr bool load(U id,U revision,const S::ROW* rows,unsigned count) noexcept {
  if(id_||!id||!revision||!rows||!count||count>N||!index.load(rows,count))return false;
  id_=id;revision_=revision;size_=count;return true;
 }
 constexpr unsigned size() const noexcept{return size_;}
 constexpr U id() const noexcept{return id_;}
 constexpr U revision() const noexcept{return revision_;}
 constexpr bool get(unsigned pos,HIT& out) const noexcept {
  HIT h{};h.sorted=pos;
  if(!id_||pos>=size_||!index.qaeser1(pos,h.slot)||!index.get(pos,h.row))return false;
  out=h;return true;
 }
 constexpr bool execute(const KERNEL& k,ANSWER<N>& out) const noexcept {
  if(!id_||!verify(k))return false;
  ANSWER<N> a{};a.snapshot=id_;a.revision=revision_;a.query=k;
  unsigned first=0,last=size_;
  bool has[5]{};U value[5]{};
  if(detail::collect(k,k.root,has,value)){
   unsigned d=0;while(d<5&&has[d])++d;
   if(d){
    // Known mandatory equality prefix excludes only definite FALSE rows.
    S::ROW key{{1,1,1,0,0},1,1,1,0,0,0,false};
    key.core.person=static_cast<unsigned>(value[0]);
    if(d>1)key.core.edge=static_cast<unsigned>(value[1]);
    if(d>2)key.core.source=static_cast<unsigned>(value[2]);
    if(d>3)key.core.tick=value[3];
    if(d>4)key.core.address=static_cast<unsigned>(value[4]);
    auto r=index.find(S::phaeser(key,d));if(!r.ready)return false;
    first=r.first;last=r.last;a.route=ROUTE::PREFIX;a.prefix_dimensions=d;
   }
  }
  a.excluded=size_-(last-first);
  for(unsigned i=first;i<last;++i){
   HIT h{};TRUTH t{};if(!get(i,h)||!detail::eval(k,h.row,t))return false;
   ++a.examined;
   if(t==TRUTH::TRUE_VALUE)a.hit[a.count++]=h;
   else if(t==TRUTH::UNKNOWN)++a.unknown;
  }
  a.ready=true;out=a;return true;
 }
};
}
