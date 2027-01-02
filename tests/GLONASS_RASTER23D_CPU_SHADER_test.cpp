// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RASTER23D_CPU_SHADER.hpp"
namespace R=GLONASS::VERTEX23D::RASTER23D;
namespace Y=R::Y;
namespace T=R::T;
bool VERIFY(const R::FRAMEBUFFER& f,R::RECEIPT r) noexcept {
 unsigned count=0;
 for(unsigned y=0;y<R::HEIGHT;++y)for(unsigned x=0;x<R::WIDTH;++x){
  const auto& p=f.pixels[y][x];
  if(!p.covered)continue;
  ++count;
  if(p.face>=5||p.triangle>=6||R::G::TRIANGLES[p.triangle].face!=p.face||
     p.color.r!=100+p.face||p.color.g!=200||p.color.b!=300||p.depth<=0)return false;
 }
 return r.status==R::STATUS::RENDERED&&r.triangles+r.degenerate==6&&count==r.covered&&count>0;
}
bool SAME(const R::FRAMEBUFFER& a,const R::FRAMEBUFFER& b) noexcept {
 for(unsigned y=0;y<R::HEIGHT;++y)for(unsigned x=0;x<R::WIDTH;++x){
  auto p=a.pixels[y][x],q=b.pixels[y][x];
  if(p.covered!=q.covered||p.depth!=q.depth||p.face!=q.face||p.triangle!=q.triangle||
     p.color.r!=q.color.r||p.color.g!=q.color.g||p.color.b!=q.color.b)return false;
 }
 return true;
}
int main(){
 T::CAMERA4 c{};c.camera.far_plane=100;
 R::INSTANCE o{};o.origin={0,20,0};o.scale=4;o.access=Y::ACCESS::AUTHORIZED;
 for(unsigned i=0;i<5;++i)o.faces[i].base={100+i,200,300};
 R::FRAMEBUFFER f{},original{},other{};
 auto r=R::RENDER(c,o,f);if(!VERIFY(f,r))return 1;
 original=f;
 c.camera.projection=Y::PROJECTION::ORTHOGRAPHIC;c.camera.horizontal=16;c.camera.vertical=16;
 r=R::RENDER(c,o,f);if(!VERIFY(f,r))return 2;
 c.camera.projection=Y::PROJECTION::PERSPECTIVE;c.camera.horizontal=1000;c.camera.vertical=750;
 T::PBI tour{};tour.count=2;tour.keys[1].pitch={1,4,0};
 if(!T::STEP(tour,false))return 3;c.frame=tour.keys[tour.index];
 r=R::RENDER(c,o,other);if(!VERIFY(other,r)||SAME(original,other))return 4;
 if(!T::STEP(tour,true))return 5;c.frame=tour.keys[tour.index];
 r=R::RENDER(c,o,f);if(!VERIFY(f,r)||!SAME(original,f))return 6;
 o.access=Y::ACCESS::DENIED;
 if(R::RENDER(c,o,f).status!=R::STATUS::HOLD||!SAME(original,f))return 7;
 o.access=Y::ACCESS::AUTHORIZED;o.origin={0,1,0};
 if(R::RENDER(c,o,f).status!=R::STATUS::CLIPPING_REQUIRED||!SAME(original,f))return 8;
 o.origin={0,20,0};o.faces[0].base={65535,0,0};o.faces[0].gain_n=2;
 if(R::RENDER(c,o,f).status!=R::STATUS::INVALID||!SAME(original,f))return 9;
 auto s=R::CPU_SHADER({{101,100,100},{100,100,100},9,5});
 if(!s.valid||s.r.numerator!=509||s.r.denominator!=5)return 10;
 // Shared diagonal has exactly one owner under the top-left convention.
 R::VERTEX a{0,0,1},b{16,0,1},d{16,16,1};
 if(R::INSIDE(0,a,d)==R::INSIDE(0,d,a)||R::EDGE(a,b,8,8)!=128)return 11;
 return 0;
}
