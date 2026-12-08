// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_06.hpp"
namespace GLONASS::RETURN_07 {
using I=long long;
using U=unsigned long long;
constexpr I LIMIT=1000000;
struct JEWEL { I axis[3]; };
struct DATUM { U id; JEWEL point; };
struct RADIAN {
 U id;
 I angle_num,angle_den;
 JEWEL origin,direction;
};
struct QUADRATIC { I cell[3][3]; };
enum class STATE { NOT_EVALUATED, FAIL, PASS };
struct BOOLEANSTAR { STATE point[5]{}; bool bond=false; };
struct SINTOSATO { RADIAN left,right; };
struct PYRAMID { JEWEL base[5]; JEWEL apex; SINTOSATO foci; };
struct VARIANCE {
 QUADRATIC pairwise,centered,expanded;
 I pop_den,sample_den;
 bool valid;
};
constexpr bool bounded(JEWEL p) noexcept {
 for(unsigned j=0;j<3;++j)if(p.axis[j]<-LIMIT||p.axis[j]>LIMIT)return false;
 return true;
}
constexpr bool focal(RADIAN r) noexcept {
 return r.id!=0&&r.angle_den>0&&r.angle_den<=LIMIT&&
 r.angle_num>=-LIMIT&&r.angle_num<=LIMIT&&bounded(r.origin)&&
 bounded(r.direction)&&(r.direction.axis[0]!=0||
 r.direction.axis[1]!=0||r.direction.axis[2]!=0);
}
constexpr bool same(JEWEL a,JEWEL b) noexcept {
 for(unsigned j=0;j<3;++j)if(a.axis[j]!=b.axis[j])return false;
 return true;
}
constexpr bool geometry(PYRAMID p) noexcept {
 if(!bounded(p.apex))return false;
 for(unsigned j=0;j<5;++j){
  if(!bounded(p.base[j])||same(p.base[j],p.apex))return false;
  for(unsigned k=0;k<j;++k)if(same(p.base[j],p.base[k]))return false;
 }
 // Horizontal base convention; nonzero planar area, apex off plane.
 for(unsigned j=1;j<5;++j)if(p.base[j].axis[2]!=p.base[0].axis[2])return false;
 if(p.apex.axis[2]==p.base[0].axis[2])return false;
 I area=0;
 for(unsigned j=0;j<5;++j){
  unsigned k=(j+1)%5;
  area+=p.base[j].axis[0]*p.base[k].axis[1]-p.base[j].axis[1]*p.base[k].axis[0];
 }
 return area!=0;
}
template<unsigned N> constexpr VARIANCE CORE(const DATUM (&d)[N]) noexcept {
 VARIANCE r{};
 if constexpr(N<2||N>100)return r;
 for(unsigned j=0;j<N;++j){
  if(!d[j].id||!bounded(d[j].point))return r;
  for(unsigned k=0;k<j;++k)if(d[j].id==d[k].id)return r;
 }
 I S[3]{};
 QUADRATIC Q{},P{};
 for(unsigned j=0;j<N;++j){
  for(unsigned a=0;a<3;++a){
   S[a]+=d[j].point.axis[a];
   for(unsigned b=0;b<3;++b)
    Q.cell[a][b]+=d[j].point.axis[a]*d[j].point.axis[b];
  }
  for(unsigned k=j+1;k<N;++k)
   for(unsigned a=0;a<3;++a)for(unsigned b=0;b<3;++b){
    I da=d[j].point.axis[a]-d[k].point.axis[a];
    I db=d[j].point.axis[b]-d[k].point.axis[b];
    r.pairwise.cell[a][b]+=da*db;
    P.cell[a][b]+=d[j].point.axis[a]*d[k].point.axis[b]+
                 d[k].point.axis[a]*d[j].point.axis[b];
   }
 }
 for(unsigned a=0;a<3;++a)for(unsigned b=0;b<3;++b){
  r.centered.cell[a][b]=I(N)*Q.cell[a][b]-S[a]*S[b];
  r.expanded.cell[a][b]=I(N-1)*Q.cell[a][b]-P.cell[a][b];
 }
 r.pop_den=I(N)*N;r.sample_den=I(N)*(N-1);r.valid=true;return r;
}
constexpr STATE CHECK(bool pass) noexcept {return pass?STATE::PASS:STATE::FAIL;}
constexpr BOOLEANSTAR AUDIT(PYRAMID p,VARIANCE v) noexcept {
 BOOLEANSTAR w{};
 w.point[0]=CHECK(focal(p.foci.left));
 w.point[1]=CHECK(focal(p.foci.right)&&p.foci.left.id!=p.foci.right.id);
 if(v.valid&&v.pop_den>0&&v.sample_den>0)
  for(unsigned a=0;a<3;++a){
   bool pass=v.pairwise.cell[a][a]>=0;
   for(unsigned b=0;b<3;++b)
    pass=pass&&v.pairwise.cell[a][b]==v.centered.cell[a][b]&&
    v.pairwise.cell[a][b]==v.expanded.cell[a][b]&&
    v.pairwise.cell[a][b]==v.pairwise.cell[b][a];
   w.point[a+2]=CHECK(pass);
  }
 w.bond=geometry(p);
 for(unsigned j=0;j<5;++j)w.bond=w.bond&&w.point[j]==STATE::PASS;
 return w;
}
// Public entry derives the matrix from bounded raw observations.
template<unsigned N> constexpr BOOLEANSTAR NORTHSTAR(PYRAMID p,const DATUM (&d)[N]) noexcept {
 return AUDIT(p,CORE(d));
}
constexpr bool fixtures() noexcept {
 constexpr PYRAMID p{
 {{{0,0,0}},{{2,0,0}},{{3,1,0}},{{1,3,0}},{{-1,1,0}}},
 {{1,1,3}},{{1,1,2,{{0,0,0}},{{1,0,0}}},
 {2,-1,2,{{0,0,0}},{{0,1,0}}}}};
 constexpr DATUM d[]{{1,{{1,2,3}}},{2,{{2,4,2}}},{3,{{3,6,1}}}};
 auto v=CORE(d);
 if(!v.valid||v.pop_den!=9||v.sample_den!=6)return false;
 if(v.pairwise.cell[0][0]!=6||v.pairwise.cell[0][1]!=12||
 v.pairwise.cell[0][2]!=-6||v.pairwise.cell[1][1]!=24||
 v.pairwise.cell[1][2]!=-12||v.pairwise.cell[2][2]!=6)return false;
 if(!NORTHSTAR(p,d).bond)return false;
 ++v.expanded.cell[0][1];if(AUDIT(p,v).bond)return false;
 constexpr DATUM duplicate[]{{1,{{0,0,0}}},{1,{{1,1,1}}}};
 if(NORTHSTAR(p,duplicate).point[2]!=STATE::NOT_EVALUATED)return false;
 auto bad=p;bad.foci.right.id=bad.foci.left.id;
 if(NORTHSTAR(bad,d).bond)return false;
 bad=p;bad.apex.axis[2]=0;
 return !NORTHSTAR(bad,d).bond;
}
static_assert(fixtures());
}
// Bounded integer covariance numerator; no quantum physics claim.
// AUDIT of caller-supplied matrices is structural only; use NORTHSTAR for recomputation.
