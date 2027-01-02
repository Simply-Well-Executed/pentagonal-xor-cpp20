// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_BUILT_ENGINEERING_FATHOMS.hpp"
namespace F=PRINTEXAS::BUILT_ENGINEERING_FATHOMS;
namespace G=F::G;namespace T=F::T;
using U=G::U;
constexpr bool small() noexcept {
 F::HOUSE h{};F::MANSION m{};F::NESTED n{};
 return F::house(4,h)&&h.built==3&&h.garden==1&&
 F::mansion(4,m)&&m.house==1&&m.garden==3&&
 F::nested(16,n)&&n.house_parcel.built==3&&n.house_parcel.garden==1&&n.outer_garden==12;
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
   if(n.house_parcel.built!=built||n.house_parcel.garden!=inner||n.outer_garden!=outer)return false;
  }else if(n.outer_garden!=99)return false;
 }
 F::NESTED n{};const U max=~U{0}-15;
 return F::nested(max,n)&&n.house_parcel.built+n.house_parcel.garden+n.outer_garden==max&&!F::nested(~U{0},n);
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
namespace E=F::FLAT_GEOMETRY;
constexpr bool exact_pair() noexcept {
 E::PAIR p{};
 if(!E::make(2,p)||!E::valid(p))return false;
 // Independent side-square oracle: side=4, squared=16.
 if(E::distance2(p.a,p.b)!=16||E::distance2(p.a,p.c)!=16||
    E::distance2(p.b,p.c)!=16||E::distance2(p.a,p.d)!=16||
    E::distance2(p.b,p.d)!=16)return false;
 auto bad=p;bad.d=bad.c;if(E::valid(bad))return false;
 bad=p;bad.d.y=-1;if(E::valid(bad))return false;
 bad=p;bad.d.y=0;if(E::valid(bad))return false;
 bad=p;bad.d.x=1;if(E::valid(bad))return false;
 bad=p;bad.a.x=-E::LIMIT-1;if(E::valid(bad))return false;
 // Translated exact pair and reversed common-edge order remain valid.
 E::PAIR moved{{3,4},{7,4},{5,6},{5,2}};
 if(!E::valid(moved)||!E::valid({moved.b,moved.a,moved.c,moved.d}))return false;
 return !E::make(0,p)&&!E::make(-1,p)&&!E::make(E::LIMIT+1,p)&&p.a.x==-2;
}
static_assert(exact_pair());
bool flat_geometry() noexcept {
 for(unsigned rows=2;rows<=64;rows*=2){
  const unsigned cols=128/rows;const F::FRAME frame{19,{rows,cols}};
  unsigned upper=0,lower=0;
  E::CELL cells[128]{};
  for(unsigned room=0;room<128;++room){
   G::Vec9a v{room,6,7,8,9,10,11,12,13};
   E::CELL c{};if(!E::locate(frame,G::LEVEL::MANSION,v,1,c)||
    !E::validate(frame,G::LEVEL::MANSION,v,1,c))return false;
   const unsigned row=room/cols,col=room%cols;
   // Independent barycentric oracle using complementary margins.
   const E::S u=E::S(2*col+1)*rows,w=E::S(2*row+1)*cols;
   if(c.denominator!=256||c.x_numerator!=u-(256-w)||
    c.y_numerator!=u-w||c.logical.canonical!=7*16384+6*128+room||
    !F::same(c.logical.source,v))return false;
   if(u>w){if(c.half!=E::HALF::UPPER)return false;++upper;}
   else if(u<w){if(c.half!=E::HALF::LOWER)return false;++lower;}
   else return false;
   for(unsigned j=0;j<room;++j)
    if(c.x_numerator==cells[j].x_numerator&&c.y_numerator==cells[j].y_numerator)return false;
   cells[room]=c;
   auto bad=c;bad.y_numerator++;
   if(E::validate(frame,G::LEVEL::MANSION,v,1,bad))return false;
   bad=c;bad.half=c.half==E::HALF::UPPER?E::HALF::LOWER:E::HALF::UPPER;
   if(E::validate(frame,G::LEVEL::MANSION,v,1,bad))return false;
   bad=c;bad.logical.source.seal++;
   if(E::validate(frame,G::LEVEL::MANSION,v,1,bad))return false;
  }
  if(upper!=64||lower!=64)return false;
 }
 E::CELL sentinel{};sentinel.denominator=99;G::Vec9a v{};
 return !E::locate({19,{8,16}},G::LEVEL::FLAT,v,0,sentinel)&&
 !E::locate({19,{8,16}},G::LEVEL::FLAT,v,E::LIMIT+1,sentinel)&&
 sentinel.denominator==99;
}
namespace Q=F::SQUARE_HOUSE;
constexpr bool square_area() noexcept {
 Q::AREA a{};Q::SLOT t{};unsigned back=99;
 return Q::area(2,a)&&a.triangle==4&&a.flat==8&&a.square==16&&a.house==1024&&
 Q::slot(127,t)&&t.square_x==7&&t.square_y==0&&t.half==1&&
 Q::inverse_slot(7,0,1,back)&&back==127&&
 !Q::area(0,a)&&a.house==1024&&!Q::slot(128,t)&&t.flat==127;
}
static_assert(square_area());
bool square_house() noexcept {
 for(unsigned rows=2;rows<=64;rows*=2){
  const unsigned cols=128/rows;const F::FRAME frame{19,{rows,cols}};
  bool seen[16384]{};unsigned counts[64]{};
  for(unsigned floor=0;floor<128;++floor)for(unsigned room=0;room<128;++room){
   G::Vec9a v{room,floor,7,8,9,10,11,12,13};
   Q::CELL c{};if(!Q::locate(frame,G::LEVEL::MANSION,v,3,c)||
      !Q::validate(frame,G::LEVEL::MANSION,v,3,c))return false;
   // Independent regular-grid oracle: 16*cols by 8*rows cell centres.
   const unsigned gx=(floor%16)*cols+room%cols;
   const unsigned gy=(7-floor/16)*rows+rows-1-room/cols;
   if(c.x_num!=(2*gx+1)*rows||c.y_num!=(2*gy+1)*2*cols||
      !F::same(c.source.logical.source,v))return false;
   const unsigned index=gy*(16*cols)+gx;
   if(index>=16384||seen[index])return false;seen[index]=true;
   ++counts[(gy/rows)*8+gx/(2*cols)];
   unsigned f=99,r=99;if(!Q::inverse(frame,c.x_num,c.y_num,f,r)||f!=floor||r!=room)return false;
   auto bad=c;bad.x_num++;if(Q::validate(frame,G::LEVEL::MANSION,v,3,bad))return false;
   bad=c;bad.source.logical.source.seal++;if(Q::validate(frame,G::LEVEL::MANSION,v,3,bad))return false;
  }
  for(bool b:seen)if(!b)return false;
  for(unsigned n:counts)if(n!=256)return false;
 }
 Q::AREA a{};if(!Q::area(E::LIMIT,a)||a.house!=256000000000000ULL)return false;
 unsigned f=99,r=99;Q::CELL c{};c.x_num=99;G::Vec9a v{};
 const F::FRAME frame{19,{8,16}};
 return !Q::inverse(frame,0,1,f,r)&&f==99&&r==99&&
 !Q::inverse(frame,4096,1,f,r)&&
 !Q::locate(frame,G::LEVEL::FLAT,v,1,c)&&c.x_num==99;
}
constexpr bool outdoor_policy() noexcept {
 namespace P=PRINTEXAS::GARDEN_POLICY;
 const P::WITNESS open{P::SITE::OUTDOOR_OPEN_AIR,true,true};
 const P::WITNESS greenhouse{P::SITE::GREENHOUSE,true,true};
 const P::WITNESS indoor{P::SITE::INDOOR,true,true};
 const P::WITNESS enclosed{P::SITE::OUTDOOR_OPEN_AIR,false,true};
 const P::WITNESS covered{P::SITE::OUTDOOR_OPEN_AIR,true,false};
 P::HOUSE h{};P::MANSION m{};P::NESTED n{};
 if(!P::house(4,h)||!P::mansion(4,m)||!P::nested(16,n))return false;
 if(!P::verify_house(4,h,open)||!P::verify_mansion(4,m,open)||
    !P::verify_nested(16,n,open,open))return false;
 if(P::verify_house(4,h,greenhouse)||P::verify_house(4,h,indoor)||
    P::verify_house(4,h,enclosed)||P::verify_house(4,h,covered)||
    P::verify_house(4,h,{})||P::verify_mansion(4,m,greenhouse)||
    P::verify_nested(16,n,greenhouse,open)||P::verify_nested(16,n,open,indoor)||
    P::verify_house(4,{2,2},open))return false;
 return n.house_parcel.built==3&&n.house_parcel.garden+n.outer_garden==13;
}
static_assert(outdoor_policy());
bool four_corners() noexcept {
 Q::QUAD house{};if(!Q::house_boundary(house)||!Q::right_square(house))return false;
 if(house.p[2].x!=4096||house.p[2].y!=4096)return false;
 U area=0;
 for(unsigned y=0;y<8;++y)for(unsigned x=0;x<8;++x){
  Q::QUAD q{};if(!Q::square_boundary(x,y,q)||!Q::validate_square(x,y,q))return false;
  // Independent corner/area witness uses exact axis-aligned bounds.
  const int l=int(x)*512,b=int(y)*512;
  if(q.p[0].x!=l||q.p[0].y!=b||q.p[1].x!=l+512||q.p[1].y!=b||
     q.p[2].x!=l+512||q.p[2].y!=b+512||q.p[3].x!=l||q.p[3].y!=b+512)return false;
  area+=512ULL*512;
  for(unsigned i=0;i<4;++i){auto bad=q;bad.p[i].x++;if(Q::validate_square(x,y,bad)||Q::right_square(bad))return false;}
  if(x<7){Q::QUAD next{};if(!Q::square_boundary(x+1,y,next)||
    !Q::same_point(q.p[1],next.p[0])||!Q::same_point(q.p[2],next.p[3]))return false;}
  if(y<7){Q::QUAD next{};if(!Q::square_boundary(x,y+1,next)||
    !Q::same_point(q.p[3],next.p[0])||!Q::same_point(q.p[2],next.p[1]))return false;}
 }
 Q::QUAD skew{{{0,0},{512,0},{768,512},{256,512}}};
 Q::QUAD rect{{{0,0},{512,0},{512,256},{0,256}}};
 Q::QUAD bow{{{0,0},{512,512},{512,0},{0,512}}};
 return area==4096ULL*4096&&!Q::right_square(skew)&&!Q::right_square(rect)&&
 !Q::right_square(bow)&&!Q::square_boundary(8,0,house);
}
int main(){return !accounting()?1:!coordinates()?2:!typed()?3:!flat_geometry()?4:!square_house()?5:!outdoor_policy()?6:!four_corners()?7:0;}
