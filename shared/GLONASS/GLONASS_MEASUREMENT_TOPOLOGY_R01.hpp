// SPDX-License-Identifier: 0BSD
#pragma once
#include "../SILVERTHREAD_07.hpp"
#include "GLONASS_MODEL_SET_SCENE.hpp"
#include "../../include/BOOLEANSTAR_CALCI_FIVEFOLD.hpp"
// Exploratory isolated candidate; not registered in build or release.
// JEMERALD / PERFECT_PRIME_MARADIEAN working designations; naming HOLD.
namespace GLONASS::MEASUREMENT_TOPOLOGY {
namespace S=::JEWLIESTLONSTAR::SILVERTHREAD_07;
namespace C=::BOOLEANSTAR::CALCI;
namespace G=::GLONASS::MODEL_SET_SCENE;
using I=long long;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class STATUS { HOLD, INVALID, CONTRADICTED, EXACT };
enum class FACET { DATUM, COORDINATE, IDENTITY, DIFFERENCE, VARIANCE, QUANTILE, OUTLIER, PROVENANCE, UNCERTAINTY };
inline constexpr G::MODEL V[14]{
 {0,0,0},{2,0,0},{4,1,0},{5,3,0},{3,5,0},{1,4,0},{-1,2,0},
 {0,0,2},{2,0,2},{4,1,2},{5,3,2},{3,5,2},{1,4,2},{-1,2,2}};
struct FACE { FACET id; unsigned count; unsigned vertex[7]; };
inline constexpr FACE F[9]{
 {FACET::DATUM,7,{6,5,4,3,2,1,0}},
 {FACET::COORDINATE,7,{7,8,9,10,11,12,13}},
 {FACET::IDENTITY,4,{0,1,8,7}},
 {FACET::DIFFERENCE,4,{1,2,9,8}},
 {FACET::VARIANCE,4,{2,3,10,9}},
 {FACET::QUANTILE,4,{3,4,11,10}},
 {FACET::OUTLIER,4,{4,5,12,11}},
 {FACET::PROVENANCE,4,{5,6,13,12}},
 {FACET::UNCERTAINTY,4,{6,0,7,13}}};
constexpr G::MODEL sub(G::MODEL a,G::MODEL b) noexcept {return {a.x-b.x,a.y-b.y,a.z-b.z};}
constexpr G::MODEL cross(G::MODEL a,G::MODEL b) noexcept {return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
constexpr I dot(G::MODEL a,G::MODEL b) noexcept {return a.x*b.x+a.y*b.y+a.z*b.z;}
// Helpers above used only on small fixed mesh coordinates; not general bounded arithmetic.
constexpr bool topology() noexcept {
 unsigned directed[14][14]{},degree[14]{},edges=0; I six_volume=0;
 for(unsigned f=0;f<9;++f){
  const auto& p=F[f]; if(unsigned(p.id)!=f||p.count!=(f<2?7u:4u))return false;
  for(unsigned i=0;i<p.count;++i){
   if(p.vertex[i]>=14)return false;
   for(unsigned j=0;j<i;++j)if(p.vertex[i]==p.vertex[j])return false;
  }
  const auto a=V[p.vertex[0]],b=V[p.vertex[1]],c=V[p.vertex[2]];
  const auto normal=cross(sub(b,a),sub(c,a));
  if(!dot(normal,normal))return false;
  for(unsigned i=0;i<p.count;++i){
   const auto v=V[p.vertex[i]],w=V[p.vertex[(i+1)%p.count]],z=V[p.vertex[(i+2)%p.count]];
   if(dot(normal,sub(v,a))||dot(normal,cross(sub(w,v),sub(z,w)))<=0)return false;
   ++directed[p.vertex[i]][p.vertex[(i+1)%p.count]];
  }
  bool strict=false;
  for(unsigned i=0;i<14;++i){const I side=dot(normal,sub(V[i],a));if(side>0)return false;if(side<0)strict=true;}
  if(!strict)return false;
  for(unsigned i=1;i+1<p.count;++i)six_volume+=dot(a,cross(V[p.vertex[i]],V[p.vertex[i+1]]));
 }
 for(unsigned i=0;i<14;++i)for(unsigned j=i+1;j<14;++j){
  if(directed[i][j]!=directed[j][i]||directed[i][j]>1)return false;
  if(directed[i][j]){++edges;++degree[i];++degree[j];}
 }
 for(unsigned i=0;i<14;++i)if(degree[i]!=3)return false;
 return edges==21&&14+9==edges+2&&six_volume==228;
}
struct MESH {G::CUSTODY custody{};G::JIGGER turn{};G::RIGGER shift{};G::MODEL world[14]{};STATUS state{STATUS::HOLD};};
constexpr STATUS project(G::CUSTODY id,G::JIGGER turn,G::RIGGER shift,MESH& out) noexcept {
 if(!G::VALID(id)||!G::VALID(shift)||!topology())return STATUS::INVALID;
 MESH m{};m.custody=id;m.turn=turn;m.shift=shift;
 for(unsigned i=0;i<14;++i){auto w=G::PROJECT(V[i],turn,shift);if(w.status!=G::STATUS::PASS)return STATUS::HOLD;m.world[i]=w.point;}
 m.state=STATUS::EXACT;out=m;return STATUS::EXACT;
}
constexpr STATUS verify(const MESH& m,G::CUSTODY id,G::JIGGER turn,G::RIGGER shift) noexcept {
 if(m.state!=STATUS::EXACT||!G::SAME(m.custody,id)||m.turn.quarter_turns!=turn.quarter_turns||
 m.shift.x!=shift.x||m.shift.y!=shift.y||m.shift.z!=shift.z)return STATUS::CONTRADICTED;
 MESH expected{};auto s=project(id,turn,shift,expected);if(s!=STATUS::EXACT)return s;
 for(unsigned i=0;i<14;++i){if(!G::SAME(m.world[i],expected.world[i]))return STATUS::CONTRADICTED;
  auto r=G::RECOVER(m.world[i],turn,shift);if(r.status!=G::STATUS::PASS||!G::SAME(r.point,V[i]))return STATUS::CONTRADICTED;}
 return STATUS::EXACT;
}
// Rational display x on [0,1]. Constant input uses 1/2 explicitly.
// The canonical raw value and ordinal remain separate from normalized x.
struct POINT { I id{},raw{},source{};unsigned ordinal{};C::Q x{};bool outlier{}; };
template<unsigned N> struct VIEW { S::DIAGRAM<N> distribution{};POINT point[N]{};STATUS state{STATUS::HOLD}; };
constexpr C::Q linear(I x,I lo,I hi) noexcept {
 if(lo<-1000000||hi>1000000||lo>hi||x<lo||x>hi)return C::bad();
 if(lo==hi)return C::make(1,2);
 return C::make(x-lo,static_cast<C::U>(hi-lo));
}
template<unsigned N> constexpr STATUS build(const S::ROW (&rows)[N],VIEW<N>& out) noexcept {
 if constexpr(N<2||N>100)return STATUS::INVALID;
 auto d=S::BUILD(rows);if(!d.valid)return STATUS::HOLD;
 VIEW<N> v{};v.distribution=d;
 for(unsigned i=0;i<N;++i){
  auto x=linear(rows[i].value,d.minimum,d.maximum);if(!C::valid(x))return STATUS::HOLD;
  if(d.minimum!=d.maximum){
   auto restored=C::add(C::mul(x,C::make(d.maximum-d.minimum,1)),C::make(d.minimum,1));
   if(!C::equal(restored,C::make(rows[i].value,1)))return STATUS::HOLD;
  }
  unsigned j=0;while(j<N&&d.sorted[j].datum_id!=rows[i].datum_id)++j;
  if(j==N)return STATUS::CONTRADICTED;
  v.point[i]={rows[i].datum_id,rows[i].value,rows[i].source_id,i,x,d.outlier[j]};
 }
 v.state=STATUS::EXACT;out=v;return STATUS::EXACT;
}
// Quantile coordinates in the same exact map; bounded CALCI may HOLD on intermediates.
constexpr C::Q quantile_x(S::FRACTION q,I lo,I hi) noexcept {
 if(lo<-1000000||hi>1000000||lo>hi||q.den!=4||q.num<4*lo||q.num>4*hi)return C::bad();
 return lo==hi?C::make(1,2):C::make(q.num-4*lo,static_cast<C::U>(4*(hi-lo)));
}
// Integer lattice lift with common denominator; y is ordinal, z declared display layer.
// Translation is in lattice units, not raw physical units. No lossy rational-to-integer conversion.
constexpr STATUS lift(POINT p,I lo,I hi,unsigned layer,G::MODEL& out,I& denominator) noexcept {
 if(layer>9||p.ordinal>=100||p.id<=0||p.source<=0)return STATUS::INVALID;
 auto x=linear(p.raw,lo,hi);if(!C::equal(x,p.x))return STATUS::CONTRADICTED;
 const I d=lo==hi?2:hi-lo;
 G::MODEL q{lo==hi?1:p.raw-lo,I(p.ordinal)*d,I(layer)*d};
 if(!G::VALID(q))return STATUS::HOLD;
 out=q;denominator=d;return STATUS::EXACT;
}
constexpr bool fixtures() noexcept {
 if(!topology())return false;
 constexpr G::CUSTODY id{23,9,1,1};MESH m{};
 for(unsigned t=0;t<4;++t){
  if(project(id,{t},{10,20,30},m)!=STATUS::EXACT||verify(m,id,{t},{10,20,30})!=STATUS::EXACT)return false;
  auto bad=m;++bad.world[0].x;if(verify(bad,id,{t},{10,20,30})!=STATUS::CONTRADICTED)return false;
 }
 constexpr S::ROW a[]{{1,-1,1},{2,-2,1},{3,-6,1},{4,-24,1},{5,-120,1},{6,-720,1},{7,-5040,1},{8,-40320,1},{9,-362880,1}};
 VIEW<9> v{};if(build(a,v)!=STATUS::EXACT||v.distribution.arithmetic.A!=1032628339584LL||
 v.distribution.arithmetic.B!=v.distribution.arithmetic.A||v.distribution.arithmetic.C!=v.distribution.arithmetic.A||
 v.distribution.pop_variance.den!=81||v.distribution.q1.num!=-20160||v.distribution.median.num!=-480||
 v.distribution.q3.num!=-24||v.distribution.lower_whisker!=-5040||v.distribution.upper_whisker!=-1)return false;
 for(unsigned i=0;i<9;++i){
  if(v.point[i].raw!=a[i].value||v.point[i].id!=a[i].datum_id||v.point[i].outlier!=(i>=7))return false;
  G::MODEL p{};I d=0;if(lift(v.point[i],-362880,-1,1,p,d)!=STATUS::EXACT||d!=362879)return false;
  for(unsigned t=0;t<4;++t){auto w=G::PROJECT(p,{t},{1,2,3});if(w.status!=G::STATUS::PASS)return false;
   auto r=G::RECOVER(w.point,{t},{1,2,3});if(r.status!=G::STATUS::PASS||!G::SAME(r.point,p))return false;}
 }
 if(!C::equal(quantile_x(v.distribution.q1,-362880,-1),C::make(357840,362879)))return false;
 constexpr S::ROW c[]{{1,5,1},{2,5,1}};VIEW<2> constant{};
 if(build(c,constant)!=STATUS::EXACT||!C::equal(constant.point[0].x,C::make(1,2)))return false;
 constexpr S::ROW dup[]{{1,5,1},{1,6,1}};
 return build(dup,constant)==STATUS::HOLD&&constant.point[0].raw==5;
}
// Callable fixtures authored, not executed or registered; native qualification HOLD.
// No empirical admission, authorization, durable custody or optical simulation supplied.
}
