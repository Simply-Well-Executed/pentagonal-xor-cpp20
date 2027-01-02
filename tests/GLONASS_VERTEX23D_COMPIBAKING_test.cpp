// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_VERTEX23D_COMPIBAKING.hpp"
namespace C=GLONASS::VERTEX23D::COMPIBAKING;
namespace B=C::B;
namespace Y=C::Y;
static C::ATLAS atlas;
static B::FRAME source;
static C::PLANE plane;
int main(){
 C::PROFILE p{};
 if(!C::BAKE(p,atlas)||!C::RECONCILE(atlas,p))return 1;
 unsigned seen[64]{};
 for(unsigned y=0;y<8;++y)for(unsigned x=0;x<8;++x)++seen[C::THRESHOLD(x,y)];
 for(unsigned n:seen)if(n!=1)return 2;
 for(unsigned l=0;l<4;++l){
  unsigned n=B::M::LEVELS[l];
  unsigned sums[3]{};
  for(unsigned y=0;y<n;++y)for(unsigned x=0;x<n;++x){
   for(unsigned t=0;t<3;++t)sums[t]+=atlas.levels[l][t].cells[y][x].ink;
   if(atlas.levels[l][0].cells[y][x].ink>atlas.levels[l][1].cells[y][x].ink||
      atlas.levels[l][1].cells[y][x].ink>atlas.levels[l][2].cells[y][x].ink)return 3;
  }
  for(unsigned t=0;t<3;++t)if(sums[t]!=64*C::DENSITY(p,t))return 4;
 }
 B::T::CAMERA4 camera{};camera.camera.origin={0,-30,0};
 camera.camera.far_plane=100;camera.camera.projection=Y::PROJECTION::ORTHOGRAPHIC;
 camera.camera.horizontal=24;camera.camera.vertical=24;
 for(unsigned k=1;k<=5;++k){
  auto kind=static_cast<B::KIND>(k);auto baked=C::PREPARE(kind,p);
  B::CHOICE choice{1,2,100+k,1,kind,{}};
  if(!C::RECONCILE(baked,kind,p))return 5;
  for(unsigned n:B::M::LEVELS){
   auto receipt=B::RENDER(camera,choice,Y::ACCESS::AUTHORIZED,n,8ULL*baked.parts*n*n,source);
   if(!receipt.valid||!C::APPLY(atlas,baked,choice,Y::ACCESS::AUTHORIZED,source,plane)||plane.side!=n)return 6;
   unsigned count=0;
   for(unsigned y=0;y<n;++y)for(unsigned x=0;x<n;++x){
    auto a=source.pixels[y][x];auto b=plane.pixels[y][x];
    if(a.covered!=b.covered)return 7;
    if(a.covered){++count;if(b.value>65535||b.tone!=baked.tones[a.part][a.triangle]||a.object!=choice.object)return 8;}
   }
   if(count!=receipt.covered)return 9;
   if(C::APPLY(atlas,baked,choice,Y::ACCESS::DENIED,source,plane)||plane.side!=n)return 10;
  }
 }
 auto changed=p;changed.dark=49;
 if(C::RECONCILE(atlas,changed))return 11;
 ++atlas.levels[0][0].cells[0][0].ink;
 if(C::RECONCILE(atlas,p))return 12;
 if(!C::BAKE(p,atlas))return 13;
 auto b=C::PREPARE(B::KIND::SHARK,p);b.tones[0][0]=static_cast<C::TONE>(3);
 if(C::RECONCILE(b,B::KIND::SHARK,p))return 14;
 auto invalid=p;invalid.gray=65;if(C::BAKE(invalid,atlas)||!C::RECONCILE(atlas,p))return 15;
 return 0;
}
