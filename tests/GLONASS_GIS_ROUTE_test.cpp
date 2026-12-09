// SPDX-License-Identifier: 0BSD
#include "../include/GLONASS_GIS_ROUTE.hpp"
namespace R=GLONASS::GIS::ROUTE;
// Independent rectangular oracle; no production cross/ray predicates.
constexpr R::Position rectangle(R::Point p) noexcept {
 if(p.x<0||p.x>10||p.y<0||p.y>10)return R::Position::outside;
 if(p.x==0||p.x==10||p.y==0||p.y==10)return R::Position::boundary;
 return R::Position::inside;
}
constexpr bool fixtures(){
 constexpr R::Frame f{2229,1,1};
 constexpr R::Point square[]={{0,0},{10,0},{10,10},{0,10}};
 constexpr R::Point reverse[]={{0,10},{10,10},{10,0},{0,0}};
 R::Ring a{square,4,f},b{reverse,4,f};
 for(R::I64 x=-1;x<=11;++x)for(R::I64 y=-1;y<=11;++y){
  R::Point p{x,y};auto expected=rectangle(p);
  if(R::locate(a,p,f)!=expected||R::locate(b,p,f)!=expected)return false;
 }
 constexpr R::Point concave[]={{0,0},{10,0},{10,4},{4,4},{4,10},{0,10}};
 R::Ring c{concave,6,f};
 if(R::locate(c,{2,8},f)!=R::Position::inside||R::locate(c,{8,8},f)!=R::Position::outside||R::locate(c,{4,4},f)!=R::Position::boundary)return false;
 constexpr R::Point bow[]={{0,0},{10,10},{0,10},{10,0}};
 constexpr R::Point flat[]={{0,0},{1,0},{2,0}};
 constexpr R::Point repeat[]={{0,0},{10,0},{10,0},{0,10}};
 constexpr R::Point backtrack[]={{0,0},{10,0},{5,0},{5,10},{0,10}};
 if(R::valid_ring({bow,4,f})||R::valid_ring({flat,3,f})||R::valid_ring({repeat,4,f})||R::valid_ring({backtrack,5,f}))return false;
 if(R::locate(a,{1,1},{4326,1,1})!=R::Position::hold||R::locate(a,{1,1},{2229,2,1})!=R::Position::hold||R::locate(a,{1,1},{2229,1,2})!=R::Position::hold)return false;
 if(R::locate(a,{R::LIMIT+1,0},f)!=R::Position::hold||R::valid_ring({nullptr,4,f})||R::valid_ring({square,257,f}))return false;
 constexpr R::Point big[]={{-R::LIMIT,-R::LIMIT},{R::LIMIT,-R::LIMIT},{R::LIMIT,R::LIMIT},{-R::LIMIT,R::LIMIT}};
 if(R::locate({big,4,f},{0,0},f)!=R::Position::inside)return false;
 auto w=R::qualify(a,{2,2},f,1,2,3,4);
 return w.position==R::Position::inside&&!w.hydraulic_verified&&R::qualify(a,{2,2},f,0,2,3,4).position==R::Position::hold;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
