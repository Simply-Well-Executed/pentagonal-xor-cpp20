// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_RASTER_PIPELINE.hpp"
#include "GLONASS_UNICORN_ECOPTIC_MAGISCALE.hpp"
namespace GLONASS::UNICORN::SHADERS {
namespace H=::GLONASS::UNICORN::HAODA;
// Flat replacement only: reuse coverage, never assume asymmetric material
// or lighting is symmetric. Tile sample centers match reference raster.
struct BALLOON {SHAPE shape{};PIXEL ink{},background{};U revision{};};
struct WITNESS {RECEIPT raster{};unsigned evaluated{},reused{};};
constexpr REGION mod2(const SHAPE& s,I x,I z) noexcept {
 if(!valid(s)||s.mod!=2||x< -1024||x>1024||z< -1024||z>1024)return REGION::HOLD;
 if(s.a!=s.b){SCALAR v{};return prepare(s,v)?classify(v,x,z):REGION::HOLD;}
 I dx=x-s.cx,dz=z-s.cz;
 U a=U(dx<0?-dx:dx),b=U(dz<0?-dz:dz);
 if(a>s.a||b>s.b)return REGION::EXTERIOR;
 U aa=a*a,bb=b*b,rr=s.a*s.a;
 U lhs=aa*aa+bb*bb,rhs=rr*rr; // bounded by 2^45
 return lhs<rhs?REGION::INTERIOR:lhs==rhs?REGION::BOUNDARY:REGION::EXTERIOR;
}
constexpr bool pixel_equal(PIXEL a,PIXEL b) noexcept {
 return a.r==b.r&&a.g==b.g&&a.b==b.b&&a.a==b.a;
}
// Earliest representative of each absolute displacement along each axis.
// Cartesian products give at most four samples per orbit, including axes,
// off-center and clipped tiles. Coverage mask is independent of pixel color.
constexpr bool render(const BALLOON& b,I x,I z,TILE& out,WITNESS& receipt) noexcept {
 if(!b.revision||x< -1024||x>961||z< -1024||z>961)return false;
 SCALAR s{};if(!prepare(b.shape,s))return false;
 unsigned rx[32]{},rz[32]{};U ax[32]{},az[32]{};
 for(unsigned i=0;i<32;++i){
  I dx=x+I(2*i+1)-b.shape.cx,dz=z+I(2*i+1)-b.shape.cz;
  ax[i]=U(dx<0?-dx:dx);az[i]=U(dz<0?-dz:dz);rx[i]=rz[i]=i;
  for(unsigned j=0;j<i;++j)if(ax[j]==ax[i]){rx[i]=j;break;}
  for(unsigned j=0;j<i;++j)if(az[j]==az[i]){rz[i]=j;break;}
 }
 TILE t{};unsigned mask[32]{};
 WITNESS w{{b.shape.record,b.shape.source,b.revision,x,z,0,0},0,0};
 for(unsigned j=0;j<32;++j)for(unsigned i=0;i<32;++i){
  bool hit;
  if(rx[i]==i&&rz[j]==j){
   auto c=b.shape.mod==2&&b.shape.a==b.shape.b?
    mod2(b.shape,x+I(2*i+1),z+I(2*j+1)):classify(s,x+I(2*i+1),z+I(2*j+1));
   if(c==REGION::HOLD)return false;
   hit=c!=REGION::EXTERIOR;++w.evaluated;
  }else{hit=(mask[rz[j]]&(1U<<rx[i]))!=0;++w.reused;}
  if(hit){mask[j]|=1U<<i;++w.raster.covered;}
  t.pixel[j][i]=hit?b.ink:b.background;++w.raster.samples;
 }
 out=t;receipt=w;return true;
}
// Explicit RGBA byte order, two pixels per 64-bit HAODA word.
constexpr U rgba(PIXEL p) noexcept {return U(p.r)|(U(p.g)<<8)|(U(p.b)<<16)|(U(p.a)<<24);}
constexpr void pack(const TILE& t,H::PAGE& out) noexcept {
 H::PAGE p{};
 for(unsigned j=0;j<32;++j)for(unsigned i=0;i<32;i+=2)
  p.word[j*16+i/2]=rgba(t.pixel[j][i])|(rgba(t.pixel[j][i+1])<<32);
 out=p;
}
// Bounded batch of independent tiles: caller must account for storage.
// No implicit overlap blending or device execution.
struct JOB {BALLOON balloon{};I x{},z{};};
template<unsigned N> bool batch(const JOB (&jobs)[N],unsigned count,H::PAGE (&pages)[N],WITNESS (&receipts)[N]) noexcept {
 static_assert(N>=1&&N<=64);
 if(!count||count>N)return false;
 H::PAGE staged[N]{};WITNESS witnesses[N]{};
 for(unsigned i=0;i<count;++i){
  TILE t{};if(!render(jobs[i].balloon,jobs[i].x,jobs[i].z,t,witnesses[i]))return false;
  pack(t,staged[i]);
 }
 for(unsigned i=0;i<count;++i){pages[i]=staged[i];receipts[i]=witnesses[i];}
 return true;
}
inline bool regression() noexcept {
 for(unsigned m=1;m<=12;++m){
  BALLOON b{{0,0,21,21,m,1,2},{7,8,9,255},{},1};
  TILE a{},c{};RECEIPT r{};WITNESS w{};
  if(!raster(b.shape,-32,-32,b.ink,b.background,1,a,r)||!render(b,-32,-32,c,w)||
   w.evaluated!=256||w.reused!=768||w.raster.covered!=r.covered)return false;
  for(unsigned j=0;j<32;++j)for(unsigned i=0;i<32;++i)if(!pixel_equal(a.pixel[j][i],c.pixel[j][i]))return false;
 }
 BALLOON b{{1,3,10,14,2,1,2},{1,2,3,4},{1,2,3,4},1};
 TILE a{},c{};RECEIPT r{};WITNESS w{};
 if(!raster(b.shape,-12,-10,b.ink,b.background,1,a,r)||!render(b,-12,-10,c,w)||w.raster.covered!=r.covered)return false;
 H::PAGE p{};pack(c,p);if(p.word[0]!=(rgba(b.ink)|(rgba(b.ink)<<32)))return false;
 JOB jobs[2]{{b,-12,-10},{b,-12,-10}};H::PAGE pages[2]{};WITNESS receipts[2]{};
 jobs[1].balloon.revision=0;pages[0].word[0]=17;
 if(batch(jobs,2,pages,receipts)||pages[0].word[0]!=17)return false;
 jobs[1].balloon.revision=1;
 return batch(jobs,2,pages,receipts)&&H::equal(pages[0],pages[1]);
}
inline constexpr bool NATIVE_QUALIFIED=false,GPU_PARITY_VERIFIED=false,PERFORMANCE_MEASURED=false,RELEASE_HOLD=true;
}
