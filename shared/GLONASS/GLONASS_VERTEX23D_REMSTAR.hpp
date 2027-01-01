// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_VERTEX23D_SPLENDID.hpp"
namespace GLONASS::VERTEX23D::REMSTAR {
namespace R=RASTER23D;
namespace Y=YAGI;
namespace T=Y::TOURING;
using U=Y::U;using I=Y::I;
enum class FORM:unsigned { REALISM=1,CHIBIFORM,SCISSORLICKINGOOD,REMSTAR };
struct CUSTODY {FORM form=FORM::REALISM;U character{},yoyo{},sprite{},revision{};};
constexpr bool VALID(CUSTODY c) noexcept {
 return static_cast<unsigned>(c.form)>=1&&static_cast<unsigned>(c.form)<=4&&c.character&&c.yoyo&&c.sprite&&c.revision&&c.character!=c.yoyo&&c.character!=c.sprite&&c.yoyo!=c.sprite;
}
inline constexpr unsigned LEVELS[4]={8,16,32,64};
constexpr bool VALID_SIZE(unsigned n) noexcept {return n==8||n==16||n==32||n==64;}
constexpr U COST(unsigned n) noexcept {return VALID_SIZE(n)?6ULL*n*n:0;}
struct LEERYGON {unsigned side=8; U budget=384;};
enum class JIG:unsigned {INVALID=1,ADVANCED,SCISSORLICKINGOOD,COMPLETE};
constexpr JIG EULER_JIG(LEERYGON& l) noexcept {
 if(!VALID_SIZE(l.side)||COST(l.side)>l.budget)return JIG::INVALID;
 if(l.side==64)return JIG::COMPLETE;
 if(COST(l.side*2)>l.budget)return JIG::SCISSORLICKINGOOD;
 l.side*=2;return JIG::ADVANCED;
}
// Same camera and source geometry at every resolution. Exact projection followed
// by explicit ties-to-odd quantization. No inherited framebuffer resampling.
struct FRAME {unsigned side{};R::FRAMEBUFFER data{};};
struct MEASURE {unsigned side{},covered{},triangles{},degenerate{};U visits{};bool valid=false;};
inline MEASURE RENDER(const T::CAMERA4& c,const R::INSTANCE& o,unsigned n,FRAME& out) noexcept {
 if(!VALID_SIZE(n)||o.access!=Y::ACCESS::AUTHORIZED||!Y::VALID(c.camera)||
 !T::RECONCILE(T::BUILD(c.frame))||!Y::VALID(o.origin)||o.scale<1||o.scale>1024)return {};
 R::VERTEX v[5]{};R::COLOR color[5]{};
 for(unsigned i=0;i<5;++i){
  auto g=R::G::VERTICES[i];
  Y::POINT p{o.origin.x+g.x*o.scale,o.origin.y+g.y*o.scale,o.origin.z+g.z*o.scale};
  auto q=T::CLASSIFY(c,p);auto s=T::PROJECT(c,p);
  if(q.status!=Y::VISIBILITY::INSIDE||s.awaits_projection||q.depth<=0||q.depth>1024*q.denominator)return {};
  I h=n*R::SUBPIXEL/2;
  v[i]={R::ROUND((s.x.numerator+s.x.denominator)*h,s.x.denominator),
        R::ROUND((s.y.denominator-s.y.numerator)*h,s.y.denominator),
        R::ROUND((c.camera.projection==Y::PROJECTION::PERSPECTIVE?q.denominator:q.depth)*1048576,
        c.camera.projection==Y::PROJECTION::PERSPECTIVE?q.depth:q.denominator)};
  auto m=R::CPU_SHADER(o.faces[i]);if(!m.valid)return {};
  color[i]={static_cast<unsigned>(R::ROUND(m.r.numerator,m.r.denominator)),static_cast<unsigned>(R::ROUND(m.g.numerator,m.g.denominator)),static_cast<unsigned>(R::ROUND(m.b.numerator,m.b.denominator))};
 }
 FRAME next{};next.side=n;MEASURE result{n,0,0,0,0,true};
 for(unsigned i=0;i<6;++i){
  auto t=R::G::TRIANGLES[i];auto a=v[t.a],b=v[t.b],d=v[t.c];I area=R::EDGE(a,b,d.x,d.y);
  if(!area){++result.degenerate;continue;}
  if(area<0){auto tmp=b;b=d;d=tmp;area=-area;}++result.triangles;
  for(unsigned y=0;y<n;++y)for(unsigned x=0;x<n;++x){
   ++result.visits;I px=x*R::SUBPIXEL+R::SUBPIXEL/2,py=y*R::SUBPIXEL+R::SUBPIXEL/2;
   I wa=R::EDGE(b,d,px,py),wb=R::EDGE(d,a,px,py),wc=R::EDGE(a,b,px,py);
   if(!R::INSIDE(wa,b,d)||!R::INSIDE(wb,d,a)||!R::INSIDE(wc,a,b))continue;
   I depth=R::ROUND(wa*a.depth+wb*b.depth+wc*d.depth,area);
   auto& dst=next.data.pixels[y][x];
   bool nearer=c.camera.projection==Y::PROJECTION::PERSPECTIVE?depth>dst.depth:depth<dst.depth;
   if(!dst.covered||nearer||(depth==dst.depth&&i<dst.triangle)){
    if(!dst.covered)++result.covered;
    dst={color[t.face],depth,t.face,i,true};
   }
  }
 }
 out=next;return result;
}
struct RESIDUAL {unsigned silhouette{},face{},denominator{};bool valid=false;};
inline RESIDUAL COMPARE(const FRAME& low,const FRAME& ref) noexcept {
 if(!VALID_SIZE(low.side)||ref.side!=64)return {};
 RESIDUAL r{0,0,4096,true};unsigned k=64/low.side;
 for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x){
  auto a=low.data.pixels[y/k][x/k],b=ref.data.pixels[y][x];
  if((a.covered&&(a.face>=5||a.triangle>=6||R::G::TRIANGLES[a.triangle].face!=a.face))||
     (b.covered&&(b.face>=5||b.triangle>=6||R::G::TRIANGLES[b.triangle].face!=b.face)))return {};
  if(a.covered!=b.covered)++r.silhouette;
  if(a.covered!=b.covered||(a.covered&&b.covered&&a.face!=b.face))++r.face;
 }
 return r;
}
struct ROW {MEASURE measurement{};RESIDUAL residual{};};
struct SELECTION {unsigned side{};CUSTODY custody{};bool awaits_qualification=true;};
constexpr SELECTION SELECT(const ROW (&rows)[4],U budget,unsigned max_sil,unsigned max_face,CUSTODY c) noexcept {
 if(!VALID(c)||max_sil>4096||max_face>4096)return {};
 for(unsigned i=0;i<4;++i){
  auto m=rows[i].measurement;auto r=rows[i].residual;
  if(!m.valid||m.side!=LEVELS[i]||m.covered>m.side*m.side||m.triangles>6||m.degenerate!=6-m.triangles||
     m.visits!=static_cast<U>(m.triangles)*m.side*m.side||!r.valid||r.denominator!=4096||r.silhouette>r.face||r.face>4096)return {};
 }
 if(rows[3].residual.face||rows[3].residual.silhouette)return {};
 for(unsigned i=0;i<4;++i)
  if(COST(LEVELS[i])<=budget&&rows[i].residual.silhouette<=max_sil&&rows[i].residual.face<=max_face)
   return {LEVELS[i],c,true};
 return {0,c,true};
}
static_assert(COST(8)==384&&COST(16)==1536&&COST(32)==6144&&COST(64)==24576);
}
