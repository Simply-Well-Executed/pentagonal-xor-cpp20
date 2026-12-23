// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS_BUILT_ENGINEERING_FATHOMS.hpp"
namespace F=PRINTEXAS::BUILT_ENGINEERING_FATHOMS;
namespace G=F::G;namespace T=F::T;
using U=G::U;
constexpr bool small() noexcept {
 F::HOUSE h{};F::MANSION m{};F::NESTED n{};
 return F::house(4,h)&&h.built==3&&h.garden==1&&
 F::mansion(4,m)&&m.house==1&&m.garden==3&&
 F::nested(16,n)&&n.inside.built==3&&n.inside.garden==1&&n.outer_garden==12;
}
static_assert(small());
static_assert(G::capacity(G::LEVEL::FLAT)==128&&G::capacity(G::LEVEL::HOUSE)==16384&&G::capacity(G::LEVEL::MANSION)==2097152);
// Separate enumeration of allocation slots, not a call to the model.
bool accounting() noexcept {
 for(U t=0;t<=1024;++t){
  F::HOUSE h{99,99};F::MANSION m{99,99};F::NESTED n{{99,99},99};
  if(F::house(t,h)!=(t!=0&&t%4==0)||F::mansion(t,m)!=(t!=0&&t%4==0)||
   F::nested(t,n)!=(t!=0&&t%16==0))return false;
  if(t&&t%4==0){U a=0,b=0;for(U j=0;j<t;++j){if(j%4==0)++a;else ++b;}
   if(h.built!=b||h.garden!=a||m.house!=a||m.garden!=b)return false;}
  else if(h.built!=99||m.house!=99)return false;
  if(t&&t%16==0){U built=0,inner=0,outer=0;
   for(U j=0;j<t;++j){if(j%16<3)++built;else if(j%16==3)++inner;else ++outer;}
   if(n.inside.built!=built||n.inside.garden!=inner||n.outer_garden!=outer)return false;
  }else if(n.outer_garden!=99)return false;
 }
 F::NESTED n{};const U max=~U{0}-15;
 return F::nested(max,n)&&n.inside.built+n.inside.garden+n.outer_garden==max&&!F::nested(~U{0},n);
}
bool coordinates() noexcept {
 const G::LEVEL levels[]={G::LEVEL::FLAT,G::LEVEL::HOUSE,G::LEVEL::MANSION};
 for(unsigned rows=2;rows<=64;rows*=2){
  const unsigned cols=128/rows;F::FRAME frame{19,{rows,cols}};
  for(auto level:levels){
   unsigned count[4]{};
   const unsigned cap=G::capacity(level);
   // First and last complete layers at every capacity, then full mansion below.
   for(unsigned layer=0;layer<2;++layer)for(unsigned room=0;room<128;++room){
    const unsigned index=(layer?cap-128:0)+room;G::Vec9a v{0,0,0,8,9,10,11,12,13};
    if(!G::coordinate(level,index,v))return false;
    F::VIEW view{};if(!F::scan(frame,level,v,view)||!F::validate(frame,level,v,view))return false;
    const unsigned row=room/cols,col=room%cols;
    const unsigned q=row<rows/2?(col>=cols/2?1:2):(col<cols/2?3:4);
    ++count[q-1];
    // Independent diagonal oracle: compare distances from nearest outside edges.
    const unsigned edge_x=(col<cols/2?col:cols-1-col)*2+1;
    const unsigned edge_y=(row<rows/2?row:rows-1-row)*2+1;
    const unsigned dx=edge_x*rows,dy=edge_y*cols;
    const auto sector=dx==dy?F::SECTOR::DIAGONAL:dx<dy?(col<cols/2?F::SECTOR::WEST:F::SECTOR::EAST):(row<rows/2?F::SECTOR::NORTH:F::SECTOR::SOUTH);
    if(view.canonical!=index||unsigned(view.quadrant)!=q||view.sector!=sector||
       view.row!=row||view.column!=col||!F::same(view.source,v))return false;
    auto bad=view;bad.source.seal++;if(F::validate(frame,level,v,bad))return false;
    bad=view;bad.canonical^=1;if(F::validate(frame,level,v,bad))return false;
   }
   for(unsigned k:count)if(k!=64)return false;
  }
 }
 const F::FRAME frame{19,{8,16}};
 for(unsigned wing=0;wing<128;++wing)for(unsigned floor=0;floor<128;++floor)for(unsigned room=0;room<128;++room){
  G::Vec9a v{room,floor,wing,8,9,10,11,12,13};F::VIEW view{};
  if(!F::scan(frame,G::LEVEL::MANSION,v,view)||view.canonical!=wing*16384+floor*128+room||
   !F::same(view.source,v))return false;
 }
 F::VIEW sentinel{};sentinel.frame=99;G::Vec9a v{};
 return !F::scan({0,{8,16}},G::LEVEL::FLAT,v,sentinel)&&
 !F::scan({1,{1,128}},G::LEVEL::FLAT,v,sentinel)&&sentinel.frame==99;
}
bool verify(const T::RECORD& r,const T::BINDING& b,void*) noexcept {
 return r.room==5&&r.floor==6&&r.wing.size==1&&r.wing.bytes[0]=='W'&&b.wing==7&&
 r.serial==8&&r.source.id==9&&r.revision.size==1&&r.revision.bytes[0]=='R'&&b.revision==10&&
 r.length==11&&r.kind.id==12&&r.seal.id==13;
}
bool typed() noexcept {
 T::RECORD r{};r.room=5;r.floor=6;r.wing.size=1;r.wing.bytes[0]='W';r.serial=8;r.source.id=9;
 r.revision.size=1;r.revision.bytes[0]='R';r.length=11;r.kind.id=12;r.seal.id=13;
 T::BINDING b{7,10};T::WIRE wire{};const G::Vec9a expected{5,6,7,8,9,10,11,12,13};
 const F::FRAME f{19,{8,16}};F::VIEW view{};
 if(!T::encode(G::LEVEL::MANSION,r,b,verify,nullptr,wire)||
 !F::typed_scan(f,G::LEVEL::MANSION,wire,verify,nullptr,expected,view)||
 view.canonical!=115461||view.quadrant!=F::QUADRANT::II)return false;
 auto wrong=expected;wrong.seal++;
 if(F::typed_scan(f,G::LEVEL::MANSION,wire,verify,nullptr,wrong,view)||
 F::typed_scan(f,G::LEVEL::MANSION,wire,nullptr,nullptr,expected,view))return false;
 for(unsigned i=0;i<T::SIZE;++i){auto bad=wire;bad.bytes[i]^=1;
  if(F::typed_scan(f,G::LEVEL::MANSION,bad,verify,nullptr,expected,view)||
   !F::validate(f,G::LEVEL::MANSION,expected,view))return false;
 }
 return true;
}
int main(){return !accounting()?1:!coordinates()?2:!typed()?3:0;}
