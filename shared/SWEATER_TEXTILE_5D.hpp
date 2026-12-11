// SPDX-License-Identifier: 0BSD
#pragma once
#include "BANDING.hpp"
#include "../include/BOOLEANSTAR_CALCI_THEORYMID.hpp"
namespace SWE::textile::SWEATER_LADDER {
namespace B=::SWE::physical_sciences::BANDING;
namespace C=::BOOLEANSTAR::CALCI;
namespace T=C::THEORYMID;
using U=unsigned long long;
enum class MODEL { SWEATER=1, KNITTED_SWEATER, TEXTILE_SWEATER, SWEATERONAPYRAMID, SWEATERFORASTRAR };
enum class THREAD_KIND { YARN, LOOP, WARP, WEFT, SURFACE, TIME, MATERIAL };
struct POINT { long long axis[5]{}; };
struct EDGE { unsigned from{},to{}; THREAD_KIND kind{}; };
struct MESH { MODEL model{};unsigned dimensions{},vertices{},edges{};POINT point[20]{};EDGE edge[64]{};bool valid=false; };
constexpr MESH build(MODEL model) noexcept {
 MESH m{};unsigned d=static_cast<unsigned>(model);
 if(d<1||d>5)return m;
 m.model=model;m.dimensions=d;
 if(d==1){m.vertices=2;m.point[1].axis[0]=2;m.edge[m.edges++]={0,1,THREAD_KIND::YARN};}
 else if(d==2){
  m.vertices=4;m.point[0]={{0,0}};m.point[1]={{2,0}};m.point[2]={{2,2}};m.point[3]={{0,2}};
  for(unsigned i=0;i<4;++i)m.edge[m.edges++]={i,(i+1)%4,THREAD_KIND::LOOP};
 }else if(d==3){
  // Two separate yarn families at distinct heights, not merged at crossings.
  m.vertices=8;
  for(unsigned i=0;i<2;++i){
   m.point[2*i]={{0,2LL*i,0}};m.point[2*i+1]={{2,2LL*i,0}};
   m.point[4+2*i]={{2LL*i,0,1}};m.point[5+2*i]={{2LL*i,2,1}};
   m.edge[m.edges++]={2*i,2*i+1,THREAD_KIND::WARP};
   m.edge[m.edges++]={4+2*i,5+2*i,THREAD_KIND::WEFT};
  }
 }else{
  // Square-base pyramid surface graph, two logical time samples.
  m.vertices=5;m.point[0]={{-1,-1,0}};m.point[1]={{1,-1,0}};
  m.point[2]={{1,1,0}};m.point[3]={{-1,1,0}};m.point[4]={{0,0,2}};
  for(unsigned i=0;i<4;++i){m.edge[m.edges++]={i,(i+1)%4,THREAD_KIND::SURFACE};m.edge[m.edges++]={i,4,THREAD_KIND::SURFACE};}
  for(unsigned axis=3;axis<d;++axis){
   unsigned v=m.vertices,e=m.edges;
   for(unsigned i=0;i<v;++i){m.point[v+i]=m.point[i];m.point[v+i].axis[axis]=1;}
   for(unsigned i=0;i<e;++i)m.edge[m.edges++]={m.edge[i].from+v,m.edge[i].to+v,m.edge[i].kind};
   for(unsigned i=0;i<v;++i)m.edge[m.edges++]={i,v+i,axis==3?THREAD_KIND::TIME:THREAD_KIND::MATERIAL};
   m.vertices*=2;
  }
 }
 m.valid=true;return m;
}
constexpr MESH WOVEN_SWEATER() noexcept {return build(MODEL::TEXTILE_SWEATER);}
constexpr B::RECEIPT band_squared(T::Point observed,T::Point reference,U source,U protocol) noexcept {
 if(!T::valid(observed)||!T::valid(reference))return {};
 auto a=T::radius2(observed),b=T::radius2(reference);
 auto q=C::div(a,b);
 if(!C::valid(q)||q.n<0)return {};
 return B::radial(REDUX::fraction(C::mag(q.n),q.d),source,protocol);
}
constexpr bool fixtures() noexcept {
 constexpr unsigned vertices[]{2,4,8,10,20},edges[]{1,4,4,21,52};
 for(unsigned d=1;d<=5;++d){
  auto m=build(static_cast<MODEL>(d));
  if(!m.valid||m.dimensions!=d||m.vertices!=vertices[d-1]||m.edges!=edges[d-1])return false;
  for(unsigned i=0;i<m.edges;++i)if(m.edge[i].from>=m.vertices||m.edge[i].to>=m.vertices)return false;
 }
 auto w=WOVEN_SWEATER();if(w.point[0].axis[2]==w.point[4].axis[2])return false;
 T::Point p{C::make(1,1),C::make(0,1),C::make(0,1)};
 T::Point q{C::make(2,1),C::make(0,1),C::make(0,1)};
 return band_squared(q,p,1,1).state==B::STATE::ABOVE&&
 band_squared(p,q,1,1).state==B::STATE::BELOW&&
 band_squared(p,p,1,1).state==B::STATE::WITHIN&&
 !build(static_cast<MODEL>(0)).valid&&!build(static_cast<MODEL>(6)).valid;
}
static_assert(fixtures());
}
