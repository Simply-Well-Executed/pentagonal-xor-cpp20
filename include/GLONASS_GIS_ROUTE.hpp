// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_GIS_STATION.hpp"
// GIS/ROUTE/1: bounded exact integer planar geometry, not a CRS transformer.
namespace GLONASS::GIS::ROUTE {
using STATION::U32;
using STATION::U64;
using I64=long long;
inline constexpr I64 LIMIT=1000000000LL;
inline constexpr U32 MAX_VERTICES=256;
enum class Position:U32 {hold,outside,inside,boundary};
struct Frame {U32 srid{};U64 transform{},scale{};};
struct Point {I64 x{},y{};};
constexpr bool valid(Point p) noexcept {
 return p.x>=-LIMIT&&p.x<=LIMIT&&p.y>=-LIMIT&&p.y<=LIMIT;
}
constexpr bool same(Point a,Point b) noexcept {return a.x==b.x&&a.y==b.y;}
constexpr bool compatible(Frame a,Frame b) noexcept {
 return a.srid&&a.transform&&a.scale&&a.srid==b.srid&&a.transform==b.transform&&a.scale==b.scale;
}
// Differences <= 2e9; products <= 4e18; difference <= 8e18 < INT64_MAX.
constexpr I64 cross(Point a,Point b,Point p) noexcept {
 return (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x);
}
constexpr bool between(I64 a,I64 b,I64 x) noexcept {
 return (a<=x&&x<=b)||(b<=x&&x<=a);
}
constexpr bool on(Point a,Point b,Point p) noexcept {
 return cross(a,b,p)==0&&between(a.x,b.x,p.x)&&between(a.y,b.y,p.y);
}
constexpr bool opposite(I64 a,I64 b) noexcept {return (a<0&&b>0)||(a>0&&b<0);}
constexpr bool intersect(Point a,Point b,Point c,Point d) noexcept {
 return (opposite(cross(a,b,c),cross(a,b,d))&&opposite(cross(c,d,a),cross(c,d,b)))||
 on(a,b,c)||on(a,b,d)||on(c,d,a)||on(c,d,b);
}
struct Ring {const Point* vertices{};U32 count{};Frame frame{};};
constexpr bool valid_ring(Ring r) noexcept {
 if(!r.vertices||r.count<3||r.count>MAX_VERTICES||!compatible(r.frame,r.frame))return false;
 for(U32 i=0;i<r.count;++i)if(!valid(r.vertices[i]))return false;
 for(U32 i=0;i<r.count;++i){
  Point a=r.vertices[i],b=r.vertices[(i+1)%r.count],c=r.vertices[(i+2)%r.count];
  if(same(a,b)||(cross(a,b,c)==0&&(on(a,b,c)||on(b,c,a))))return false;
  for(U32 j=i+1;j<r.count;++j){
   if(j==i+1||(i==0&&j==r.count-1))continue;
   if(intersect(a,b,r.vertices[j],r.vertices[(j+1)%r.count]))return false;
  }
 }
 return true;
}
constexpr Position locate(Ring r,Point p,Frame frame) noexcept {
 if(!valid(p)||!compatible(r.frame,frame)||!valid_ring(r))return Position::hold;
 bool inside=false;
 for(U32 i=0;i<r.count;++i){
  Point a=r.vertices[i],b=r.vertices[(i+1)%r.count];
  if(on(a,b,p))return Position::boundary;
  if((a.y>p.y)!=(b.y>p.y)){
   I64 c=cross(a,b,p);
   if((b.y>a.y&&c>0)||(b.y<a.y&&c<0))inside=!inside;
  }
 }
 return inside?Position::inside:Position::outside;
}
// Single simple ring only. No holes, multipart, antimeridian or rounding claims.
// Results concern represented coordinates, not original physical position.
struct SpatialWitness {
 U64 point_record{},polygon_record{},point_revision{},polygon_revision{};
 Frame frame{};
 Position position=Position::hold;
 bool hydraulic_verified=false;
};
constexpr SpatialWitness qualify(Ring r,Point p,Frame frame,U64 pr,U64 gr,U64 pv,U64 gv) noexcept {
 SpatialWitness w{pr,gr,pv,gv,frame};
 if(pr&&gr&&pv&&gv)w.position=locate(r,p,frame);
 return w;
}
}
