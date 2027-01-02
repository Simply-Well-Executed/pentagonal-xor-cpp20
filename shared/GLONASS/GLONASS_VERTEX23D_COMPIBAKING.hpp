// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_VERTEX23D_BONVOYAGE.hpp"
namespace GLONASS::VERTEX23D::COMPIBAKING {
namespace B=BONVOYAGE;
namespace R=B::R;
namespace Y=B::Y;
using I=B::I;using U=B::U;
enum class TONE:unsigned { LIGHT=0,GRAY,DARK };
struct PROFILE { Y::POINT axis{1,-2,3}; unsigned light=8,gray=24,dark=48; };
constexpr bool VALID(PROFILE p) noexcept {
 return p.axis.x>=-16&&p.axis.x<=16&&p.axis.y>=-16&&p.axis.y<=16&&p.axis.z>=-16&&p.axis.z<=16&&
 (p.axis.x||p.axis.y||p.axis.z)&&p.light<=p.gray&&p.gray<=p.dark&&p.dark<=64;
}
// One 8x8 deterministic threshold lattice, nested across tone levels.
// Coarse cells contain exact ink counts from the finest 64x64 tile.
constexpr unsigned THRESHOLD(unsigned x,unsigned y) noexcept {
 unsigned rank=0;
 for(unsigned bit=0;bit<3;++bit){
  unsigned a=(x>>bit)&1U,b=(y>>bit)&1U;
  rank=4*rank+2*(a^b)+b;
 }
 return rank;
}
struct CELL { unsigned ink{},samples{}; };
struct MAP { CELL cells[64][64]{}; };
struct ATLAS { MAP levels[4][3]{}; PROFILE profile{}; bool ready=false; };
constexpr unsigned DENSITY(PROFILE p,unsigned t) noexcept {return t==0?p.light:t==1?p.gray:p.dark;}
inline bool BAKE(PROFILE p,ATLAS& out) noexcept {
 if(!VALID(p))return false;
 ATLAS next{};next.profile=p;
 for(unsigned t=0;t<3;++t){
  for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x)
   next.levels[3][t].cells[y][x]={THRESHOLD(x,y)<DENSITY(p,t)?1U:0U,1};
  for(unsigned l=3;l>0;--l){
   unsigned n=B::M::LEVELS[l-1];
   for(unsigned y=0;y<n;++y)for(unsigned x=0;x<n;++x){
    CELL sum{};
    for(unsigned j=0;j<2;++j)for(unsigned i=0;i<2;++i){
     auto c=next.levels[l][t].cells[2*y+j][2*x+i];sum.ink+=c.ink;sum.samples+=c.samples;
    }
    next.levels[l-1][t].cells[y][x]=sum;
   }
  }
 }
 next.ready=true;out=next;return true;
}
constexpr bool SAME(Y::POINT a,Y::POINT b) noexcept {return a.x==b.x&&a.y==b.y&&a.z==b.z;}
constexpr bool SAME(PROFILE a,PROFILE b) noexcept {
 return SAME(a.axis,b.axis)&&a.light==b.light&&a.gray==b.gray&&a.dark==b.dark;
}
inline bool RECONCILE(const ATLAS& a,PROFILE p) noexcept {
 if(!a.ready||!VALID(p)||!SAME(a.profile,p))return false;
 for(unsigned l=0;l<4;++l){
  unsigned n=B::M::LEVELS[l],k=64/n;
  for(unsigned t=0;t<3;++t)for(unsigned y=0;y<n;++y)for(unsigned x=0;x<n;++x){
   unsigned ink=0;
   for(unsigned j=0;j<k;++j)for(unsigned i=0;i<k;++i)
    if(THRESHOLD(x*k+i,y*k+j)<DENSITY(p,t))++ink;
   auto c=a.levels[l][t].cells[y][x];if(c.ink!=ink||c.samples!=k*k)return false;
  }
 }
 return true;
}
// Outward octahedral face normal proportional to the cross product.
// Signs follow BONVOYAGE's canonical triangle order; no square root.
constexpr TONE PRETZEL(const B::PART& p,unsigned tri,PROFILE profile) noexcept {
 if(tri>=8||!VALID(profile)||p.extent.x<1||p.extent.x>1000000||
 p.extent.y<1||p.extent.y>1000000||p.extent.z<1||p.extent.z>1000000)return TONE::GRAY;
 I nx=p.extent.y*p.extent.z,ny=p.extent.x*p.extent.z,nz=p.extent.x*p.extent.y;
 unsigned q=tri%4;
 if(q==1||q==2)nx=-nx;
 if(q==2||q==3)ny=-ny;
 if(tri>=4)nz=-nz;
 I dot=nx*profile.axis.x+ny*profile.axis.y+nz*profile.axis.z;
 I bound=p.extent.y*p.extent.z*(profile.axis.x<0?-profile.axis.x:profile.axis.x)+
 p.extent.x*p.extent.z*(profile.axis.y<0?-profile.axis.y:profile.axis.y)+
 p.extent.x*p.extent.y*(profile.axis.z<0?-profile.axis.z:profile.axis.z);
 return 3*dot>bound?TONE::LIGHT:3*dot< -bound?TONE::DARK:TONE::GRAY;
}
struct BAKED { B::KIND kind=B::KIND::UNCHOSEN; PROFILE profile{}; unsigned parts{}; TONE tones[B::MAX_PARTS][8]{};bool ready=false; };
constexpr BAKED PREPARE(B::KIND kind,PROFILE p) noexcept {
 if(!VALID(p))return {};
 auto m=B::BUILD(kind);if(!B::VALID(m))return {};
 BAKED b{};b.kind=kind;b.profile=p;b.parts=m.count;
 for(unsigned i=0;i<m.count;++i)for(unsigned t=0;t<8;++t)b.tones[i][t]=PRETZEL(m.parts[i],t,p);
 b.ready=true;return b;
}
constexpr bool RECONCILE(const BAKED& b,B::KIND kind,PROFILE p) noexcept {
 auto ref=PREPARE(kind,p);
 if(!b.ready||!ref.ready||b.kind!=kind||!SAME(b.profile,p)||b.parts!=ref.parts)return false;
 for(unsigned i=0;i<b.parts;++i)for(unsigned t=0;t<8;++t)if(b.tones[i][t]!=ref.tones[i][t])return false;
 return true;
}
// Source RGB and identity remain in the original frame. Output contains only
// a separate grayscale plane. Hatch phase is screen-aligned, not UV mapped.
struct SHADE { unsigned value{};TONE tone=TONE::GRAY;bool covered=false; };
struct PLANE {unsigned side{};SHADE pixels[64][64]{};};
inline bool APPLY(const ATLAS& a,const BAKED& b,B::CHOICE choice,Y::ACCESS access,
 const B::FRAME& source,PLANE& out) noexcept {
 if(access!=Y::ACCESS::AUTHORIZED||!B::VALID(choice)||!B::M::VALID_SIZE(source.side)||
 !RECONCILE(a,b.profile)||!RECONCILE(b,choice.kind,b.profile))return false;
 auto mesh=B::BUILD(choice.kind);
 unsigned l=0;while(B::M::LEVELS[l]!=source.side)++l;
 PLANE next{};next.side=source.side;
 for(unsigned y=0;y<source.side;++y)for(unsigned x=0;x<source.side;++x){
  auto p=source.pixels[y][x];if(!p.covered)continue;
  if(p.object!=choice.object||p.part>=b.parts||p.triangle>=8||p.depth<=0)return false;
  auto c=mesh.parts[p.part].color;
  if(p.color.r!=c.r||p.color.g!=c.g||p.color.b!=c.b)return false;
  auto tone=b.tones[p.part][p.triangle];auto cell=a.levels[l][static_cast<unsigned>(tone)].cells[y][x];
  next.pixels[y][x]={static_cast<unsigned>(R::ROUND(65535LL*(cell.samples-cell.ink),cell.samples)),tone,true};
 }
 out=next;return true;
}
static_assert(THRESHOLD(0,0)==0&&THRESHOLD(0,7)==63);
}
