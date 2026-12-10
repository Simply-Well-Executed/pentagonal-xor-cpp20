// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_VERTEX23D_REMSTAR.hpp"
namespace GLONASS::VERTEX23D::BONVOYAGE {
namespace R=RASTER23D;
namespace Y=YAGI;
namespace T=Y::TOURING;
namespace M=REMSTAR;
using I=Y::I;using U=Y::U;
enum class KIND:unsigned { UNCHOSEN=0,SHARK,SUNFLOWER,STARFISH,PROTONSTAR,PRETZEL };
inline constexpr unsigned MAX_PARTS=32;
struct PART { Y::POINT center{}; Y::POINT extent{}; R::COLOR color{}; };
struct MESH { PART parts[MAX_PARTS]{};unsigned count{}; };
constexpr bool ADD(MESH& m,Y::POINT c,Y::POINT e,R::COLOR color) noexcept {
 if(m.count>=MAX_PARTS||!Y::VALID(c)||!Y::VALID(e)||e.x<1||e.y<1||e.z<1||
 c.z<e.z||!R::VALID(color))return false;
 m.parts[m.count++]={c,e,color};return true;
}
// Each part is a closed, six-vertex octahedron. Integer extents are
// local model units. Parts may overlap; no welding or identity merging.
inline constexpr R::COLOR BLUE{12000,34000,54000},WHITE{57000,59000,60000},
 GOLD{63000,47000,8000},GREEN{9000,35000,11000},BROWN{34000,15000,5000},
 CORAL{63000,22000,13000},VIOLET{36000,22000,63000},CYAN{18000,59000,65000},
 CRUST{46000,24000,9000},SALT{65000,63000,58000};
constexpr MESH BUILD(KIND k) noexcept {
 MESH m{};
 switch(k){
 case KIND::SHARK:
  ADD(m,{0,0,5},{8,3,4},BLUE);ADD(m,{5,0,4},{5,3,2},WHITE);
  ADD(m,{-8,0,5},{4,2,2},BLUE);
  ADD(m,{-11,0,9},{2,1,4},BLUE);ADD(m,{-11,0,2},{2,1,2},BLUE);
  ADD(m,{0,0,9},{3,1,4},BLUE);
  ADD(m,{1,4,3},{4,4,1},BLUE);ADD(m,{1,-4,3},{4,4,1},BLUE);
  ADD(m,{5,2,6},{1,1,1},BROWN);ADD(m,{5,-2,6},{1,1,1},BROWN);break;
 case KIND::SUNFLOWER:{
  ADD(m,{0,0,4},{1,1,4},GREEN);ADD(m,{0,0,10},{3,1,3},BROWN);
  constexpr I ring[8][2]={{0,5},{4,4},{5,0},{4,-4},{0,-5},{-4,-4},{-5,0},{-4,4}};
  for(auto& p:ring)ADD(m,{p[0],0,10+p[1]},{2,1,2},GOLD);
  ADD(m,{-3,0,3},{3,1,1},GREEN);ADD(m,{3,0,5},{3,1,1},GREEN);break;}
 case KIND::STARFISH:{
  ADD(m,{0,0,2},{3,3,2},CORAL);
  constexpr I arms[5][2]={{0,6},{6,2},{4,-5},{-4,-5},{-6,2}};
  for(auto& p:arms){ADD(m,{p[0],p[1],1},{3,3,1},CORAL);}
  ADD(m,{0,0,4},{1,1,1},GOLD);break;}
 case KIND::PROTONSTAR:
  // Fictional luminous star ornament, not an astrophysical model.
  ADD(m,{0,0,6},{4,4,6},VIOLET);ADD(m,{0,0,6},{2,2,3},CYAN);
  ADD(m,{6,0,6},{3,1,1},CYAN);ADD(m,{-6,0,6},{3,1,1},CYAN);
  ADD(m,{0,6,6},{1,3,1},CYAN);ADD(m,{0,-6,6},{1,3,1},CYAN);
  ADD(m,{0,0,13},{1,1,3},CYAN);break;
 case KIND::PRETZEL:{
  // Two closed faceted loops plus crossed central strands.
  constexpr I loop[8][2]={{0,4},{3,3},{4,0},{3,-3},{0,-4},{-3,-3},{-4,0},{-3,3}};
  for(I side=-1;side<=1;side+=2)
   for(auto& p:loop)ADD(m,{side*4+p[0],0,6+p[1]},{2,2,2},CRUST);
  ADD(m,{0,0,2},{5,2,2},CRUST);
  ADD(m,{-2,0,5},{2,2,2},CRUST);ADD(m,{2,0,5},{2,2,2},CRUST);
  ADD(m,{-4,-1,10},{1,1,1},SALT);ADD(m,{4,-1,10},{1,1,1},SALT);
  ADD(m,{0,-2,3},{1,1,1},SALT);break;}
 default:break;
 }
 return m;
}
inline constexpr unsigned TRIANGLES[8][3]={{0,2,4},{2,1,4},{1,3,4},{3,0,4},{2,0,5},{1,2,5},{3,1,5},{0,3,5}};
constexpr bool VALID(const MESH& m) noexcept {
 if(!m.count||m.count>MAX_PARTS)return false;
 bool grounded=false;
 for(unsigned i=0;i<m.count;++i){
  auto p=m.parts[i];
  if(!Y::VALID(p.center)||!Y::VALID(p.extent)||p.extent.x<1||p.extent.y<1||p.extent.z<1||
     p.center.z<p.extent.z||!R::VALID(p.color))return false;
  if(p.center.z==p.extent.z)grounded=true;
 }
 return grounded;
}
struct CHOICE { U character{},yoyo{},object{},revision{}; KIND kind=KIND::UNCHOSEN; Y::POINT anchor{}; };
constexpr bool VALID(CHOICE c) noexcept {
 return c.character&&c.yoyo&&c.character!=c.yoyo&&Y::VALID(c.anchor)&&c.anchor.z==0&&
 ((c.kind==KIND::UNCHOSEN&&!c.object)||
 (c.object&&c.object!=c.character&&c.object!=c.yoyo&&VALID(BUILD(c.kind))));
}
// The caller must establish authority externally. No implied choice.
constexpr bool REPLACE(CHOICE& c,U actor,U expected_revision,U object,KIND kind,Y::POINT anchor,bool explicitly_chosen) noexcept {
 if(!explicitly_chosen||!VALID(c)||actor!=c.character||expected_revision!=c.revision||c.revision==~U(0))return false;
 CHOICE next{c.character,c.yoyo,object,c.revision+1,kind,anchor};
 if(!VALID(next))return false;c=next;return true;
}
constexpr bool VERTEX(const PART& p,unsigned index,Y::POINT anchor,Y::POINT& out) noexcept {
 if(index>=6||!Y::VALID(p.center)||!Y::VALID(p.extent)||!Y::VALID(anchor)||anchor.z!=0||
 p.extent.x<1||p.extent.y<1||p.extent.z<1||p.center.z<p.extent.z)return false;
 Y::POINT v{p.center.x+anchor.x,p.center.y+anchor.y,p.center.z};
 switch(index){case 0:v.x+=p.extent.x;break;case 1:v.x-=p.extent.x;break;
 case 2:v.y+=p.extent.y;break;case 3:v.y-=p.extent.y;break;
 case 4:v.z+=p.extent.z;break;case 5:v.z-=p.extent.z;break;}
 if(!Y::VALID(v)||v.z<0)return false;out=v;return true;
}
struct PIXEL { R::COLOR color{}; I depth{};unsigned part=MAX_PARTS,triangle=8; U object{};bool covered=false; };
struct FRAME { unsigned side{};PIXEL pixels[64][64]{}; };
struct RECEIPT { unsigned parts{},triangles{},degenerate{},covered{};U visits{};bool valid=false; };
inline RECEIPT RENDER(const T::CAMERA4& c,CHOICE choice,Y::ACCESS access,unsigned side,U budget,FRAME& out) noexcept {
 if(access!=Y::ACCESS::AUTHORIZED||!VALID(choice)||choice.kind==KIND::UNCHOSEN||
 !M::VALID_SIZE(side)||!Y::VALID(c.camera)||!T::RECONCILE(T::BUILD(c.frame)))return {};
 auto mesh=BUILD(choice.kind);if(!VALID(mesh)||8ULL*mesh.count*side*side>budget)return {};
 FRAME next{};next.side=side;RECEIPT result{mesh.count,0,0,0,0,true};
 for(unsigned part=0;part<mesh.count;++part){
  R::VERTEX v[6]{};
  for(unsigned i=0;i<6;++i){
   Y::POINT world{};if(!VERTEX(mesh.parts[part],i,choice.anchor,world))return {};
   auto q=T::CLASSIFY(c,world);auto s=T::PROJECT(c,world);
   if(q.status!=Y::VISIBILITY::INSIDE||s.awaits_projection||q.depth<=0||q.depth>1024*q.denominator)return {};
   I h=side*R::SUBPIXEL/2;
   v[i]={R::ROUND((s.x.numerator+s.x.denominator)*h,s.x.denominator),
         R::ROUND((s.y.denominator-s.y.numerator)*h,s.y.denominator),
         R::ROUND((c.camera.projection==Y::PROJECTION::PERSPECTIVE?q.denominator:q.depth)*1048576,
         c.camera.projection==Y::PROJECTION::PERSPECTIVE?q.depth:q.denominator)};
  }
  for(unsigned tri=0;tri<8;++tri){
   auto a=v[TRIANGLES[tri][0]],b=v[TRIANGLES[tri][1]],d=v[TRIANGLES[tri][2]];
   I area=R::EDGE(a,b,d.x,d.y);if(!area){++result.degenerate;continue;}
   if(area<0){auto swap=b;b=d;d=swap;area=-area;}++result.triangles;
   for(unsigned y=0;y<side;++y)for(unsigned x=0;x<side;++x){
    ++result.visits;I px=x*R::SUBPIXEL+R::SUBPIXEL/2,py=y*R::SUBPIXEL+R::SUBPIXEL/2;
    I wa=R::EDGE(b,d,px,py),wb=R::EDGE(d,a,px,py),wc=R::EDGE(a,b,px,py);
    if(!R::INSIDE(wa,b,d)||!R::INSIDE(wb,d,a)||!R::INSIDE(wc,a,b))continue;
    I depth=R::ROUND(wa*a.depth+wb*b.depth+wc*d.depth,area);auto& dst=next.pixels[y][x];
    bool nearer=c.camera.projection==Y::PROJECTION::PERSPECTIVE?depth>dst.depth:depth<dst.depth;
    if(!dst.covered||nearer){
     if(!dst.covered)++result.covered;
     dst={mesh.parts[part].color,depth,part,tri,choice.object,true};
    }
   }
  }
 }
 out=next;return result;
}
static_assert(VALID(BUILD(KIND::SHARK))&&VALID(BUILD(KIND::SUNFLOWER))&&VALID(BUILD(KIND::STARFISH))&&VALID(BUILD(KIND::PROTONSTAR))&&VALID(BUILD(KIND::PRETZEL)));
}
