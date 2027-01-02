// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_VERTEX23D_FREE_AXIS.hpp"
namespace GLONASS::VERTEX23D::RASTER23D {
namespace Y=YAGI;
namespace T=Y::TOURING;
using I=Y::I;
using G=Y::GEOMETRY;
inline constexpr unsigned WIDTH=64,HEIGHT=64;
inline constexpr I SUBPIXEL=16, DEPTH_SCALE=1024;
// Bounded quantization uses nearest, ties to odd; no silent integer truncation.
constexpr I ROUND(I n,I d) noexcept {
 I q=n/d,r=n%d;if(r<0)r=-r;
 if(r>d-r||(r==d-r&&q%2==0))q+=n<0?-1:1;
 return q;
}
struct COLOR { unsigned r{},g{},b{}; };
constexpr bool VALID(COLOR c) noexcept {return c.r<=65535&&c.g<=65535&&c.b<=65535;}
struct MATERIAL { COLOR base{},baseline{}; I gain_n=1,gain_d=1; };
struct SHADING { Y::RATIO r{},g{},b{}; bool valid=false; };
constexpr SHADING CPU_SHADER(MATERIAL m) noexcept {
 if(!VALID(m.base)||!VALID(m.baseline))return {};
 auto r=Y::GAIN(m.base.r,m.baseline.r,m.gain_n,m.gain_d);
 auto g=Y::GAIN(m.base.g,m.baseline.g,m.gain_n,m.gain_d);
 auto b=Y::GAIN(m.base.b,m.baseline.b,m.gain_n,m.gain_d);
 if(r.awaits_admission||g.awaits_admission||b.awaits_admission)return {};
 return {r.value,g.value,b.value,true};
}
struct PIXEL { COLOR color{}; I depth{}; unsigned face=5,triangle=6; bool covered=false; };
struct FRAMEBUFFER { PIXEL pixels[HEIGHT][WIDTH]{}; };
struct INSTANCE { Y::POINT origin{}; I scale=1; MATERIAL faces[5]{}; Y::ACCESS access=Y::ACCESS::UNKNOWN; };
enum class STATUS:unsigned { HOLD=1,RENDERED,INVALID,CLIPPING_REQUIRED };
struct RECEIPT { STATUS status=STATUS::HOLD; unsigned triangles{},degenerate{},covered{}; };
struct VERTEX { I x{},y{},depth{}; };
// Screen conversion occurs only after the exact frustum test.
// Limit depth to 1024 world units to bound all edge/depth products.
constexpr bool PROJECT(const T::CAMERA4& c,Y::POINT p,VERTEX& out) noexcept {
 auto v=T::CLASSIFY(c,p);auto s=T::PROJECT(c,p);
 if(v.status!=Y::VISIBILITY::INSIDE||s.awaits_projection||v.depth<=0||
 v.depth>1024*v.denominator)return false;
 // screen numerator bounded by denominator; denominator <= 32768*1024*1000000.
 // Multiplication by 512 remains within signed 64-bit.
 out={ROUND((s.x.numerator+s.x.denominator)*(WIDTH*SUBPIXEL/2),s.x.denominator),
 ROUND((s.y.denominator-s.y.numerator)*(HEIGHT*SUBPIXEL/2),s.y.denominator),
 ROUND((c.camera.projection==Y::PROJECTION::PERSPECTIVE?v.denominator:v.depth)*DEPTH_SCALE*1024,
 c.camera.projection==Y::PROJECTION::PERSPECTIVE?v.depth:v.denominator)};
 return true;
}
constexpr I EDGE(VERTEX a,VERTEX b,I x,I y) noexcept {
 return (b.x-a.x)*(y-a.y)-(b.y-a.y)*(x-a.x);
}
constexpr bool TOP_LEFT(VERTEX a,VERTEX b) noexcept {
 return b.y<a.y||(b.y==a.y&&b.x>a.x);
}
constexpr bool INSIDE(I e,VERTEX a,VERTEX b) noexcept {return e>0||(e==0&&TOP_LEFT(a,b));}
constexpr RECEIPT RENDER(const T::CAMERA4& c,const INSTANCE& object,FRAMEBUFFER& out) noexcept {
 if(object.access!=Y::ACCESS::AUTHORIZED)return {};
 if(!Y::VALID(c.camera)||!T::RECONCILE(T::BUILD(c.frame))||!Y::VALID(object.origin)||
 object.scale<1||object.scale>1024||!G::VALID())return {STATUS::INVALID};
 VERTEX v[5]{};
 COLOR colors[5]{};
 for(unsigned i=0;i<5;++i){
  auto p=G::VERTICES[i];
  Y::POINT world{object.origin.x+p.x*object.scale,object.origin.y+p.y*object.scale,object.origin.z+p.z*object.scale};
  if(!Y::VALID(world))return {STATUS::INVALID};
  if(!PROJECT(c,world,v[i]))return {STATUS::CLIPPING_REQUIRED};
  auto s=CPU_SHADER(object.faces[i]);if(!s.valid)return {STATUS::INVALID};
  colors[i]={static_cast<unsigned>(ROUND(s.r.numerator,s.r.denominator)),static_cast<unsigned>(ROUND(s.g.numerator,s.g.denominator)),static_cast<unsigned>(ROUND(s.b.numerator,s.b.denominator))};
 }
 // All validation precedes output mutation. One-object frame, two-sided triangles.
 FRAMEBUFFER next{};RECEIPT result{STATUS::RENDERED};
 for(unsigned i=0;i<6;++i){
  auto t=G::TRIANGLES[i];auto a=v[t.a],b=v[t.b],d=v[t.c];
  I area=EDGE(a,b,d.x,d.y);
  if(!area){++result.degenerate;continue;}
  if(area<0){auto swap=b;b=d;d=swap;area=-area;}
  ++result.triangles;
  for(unsigned y=0;y<HEIGHT;++y)for(unsigned x=0;x<WIDTH;++x){
   I px=x*SUBPIXEL+SUBPIXEL/2,py=y*SUBPIXEL+SUBPIXEL/2;
   I wa=EDGE(b,d,px,py),wb=EDGE(d,a,px,py),wc=EDGE(a,b,px,py);
   if(!INSIDE(wa,b,d)||!INSIDE(wb,d,a)||!INSIDE(wc,a,b))continue;
   I depth=ROUND(wa*a.depth+wb*b.depth+wc*d.depth,area);
   auto& dst=next.pixels[y][x];
   bool nearer=c.camera.projection==Y::PROJECTION::PERSPECTIVE?depth>dst.depth:depth<dst.depth;
   if(!dst.covered||nearer||(depth==dst.depth&&i<dst.triangle)){
    if(!dst.covered)++result.covered;
    dst={colors[t.face],depth,t.face,i,true};
   }
  }
 }
 out=next;return result;
}
static_assert(ROUND(5,2)==3&&ROUND(7,2)==3&&ROUND(-5,2)==-3&&ROUND(-7,2)==-3);
}
