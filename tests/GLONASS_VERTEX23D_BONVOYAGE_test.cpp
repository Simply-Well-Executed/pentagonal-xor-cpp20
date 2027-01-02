// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_VERTEX23D_BONVOYAGE.hpp"
namespace B=GLONASS::VERTEX23D::BONVOYAGE;
namespace Y=B::Y;
namespace T=B::T;
int main(){
 T::CAMERA4 camera{};camera.camera.origin={0,-30,0};
 camera.camera.far_plane=100;
 camera.camera.projection=Y::PROJECTION::ORTHOGRAPHIC;
 camera.camera.horizontal=24;camera.camera.vertical=24;
 B::FRAME frame{};
 B::CHOICE choice{1,2,0,0,B::KIND::UNCHOSEN,{}};
 if(!B::VALID(choice))return 1;
 for(unsigned k=1;k<=5;++k){
  auto kind=static_cast<B::KIND>(k);auto mesh=B::BUILD(kind);
  if(!B::VALID(mesh))return 2;
  bool contact=false;
  for(unsigned p=0;p<mesh.count;++p)for(unsigned j=0;j<6;++j){
   Y::POINT v{};if(!B::VERTEX(mesh.parts[p],j,{},v)||v.z<0)return 3;
   if(!v.z)contact=true;
  }
  if(!contact)return 4;
  auto rev=choice.revision;
  if(B::REPLACE(choice,1,rev,100+k,kind,{},false)||choice.revision!=rev)return 5;
  if(B::REPLACE(choice,2,rev,100+k,kind,{},true)||choice.revision!=rev)return 6;
  if(!B::REPLACE(choice,1,rev,100+k,kind,{},true)||choice.character!=1||choice.yoyo!=2)return 7;
  for(unsigned n:B::M::LEVELS){
   auto budget=8ULL*mesh.count*n*n;
   auto r=B::RENDER(camera,choice,Y::ACCESS::AUTHORIZED,n,budget,frame);
   if(!r.valid||!r.covered||r.parts!=mesh.count||r.triangles+r.degenerate!=8*mesh.count||
      r.visits>budget||frame.side!=n)return 8;
   unsigned count=0;
   for(unsigned y=0;y<n;++y)for(unsigned x=0;x<n;++x){
    auto p=frame.pixels[y][x];if(!p.covered)continue;++count;
    if(p.object!=choice.object||p.part>=mesh.count||p.triangle>=8||p.depth<=0)return 9;
   }
   if(count!=r.covered)return 10;
   if(B::RENDER(camera,choice,Y::ACCESS::AUTHORIZED,n,budget-1,frame).valid||frame.side!=n)return 11;
  }
 }
 auto rev=choice.revision;
 if(B::REPLACE(choice,1,rev,1,B::KIND::SHARK,{},true)||choice.revision!=rev)return 12;
 if(B::REPLACE(choice,1,rev,99,B::KIND::SHARK,{0,0,1},true)||choice.revision!=rev)return 13;
 if(B::RENDER(camera,choice,Y::ACCESS::DENIED,8,9999999,frame).valid||frame.side!=64)return 14;
 if(!B::REPLACE(choice,1,rev,0,B::KIND::UNCHOSEN,{},true)||choice.object||choice.character!=1)return 15;
 if(B::RENDER(camera,choice,Y::ACCESS::AUTHORIZED,8,9999999,frame).valid)return 16;
 return 0;
}
