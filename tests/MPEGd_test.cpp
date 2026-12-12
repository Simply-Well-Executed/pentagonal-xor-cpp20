// SPDX-License-Identifier: 0BSD
#include "../shared/MPEGd.hpp"
namespace D=GLONASS::MPEGd;
namespace Q=D::Q;namespace C=Q::C;namespace R=C::R;
namespace P=R::P;namespace S=P::S;namespace O=S::O;namespace J=S::J;
constexpr P::PHAESTAR source(){
 O::JEWELA a{},b{};a.id=1;b.id=2;a.protocol=b.protocol=7;
 for(unsigned i=0;i<9;++i){
  a.chroma[i]={10+i,100,200,300,static_cast<J::CHROMA>(i),J::UNIT::USD_ANNUAL,J::EVIDENCE::EXPLORATORY,{O::I(i),1,true}};
  b.chroma[i]=a.chroma[i];b.chroma[i].id+=20;
 }
 S::GATE g[5]{};for(auto& x:g)x={true,true};
 return P::make(S::build(O::project(a,b),J::unroll(1234),g),5);
}
constexpr bool counters(){
 C::REEL n{},p{};
 if(!C::next({0,C::L::MAX_STEP},n)||!C::same(n,{1,0})||!C::previous(n,p)||!C::same(p,{0,C::L::MAX_STEP}))return false;
 if(C::next({C::L::MAX_STEP,C::L::MAX_STEP},n)||!C::same(n,{1,0})||C::previous({},p))return false;
 return true;
}
static_assert(counters());
int main(){
 const auto p=source();
 R::FOLD f{};f.axes=qaeaser::identity(5);f.offset[0]=1;
 auto a=C::make(11,p,f),b=C::make(12,p,f);
 a.position={0,C::L::MAX_STEP};b.position={0,7};
 if(!C::advance(a)||!C::same(a.position,{1,0})||!C::same(b.position,{0,7}))return 1;
 const auto w=C::window(a);
 if(!w.valid||w.count!=65||!C::same(w.first,{0,C::L::MAX_STEP-63})||
 !R::equal(w.frames[64],a.origin))return 2;
 auto s=Q::make(a,b);auto shards=Q::shatter(s);
 if(!Q::verify(s,shards))return 3;
 auto bad=s;bad.glyph[1]=U'\u0141';
 if(Q::supported(bad)||Q::shatter(bad).valid)return 4;
 bad=s;bad.second.reel_id=bad.first.reel_id;if(Q::supported(bad))return 5;
 bad=s;bad.geometry.base[0].real=0;if(Q::supported(bad))return 6;
 auto r=Q::raster(s,shards);if(!r.valid)return 7;
 unsigned opaque=0;for(auto& row:r.pixels)for(auto px:row)if(px.a==255)++opaque;
 if(opaque!=50)return 8;
 D::SUPERSPOOL<2> spool{};spool.spool=5;spool.generation=1;spool.next={0,C::L::MAX_STEP};
 D::OBJECTID id{},id2{};
 if(!spool.append(s,id)||!spool.append(s,id2)||!C::same(id2.frame,{1,0})||D::same(id,id2))return 9;
 D::TIMELINE reels[4]{};
 for(unsigned i=0;i<4;++i)reels[i]={static_cast<D::REEL_KIND>(i),100+i,{0,i},false};
 for(unsigned i=0;i<4;++i){
  D::REFERENCE ref{};
  if(!D::link(reels[i],spool,id,ref)||!D::same(ref.object,id)||!C::same(ref.position,{0,i}))return 10;
 }
 if(!C::same(reels[0].next,{0,1})||!C::same(reels[3].next,{0,4}))return 11;
 D::REFERENCE out{};auto missing=id;missing.generation=2;
 if(D::link(reels[0],spool,missing,out)||!C::same(reels[0].next,{0,1})||spool.append(s,id2))return 12;
 spool.objects[0].pixels.pixels[0][0].a^=1;
 if(spool.resolve(id)||!spool.resolve(id2))return 13;
 return 0;
}
