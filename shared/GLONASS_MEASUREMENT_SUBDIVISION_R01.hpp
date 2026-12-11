// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEASUREMENT_FOLD_R01.hpp"
// SEGMOID working designation; naming and native qualification HOLD.
namespace GLONASS::MEASUREMENT_SUBDIVISION {
namespace F=::GLONASS::MEASUREMENT_FOLD;
namespace C=F::C;
namespace T=F::T;
namespace G=F::G;
using Q=F::Q;using P=F::P;using STATUS=F::STATUS;using U=C::U;
inline constexpr unsigned CAPACITY=32;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
struct PLAN {U revision{};unsigned count{};Q cut[CAPACITY+1]{};};
constexpr bool less(Q a,Q b) noexcept {
 return C::valid(a)&&C::valid(b)&&a.n*C::I(b.d)<b.n*C::I(a.d);
}
constexpr bool valid(const PLAN& p) noexcept {
 if(!p.revision||!p.count||p.count>CAPACITY)return false;
 if(!C::equal(p.cut[0],C::make(0,1))||!C::equal(p.cut[p.count],C::make(1,1)))return false;
 for(unsigned i=0;i<p.count;++i)if(!less(p.cut[i],p.cut[i+1]))return false;
 return true;
}
constexpr bool same(const PLAN& a,const PLAN& b) noexcept {
 if(!valid(a)||!valid(b)||a.revision!=b.revision||a.count!=b.count)return false;
 for(unsigned i=0;i<=a.count;++i)if(!C::equal(a.cut[i],b.cut[i]))return false;
 return true;
}
constexpr STATUS uniform(unsigned n,U revision,PLAN& out) noexcept {
 if(!n||n>CAPACITY||!revision)return STATUS::INVALID;
 PLAN p{};p.count=n;p.revision=revision;
 for(unsigned i=0;i<=n;++i)p.cut[i]=C::make(i,n);
 if(!valid(p))return STATUS::HOLD;
 out=p;return STATUS::EXACT;
}
struct CHILD_ID {G::CUSTODY custody{};unsigned edge{},ordinal{};U partition{};Q lo{},hi{};};
constexpr bool same(const CHILD_ID& a,const CHILD_ID& b) noexcept {
 return G::SAME(a.custody,b.custody)&&a.edge==b.edge&&a.ordinal==b.ordinal&&
 a.partition==b.partition&&C::equal(a.lo,b.lo)&&C::equal(a.hi,b.hi);
}
struct CHILD {CHILD_ID id{};P a{},b{};};
constexpr bool same(const CHILD& a,const CHILD& b) noexcept {
 return same(a.id,b.id)&&T::equal(a.a,b.a)&&T::equal(a.b,b.b);
}
constexpr bool interpolate(const F::SEGMENT& s,Q t,P& out) noexcept {
 if(!T::valid(s.a)||!T::valid(s.b)||!C::valid(t)||less(t,C::make(0,1))||less(C::make(1,1),t))return false;
 auto d=F::sub(s.b,s.a);
 P q=F::add(s.a,{C::mul(d.x,t),C::mul(d.y,t),C::mul(d.z,t)});
 if(!T::valid(q))return false;
 out=q;return true;
}
struct RECEIPT {G::CUSTODY custody{};PLAN plan{};F::SEGMENT parent{};CHILD child[CAPACITY]{};STATUS state{STATUS::HOLD};};
constexpr STATUS subdivide(unsigned edge,G::CUSTODY custody,const PLAN& plan,RECEIPT& out) noexcept {
 if(!F::EDGES.valid||edge>=F::SEGMENTS||!G::VALID(custody)||!valid(plan))return STATUS::INVALID;
 RECEIPT r{};r.custody=custody;r.plan=plan;r.parent=F::source(edge);
 P sum{};Q total=C::make(0,1);
 const auto parent_delta=F::sub(r.parent.b,r.parent.a);
 for(unsigned i=0;i<plan.count;++i){
  auto& c=r.child[i];c.id={custody,edge,i,plan.revision,plan.cut[i],plan.cut[i+1]};
  if(!interpolate(r.parent,c.id.lo,c.a)||!interpolate(r.parent,c.id.hi,c.b))return STATUS::HOLD;
  if(T::equal(c.a,c.b))return STATUS::CONTRADICTED;
  if(i&&!T::equal(r.child[i-1].b,c.a))return STATUS::CONTRADICTED;
  Q width=C::add(c.id.hi,C::neg(c.id.lo));
  total=C::add(total,width);
  P delta=F::sub(c.b,c.a);
  P expected{C::mul(parent_delta.x,width),C::mul(parent_delta.y,width),C::mul(parent_delta.z,width)};
  sum=F::add(sum,delta);
  if(!C::valid(total)||!T::valid(sum)||!T::valid(delta)||!T::valid(expected))return STATUS::HOLD;
  if(!T::equal(delta,expected))return STATUS::CONTRADICTED;
 }
 if(!C::equal(total,C::make(1,1))||!T::equal(sum,parent_delta)||
 !T::equal(r.child[0].a,r.parent.a)||!T::equal(r.child[plan.count-1].b,r.parent.b))return STATUS::CONTRADICTED;
 r.state=STATUS::EXACT;out=r;return STATUS::EXACT;
}
// Recompute against externally supplied parent and partition; never trust self-attested receipt.
constexpr STATUS reconstruct(const RECEIPT& r,unsigned edge,G::CUSTODY custody,const PLAN& plan,F::SEGMENT& out) noexcept {
 if(r.state!=STATUS::EXACT||!G::SAME(r.custody,custody)||!same(r.plan,plan))return STATUS::CONTRADICTED;
 RECEIPT e{};auto s=subdivide(edge,custody,plan,e);if(s!=STATUS::EXACT)return s;
 if(!F::same(r.parent,e.parent))return STATUS::CONTRADICTED;
 for(unsigned i=0;i<plan.count;++i)if(!same(r.child[i],e.child[i]))return STATUS::CONTRADICTED;
 F::SEGMENT restored{edge,e.parent.edge,r.child[0].a,r.child[plan.count-1].b};
 if(!F::same(restored,e.parent))return STATUS::CONTRADICTED;
 out=restored;return STATUS::EXACT;
}
// Fold child copies using existing exact ordered routes; parent remains immutable.
struct FOLDED {RECEIPT source{};F::ROUTE route[CAPACITY]{};CHILD child[CAPACITY]{};bool seams{};STATUS state{STATUS::HOLD};};
constexpr STATUS fold(const RECEIPT& r,unsigned edge,G::CUSTODY custody,const PLAN& plan,
 const F::ROUTE (&routes)[CAPACITY],FOLDED& out) noexcept {
 F::SEGMENT parent{};auto s=reconstruct(r,edge,custody,plan,parent);if(s!=STATUS::EXACT)return s;
 FOLDED f{};f.source=r;f.seams=true;
 for(unsigned i=0;i<plan.count;++i){
  f.route[i]=routes[i];f.child[i]=r.child[i];
  if(!F::valid(routes[i]))return STATUS::INVALID;
  if(!F::walk(r.child[i].a,routes[i],false,f.child[i].a)||
     !F::walk(r.child[i].b,routes[i],false,f.child[i].b))return STATUS::HOLD;
  auto a=T::radius2(F::sub(r.child[i].b,r.child[i].a));
  auto b=T::radius2(F::sub(f.child[i].b,f.child[i].a));
  if(!C::valid(a)||!C::valid(b))return STATUS::HOLD;
  if(!C::equal(a,b))return STATUS::CONTRADICTED;
  if(i&&!T::equal(f.child[i-1].b,f.child[i].a))f.seams=false;
 }
 f.state=STATUS::EXACT;out=f;return STATUS::EXACT;
}
constexpr STATUS unfold(const FOLDED& f,unsigned edge,G::CUSTODY custody,const PLAN& plan,
 const F::ROUTE (&routes)[CAPACITY],F::SEGMENT& out) noexcept {
 if(f.state!=STATUS::EXACT)return STATUS::CONTRADICTED;
 FOLDED e{};auto s=fold(f.source,edge,custody,plan,routes,e);if(s!=STATUS::EXACT)return s;
 if(f.seams!=e.seams)return STATUS::CONTRADICTED;
 RECEIPT restored=f.source;
 for(unsigned i=0;i<plan.count;++i){
  if(!F::same(f.route[i],routes[i])||!same(f.child[i],e.child[i]))return STATUS::CONTRADICTED;
  CHILD c=f.child[i];
  if(!F::walk(c.a,routes[i],true,c.a)||!F::walk(c.b,routes[i],true,c.b))return STATUS::HOLD;
  restored.child[i]=c;
 }
 return reconstruct(restored,edge,custody,plan,out);
}
constexpr bool fixtures() noexcept {
 constexpr G::CUSTODY id{23,9,1,1};
 for(unsigned edge=0;edge<F::SEGMENTS;++edge)for(unsigned n=1;n<=CAPACITY;++n){
  PLAN p{};RECEIPT r{};F::SEGMENT s{};
  if(uniform(n,1,p)!=STATUS::EXACT||subdivide(edge,id,p,r)!=STATUS::EXACT||
     reconstruct(r,edge,id,p,s)!=STATUS::EXACT||!F::same(s,F::source(edge)))return false;
 }
 PLAN p{};p.revision=2;p.count=3;p.cut[0]=C::make(0,1);p.cut[1]=C::make(1,3);
 p.cut[2]=C::make(3,4);p.cut[3]=C::make(1,1);
 RECEIPT r{};if(subdivide(0,id,p,r)!=STATUS::EXACT)return false;
 F::ROUTE routes[CAPACITY]{};for(unsigned i=0;i<p.count;++i){
  routes[i].count=1;routes[i].step[0]={F::T::Op::dutch,{C::make(1,2),C::make(1,3),C::make(1,4)}};
 }
 FOLDED f{};F::SEGMENT s{};
 if(fold(r,0,id,p,routes,f)!=STATUS::EXACT||!f.seams||
    unfold(f,0,id,p,routes,s)!=STATUS::EXACT||!F::same(s,F::source(0)))return false;
 auto altered=f;altered.child[1].id.ordinal=0;
 if(unfold(altered,0,id,p,routes,s)!=STATUS::CONTRADICTED||!F::same(s,F::source(0)))return false;
 auto bad=r;bad.child[1].a.x=C::add(bad.child[1].a.x,C::make(1,1));
 if(reconstruct(bad,0,id,p,s)!=STATUS::CONTRADICTED)return false;
 auto invalid=p;invalid.cut[2]=invalid.cut[1];
 if(subdivide(0,id,invalid,r)!=STATUS::INVALID||!same(r.plan,p))return false;
 auto changed=p;++changed.revision;
 if(reconstruct(r,0,id,changed,s)!=STATUS::CONTRADICTED)return false;
 // S00 is V0->V1, lying on x axis; unequal pivots open an interior seam.
 routes[1].step[0].pivot.y=C::make(2,3);
 return fold(r,0,id,p,routes,f)==STATUS::EXACT&&!f.seams&&
 unfold(f,0,id,p,routes,s)==STATUS::EXACT&&F::same(s,F::source(0));
}
// Callable fixtures only; no native compilation, authentication or physical hinge proof.
}
