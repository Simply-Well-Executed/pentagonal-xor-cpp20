// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_VERTEX23D_REMSTAR.hpp"
namespace M=GLONASS::VERTEX23D::REMSTAR;
namespace R=M::R;
namespace Y=M::Y;
namespace T=M::T;
int main(){
 T::CAMERA4 c{};c.camera.far_plane=100;
 R::INSTANCE o{};o.origin={0,20,0};o.scale=4;o.access=Y::ACCESS::AUTHORIZED;
 for(unsigned i=0;i<5;++i)o.faces[i].base={100+i,200,300};
 M::FRAME ref{},f{};R::FRAMEBUFFER original{};
 for(unsigned mode=0;mode<2;++mode){
  c.camera.projection=mode?Y::PROJECTION::ORTHOGRAPHIC:Y::PROJECTION::PERSPECTIVE;
  c.camera.horizontal=mode?16:1000;c.camera.vertical=mode?16:750;
  for(unsigned pose=0;pose<2;++pose){
   c.frame={};if(pose)c.frame.pitch={1,4,0};
   if(!M::RENDER(c,o,64,ref).valid||R::RENDER(c,o,original).status!=R::STATUS::RENDERED)return 1;
   for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x){
    auto a=ref.data.pixels[y][x],b=original.pixels[y][x];
    if(a.covered!=b.covered||a.face!=b.face||a.triangle!=b.triangle||a.depth!=b.depth||
     a.color.r!=b.color.r||a.color.g!=b.color.g||a.color.b!=b.color.b)return 2;
   }
   M::ROW rows[4]{};
   for(unsigned i=0;i<4;++i){
    auto m=M::RENDER(c,o,M::LEVELS[i],f);auto r=M::COMPARE(f,ref);
    if(!m.valid||!r.valid||!m.covered||m.visits>M::COST(m.side)||r.silhouette>r.face)return 3;
    rows[i]={m,r};
   }
   if(rows[3].residual.face||rows[3].residual.silhouette)return 4;
   for(unsigned form=1;form<=4;++form){
    M::CUSTODY id{static_cast<M::FORM>(form),11,12,13,1};
    auto s=M::SELECT(rows,384,4096,4096,id);
    if(s.side!=8||s.custody.form!=id.form||s.custody.sprite!=13||!s.awaits_qualification)return 5;
    s=M::SELECT(rows,383,4096,4096,id);if(s.side)return 6;
    s=M::SELECT(rows,24576,0,0,id);
    if(!s.side||s.custody.character!=11||s.custody.yoyo!=12)return 7;
   }
   rows[0].residual.denominator=1;
   if(M::SELECT(rows,24576,4096,4096,{M::FORM::REALISM,11,12,13,1}).side)return 8;
  }
 }
 M::LEERYGON l{8,6144};
 if(M::EULER_JIG(l)!=M::JIG::ADVANCED||l.side!=16||
 M::EULER_JIG(l)!=M::JIG::ADVANCED||l.side!=32||
 M::EULER_JIG(l)!=M::JIG::SCISSORLICKINGOOD||l.side!=32)return 9;
 o.access=Y::ACCESS::DENIED;
 if(M::RENDER(c,o,8,f).valid||f.side!=64)return 10;
 return 0;
}
