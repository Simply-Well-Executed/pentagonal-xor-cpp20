// SPDX-License-Identifier: 0BSD
#include "../shared/RAINBOWCHASESTAR.hpp"
namespace C=GLONASS::RAINBOWCHASESTAR;
namespace Q=C::Q;namespace P=C::P;namespace S=P::S;namespace O=S::O;namespace J=S::J;
constexpr O::PROJECTION sample(){
 O::JEWELA a{},b{};a.id=1;b.id=2;a.protocol=b.protocol=7;
 for(unsigned i=0;i<9;++i){
  a.chroma[i]={10+i,100,200,300,static_cast<J::CHROMA>(i),J::UNIT::USD_ANNUAL,J::EVIDENCE::EXPLORATORY,{O::I(i),1,true}};
  b.chroma[i]=a.chroma[i];b.chroma[i].id+=20;
 }
 return O::project(a,b);
}
constexpr bool gates(){
 const auto o=sample();const auto d=J::unroll(1234);
 for(unsigned mask=0;mask<32;++mask){
  S::GATE g[5]{};for(unsigned i=0;i<5;++i)g[i]={bool(mask&(1u<<i)),true};
  const auto s=S::build(o,d,g);
  if(S::verify(s)!=(mask==31))return false;
 }
 for(unsigned i=0;i<5;++i){
  S::GATE g[5]{};for(auto& x:g)x={true,true};g[i].present=false;
  if(S::build(o,d,g).state!=S::STATE::HOLD)return false;
 }
 return true;
}
constexpr bool dimensions(){
 const auto o=sample();S::GATE g[5]{};for(auto& x:g)x={true,true};
 // Representative endpoints and interior addresses; exhaustive base-five
 // arithmetic is tested independently in the existing ORB9D fixture.
 const unsigned addresses[]={0,1,624,625,1234,3124};
 for(unsigned n:addresses){
  const auto s=S::build(o,J::unroll(n),g);
  for(unsigned d=1;d<=5;++d){
   const auto p=P::make(s,d);unsigned back=9999;
   if(!P::recover(p,back)||back!=n||p.phase.bits!=(1u<<d)-1)return false;
   qaeaser::fold route[2]{};
   if(!qaeaser::XX(d,0,route[0]))return false;
   route[1]=qaeaser::identity(d);
   if(d>1&&!qaeaser::XY(d,0,d-1,route[1]))return false;
   route[1].offset[0]=1;
   const auto r=Q::make(p,route,2);
   auto c=C::make(r,32);
   if(!C::rewind(c,back)||back!=n||C::make(r,33).valid)return false;
   c.frames[1].phase.numerator[0]^=1;
   if(C::verify(c))return false;
   auto bad=p;bad.suffix_scale+=1;if(P::verify(bad))return false;
  }
 }
 return true;
}
static_assert(gates());
static_assert(dimensions());
int main(){return gates()&&dimensions()?0:1;}
