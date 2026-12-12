// SPDX-License-Identifier: 0BSD
#include "../shared/TOOTIFRUITI_ORB9D.hpp"
namespace O=GLONASS::TOOTIFRUITI_ORB9D;
namespace J=O::J;
constexpr bool witness() {
 for(unsigned q=0;q<3125;++q){unsigned v=9999;if(!J::roll(J::unroll(q),v)||v!=q)return false;}
 unsigned sentinel=99;
 if(J::unroll(3125).valid||J::roll({5,0,0,0,0,true},sentinel)||sentinel!=99)return false;
 auto g=J::gravity(222000,129043);
 if(!g.valid||g.band!=2||g.shortfall.n!=92957||g.resistance.n!=222000||g.resistance.d!=129043)return false;
 if(J::gravity(0,1).valid||J::gravity(1,0).resistance.known||J::gravity(4,1).band!=1||J::gravity(4,4).band!=4)return false;
 auto c=J::complement({5,100,true});if(!c.known||c.n!=95||c.d!=100)return false;
 O::JEWELA a{},b{};a.id=1;b.id=2;a.protocol=b.protocol=7;
 for(unsigned i=0;i<9;++i){
  a.chroma[i]={10+i,100,200,300,static_cast<J::CHROMA>(i),J::UNIT::USD_ANNUAL,J::EVIDENCE::EXPLORATORY,{O::I(i),1,true}};
  b.chroma[i]=a.chroma[i];b.chroma[i].id+=20;b.chroma[i].value.n+=100;
 }
 b.chroma[4].value={};b.chroma[4].evidence=J::EVIDENCE::UNKNOWN;
 auto p=O::project(a,b);if(!O::verify(p)||p.first_known!=511||p.second_known!=495)return false;
 O::JEWELA x{},y{};
 if(!O::recover(p,x,y)||y.chroma[4].value.known||x.chroma[8].value.n!=8||y.chroma[8].value.n!=108||O::recover(p,x,x))return false;
 p.orb.prime.residual[0]+=2;if(O::verify(p))return false;
 p=O::project(a,b);p.second_known=511;if(O::verify(p))return false;
 b.chroma[0].unit=J::UNIT::COUNT;if(O::project(a,b).valid)return false;
 return true;
}
static_assert(witness());
int main(){return witness()?0:1;}
