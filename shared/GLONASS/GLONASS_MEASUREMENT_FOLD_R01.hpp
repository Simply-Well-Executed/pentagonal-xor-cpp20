// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEASUREMENT_TOPOLOGY_R01.hpp"
#include "../../include/BOOLEANSTAR_CALCI_THEORYMID.hpp"
// Isolated exploratory candidate; no native execution or release admission.
namespace GLONASS::MEASUREMENT_FOLD {
namespace M=::GLONASS::MEASUREMENT_TOPOLOGY;
namespace C=::BOOLEANSTAR::CALCI;
namespace T=C::THEORYMID;
namespace G=M::G;
using STATUS=M::STATUS;
using Q=C::Q;
using P=T::Point;
inline constexpr bool RELEASE_HOLD=true;
inline constexpr unsigned SEGMENTS=21, MAX_STEPS=5;
struct EDGE {unsigned a{},b{};};
constexpr bool same(EDGE a,EDGE b) noexcept {return a.a==b.a&&a.b==b.b;}
struct CATALOG {EDGE edge[SEGMENTS]{};unsigned count{};bool valid{};};
constexpr CATALOG catalog() noexcept {
 CATALOG c{};
 for(unsigned a=0;a<14;++a)for(unsigned b=a+1;b<14;++b){
  unsigned hits=0;
  for(const auto& f:M::F)for(unsigned k=0;k<f.count;++k){
   unsigned u=f.vertex[k],v=f.vertex[(k+1)%f.count];
   if((u==a&&v==b)||(u==b&&v==a))++hits;
  }
  if(hits){if(hits!=2||c.count>=SEGMENTS)return {};c.edge[c.count++]={a,b};}
 }
 c.valid=c.count==SEGMENTS&&M::topology();return c;
}
inline constexpr CATALOG EDGES=catalog();
constexpr P vertex(unsigned i) noexcept {
 if(i>=14)return {C::bad(),C::bad(),C::bad()};
 return {C::make(M::V[i].x,1),C::make(M::V[i].y,1),C::make(M::V[i].z,1)};
}
constexpr P add(P a,P b) noexcept {return {C::add(a.x,b.x),C::add(a.y,b.y),C::add(a.z,b.z)};}
constexpr P sub(P a,P b) noexcept {return {C::add(a.x,C::neg(b.x)),C::add(a.y,C::neg(b.y)),C::add(a.z,C::neg(b.z))};}
struct STEP {T::Op op{T::Op::fold};P pivot{};};
struct ROUTE {unsigned count{};STEP step[MAX_STEPS]{};};
constexpr bool valid(const ROUTE& r) noexcept {
 if(!r.count||r.count>MAX_STEPS)return false;
 for(unsigned i=0;i<r.count;++i)if(unsigned(r.step[i].op)>=4||!T::valid(r.step[i].pivot))return false;
 return true;
}
constexpr bool same(const ROUTE& a,const ROUTE& b) noexcept {
 if(!valid(a)||!valid(b)||a.count!=b.count)return false;
 for(unsigned i=0;i<a.count;++i)if(a.step[i].op!=b.step[i].op||!T::equal(a.step[i].pivot,b.step[i].pivot))return false;
 return true;
}
// Pivoted existing THEORYMID sign transform. Each step is its own inverse.
constexpr bool apply(P p,STEP s,P& out) noexcept {
 if(!T::valid(p)||!T::valid(s.pivot)||unsigned(s.op)>=4)return false;
 P q{};if(!T::tx(sub(p,s.pivot),s.op,q))return false;
 q=add(q,s.pivot);if(!T::valid(q))return false;out=q;return true;
}
constexpr bool walk(P p,const ROUTE& r,bool reverse,P& out) noexcept {
 if(!valid(r)||!T::valid(p))return false;
 for(unsigned i=0;i<r.count;++i)if(!apply(p,r.step[reverse?r.count-1-i:i],p))return false;
 out=p;return true;
}
struct SEGMENT {unsigned id{};EDGE edge{};P a{},b{};};
constexpr bool same(const SEGMENT& a,const SEGMENT& b) noexcept {
 return a.id==b.id&&same(a.edge,b.edge)&&T::equal(a.a,b.a)&&T::equal(a.b,b.b);
}
constexpr SEGMENT source(unsigned id) noexcept {
 if(!EDGES.valid||id>=SEGMENTS)return {SEGMENTS,{},vertex(14),vertex(14)};
 auto e=EDGES.edge[id];return {id,e,vertex(e.a),vertex(e.b)};
}
constexpr Q length2(const SEGMENT& s) noexcept {return T::radius2(sub(s.b,s.a));}
struct RECEIPT {G::CUSTODY custody{};ROUTE route{};SEGMENT before{},after{};STATUS state{STATUS::HOLD};};
constexpr STATUS forward(unsigned id,G::CUSTODY custody,const ROUTE& route,RECEIPT& out) noexcept {
 if(!EDGES.valid||id>=SEGMENTS||!G::VALID(custody)||!valid(route))return STATUS::INVALID;
 RECEIPT r{};r.custody=custody;r.route=route;r.before=r.after=source(id);
 if(!walk(r.before.a,route,false,r.after.a)||!walk(r.before.b,route,false,r.after.b))return STATUS::HOLD;
 const auto a=length2(r.before),b=length2(r.after);
 if(!C::valid(a)||!C::valid(b))return STATUS::HOLD;
 if(!C::equal(a,b))return STATUS::CONTRADICTED;
 r.state=STATUS::EXACT;out=r;return STATUS::EXACT;
}
constexpr STATUS reverse(const RECEIPT& r,unsigned id,G::CUSTODY custody,const ROUTE& route,SEGMENT& out) noexcept {
 if(r.state!=STATUS::EXACT||!G::SAME(r.custody,custody)||!same(r.route,route))return STATUS::CONTRADICTED;
 RECEIPT expected{};auto status=forward(id,custody,route,expected);if(status!=STATUS::EXACT)return status;
 if(!same(r.before,expected.before)||!same(r.after,expected.after))return STATUS::CONTRADICTED;
 SEGMENT s=r.after;
 if(!walk(s.a,route,true,s.a)||!walk(s.b,route,true,s.b))return STATUS::HOLD;
 if(!same(s,source(id)))return STATUS::CONTRADICTED;
 out=s;return STATUS::EXACT;
}
// Segment-local transformations can separate shared vertices. No welding by coordinate.
// Even seam agreement does not establish collision freedom or a physical fold.
struct BATCH {RECEIPT segment[SEGMENTS]{};bool seams{};STATUS state{STATUS::HOLD};};
constexpr STATUS batch(G::CUSTODY custody,const ROUTE (&routes)[SEGMENTS],BATCH& out) noexcept {
 BATCH b{};P seen[14]{};bool known[14]{};
 b.seams=true;
 for(unsigned i=0;i<SEGMENTS;++i){
  auto s=forward(i,custody,routes[i],b.segment[i]);if(s!=STATUS::EXACT)return s;
  SEGMENT restored{};s=reverse(b.segment[i],i,custody,routes[i],restored);if(s!=STATUS::EXACT)return s;
  const auto& e=b.segment[i].after;const unsigned ids[2]{e.edge.a,e.edge.b};const P points[2]{e.a,e.b};
  for(unsigned j=0;j<2;++j){auto k=ids[j];if(known[k]){if(!T::equal(seen[k],points[j]))b.seams=false;}else{known[k]=true;seen[k]=points[j];}}
 }
 for(bool k:known)if(!k)return STATUS::CONTRADICTED;
 // EXACT means only segment arithmetic and reverse custody; seams separate.
 b.state=STATUS::EXACT;out=b;return STATUS::EXACT;
}
constexpr bool fixtures() noexcept {
 if(!EDGES.valid)return false;
 constexpr G::CUSTODY c{23,9,1,1};
 ROUTE r{};r.count=3;
 r.step[0]={T::Op::dutch,{C::make(1,2),C::make(1,3),C::make(1,4)}};
 r.step[1]={T::Op::checker,{C::make(2,3),C::make(0,1),C::make(1,2)}};
 r.step[2]={T::Op::counterfold,{}};
 ROUTE routes[SEGMENTS]{};for(auto& x:routes)x=r;
 BATCH b{};if(batch(c,routes,b)!=STATUS::EXACT||!b.seams)return false;
 for(unsigned i=0;i<SEGMENTS;++i){
  SEGMENT s{};if(reverse(b.segment[i],i,c,r,s)!=STATUS::EXACT||!same(s,source(i)))return false;
  auto altered=b.segment[i];altered.after.a.x=C::add(altered.after.a.x,C::make(1,1));
  if(reverse(altered,i,c,r,s)!=STATUS::CONTRADICTED||!same(s,source(i)))return false;
  auto other=r;other.step[0].op=T::Op::fold;
  if(reverse(b.segment[i],i,c,other,s)!=STATUS::CONTRADICTED)return false;
 }
 routes[0].count=1;routes[0].step[0]={T::Op::fold,{}};
 if(batch(c,routes,b)!=STATUS::EXACT||b.seams)return false;
 auto before=b.segment[0];routes[0].count=0;
 return batch(c,routes,b)==STATUS::INVALID&&same(before.after,b.segment[0].after);
}
// Fixtures authored, not executed. No physical hinge, collision or coffin-shape claim.
}
