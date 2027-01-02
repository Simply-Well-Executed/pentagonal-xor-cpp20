// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_07.hpp"
namespace GLONASS::RETURN_08 {
namespace R=RETURN_07;
using I=R::I;
using JEWEL=R::JEWEL;
struct APEXJEWEL { JEWEL point; bool valid=false; };
// Reflection in z=h. Inputs and output must fit NORTHSTAR domain.
constexpr APEXJEWEL REFLECT(JEWEL p,I h) noexcept {
 if(!R::bounded(p)||h<-R::LIMIT||h>R::LIMIT)return {};
 p.axis[2]=2*h-p.axis[2];
 return R::bounded(p)?APEXJEWEL{p,true}:APEXJEWEL{};
}
constexpr bool REFLECT_RADIAN(R::RADIAN src,I h,R::RADIAN& out) noexcept {
 if(!R::focal(src))return false;
 auto p=REFLECT(src.origin,h);if(!p.valid)return false;
 src.origin=p.point;src.direction.axis[2]=-src.direction.axis[2];
 // Angle is retained source metadata; not a recomputed world angle.
 out=src;return true;
}
struct FOLD { R::PYRAMID geometry; bool valid=false; };
constexpr FOLD INSIDEOUT(R::PYRAMID p,I h) noexcept {
 if(!R::geometry(p)||!R::focal(p.foci.left)||!R::focal(p.foci.right)||
 p.foci.left.id==p.foci.right.id)return {};
 for(unsigned j=0;j<5;++j){
  auto v=REFLECT(p.base[j],h);if(!v.valid)return {};p.base[j]=v.point;
 }
 auto a=REFLECT(p.apex,h);if(!a.valid)return {};p.apex=a.point;
 if(!REFLECT_RADIAN(p.foci.left,h,p.foci.left)||
 !REFLECT_RADIAN(p.foci.right,h,p.foci.right))return {};
 return {p,R::geometry(p)};
}
constexpr bool SAME_MATRIX(R::QUADRATIC a,R::QUADRATIC b) noexcept {
 for(unsigned j=0;j<3;++j)for(unsigned k=0;k<3;++k)
  if(a.cell[j][k]!=b.cell[j][k])return false;
 return true;
}
constexpr bool MATRIX_REFLECT(R::QUADRATIC a,R::QUADRATIC& out) noexcept {
 constexpr I B=20000000000000000LL;
 for(unsigned j=0;j<3;++j)for(unsigned k=0;k<3;++k){
  if(a.cell[j][k]<-B||a.cell[j][k]>B)return false;
  if((j==2)!=(k==2))a.cell[j][k]=-a.cell[j][k];
 }
 out=a;return true;
}
struct VARIANCE_FOLD { R::VARIANCE source,reflected; bool valid=false; };
template<unsigned N> constexpr VARIANCE_FOLD VERIFY(const R::DATUM (&d)[N],I h) noexcept {
 VARIANCE_FOLD f{};
 if constexpr(N<2||N>100)return f;
 f.source=R::CORE(d);if(!f.source.valid)return f;
 R::DATUM reflected[N]{};
 for(unsigned j=0;j<N;++j){
  auto p=REFLECT(d[j].point,h);if(!p.valid)return f;
  reflected[j]={d[j].id,p.point};
 }
 f.reflected=R::CORE(reflected);if(!f.reflected.valid)return f;
 R::QUADRATIC a{},b{},c{};
 f.valid=MATRIX_REFLECT(f.source.pairwise,a)&&
 MATRIX_REFLECT(f.source.centered,b)&&MATRIX_REFLECT(f.source.expanded,c)&&
 SAME_MATRIX(a,f.reflected.pairwise)&&SAME_MATRIX(b,f.reflected.centered)&&
 SAME_MATRIX(c,f.reflected.expanded)&&f.source.pop_den==f.reflected.pop_den&&
 f.source.sample_den==f.reflected.sample_den;
 return f;
}
enum class SIDE { YIN, YANG };
class LONGAPLEX {
 const R::PYRAMID source;
 const FOLD reflected;
 SIDE side=SIDE::YIN;
public:
 constexpr LONGAPLEX(R::PYRAMID p,I h) noexcept:source(p),reflected(INSIDEOUT(p,h)){}
 constexpr bool valid() const noexcept {return reflected.valid;}
 constexpr bool SWAP() noexcept {
  if(!valid())return false;
  side=side==SIDE::YIN?SIDE::YANG:SIDE::YIN;return true;
 }
 constexpr SIDE route() const noexcept {return side;}
 constexpr FOLD CURRENT() const noexcept {
  if(!valid())return {};
  return side==SIDE::YIN?FOLD{source,true}:reflected;
 }
};
// JIGGER and ACTOR are a separate game-state layer; no rendering backend.
struct JIGGER { JEWEL delta{}; bool ACTIVE=true; };
struct ACTOR {
 JEWEL POSITION{},PREVIOUS{};
 bool ACTIVE=true,INDEPENDENT=true;
 constexpr bool MOVE(JIGGER j) noexcept {
  if(!ACTIVE||!j.ACTIVE||!R::bounded(POSITION)||!R::bounded(j.delta))return false;
  JEWEL next{};
  for(unsigned k=0;k<3;++k)next.axis[k]=POSITION.axis[k]+j.delta.axis[k];
  if(!R::bounded(next))return false;
  PREVIOUS=POSITION;POSITION=next;return true;
 }
};
inline ACTOR PLAYER{};
constexpr bool fixtures() noexcept {
 constexpr R::PYRAMID p{
 {{{0,0,0}},{{2,0,0}},{{3,1,0}},{{1,3,0}},{{-1,1,0}}},
 {{1,1,3}},{{1,1,2,{{0,0,0}},{{1,0,1}}},
 {2,-1,2,{{0,0,0}},{{0,1,0}}}}};
 auto f=INSIDEOUT(p,0);
 if(!f.valid||f.geometry.apex.axis[2]!=-3||
 f.geometry.foci.left.direction.axis[2]!=-1)return false;
 auto g=INSIDEOUT(f.geometry,0);
 if(!g.valid||!R::same(g.geometry.apex,p.apex)||
 !R::same(g.geometry.foci.left.direction,p.foci.left.direction))return false;
 LONGAPLEX l(p,0);
 if(!l.valid()||!l.SWAP()||l.CURRENT().geometry.apex.axis[2]!=-3||
 !l.SWAP()||l.CURRENT().geometry.apex.axis[2]!=3)return false;
 constexpr R::DATUM d[]{{1,{{1,2,3}}},{2,{{2,4,2}}},{3,{{3,6,1}}}};
 auto v=VERIFY(d,0);
 if(!v.valid||v.reflected.pairwise.cell[0][2]!=6||
 v.reflected.pairwise.cell[1][2]!=12||v.reflected.pairwise.cell[2][2]!=6)return false;
 if(REFLECT({{0,0,-R::LIMIT}},R::LIMIT).valid)return false;
 ACTOR player{};
 if(!player.MOVE({{{1,-2,3}},true})||player.POSITION.axis[2]!=3||
 player.PREVIOUS.axis[2]!=0)return false;
 if(player.MOVE({{{0,0,0}},false}))return false;
 player.POSITION={{R::LIMIT,0,0}};
 return !player.MOVE({{{1,0,0}},true})&&player.POSITION.axis[0]==R::LIMIT;
}
static_assert(fixtures());
}
// Geometry reflection, covariance verification and game state only.
// Recompute NORTHSTAR BOOLEANSTAR from reflected raw data when required.
