// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_JAUNDIS_CALCI.hpp"
namespace J=GLONASS::CONCERTO::JAUNDIS_CALCI;
namespace R=J::R;
bool make(J::U n,J::U d,J::Q& q){return R::make(false,n,d,q)==R::STATE::EXACT;}
bool eq(const J::Q& q,J::U n,J::U d=1){J::Q x{};return make(n,d,x)&&J::equal(q,x);}
int main(){
 J::SAMPLE s[3]{};const J::U gain[]={3,8,4};
 for(unsigned i=0;i<3;++i){s[i].source=i+1;s[i].revision=1;
 if(!make(gain[i],1,s[i].gained.newtons)||!make(2,1,s[i].lost.newtons)||!make(1,1,s[i].inclination.radians))return 1;}
 J::RESULT v{};
 if(J::evaluate(s,3,v)!=J::STATUS::EXACT||v.maximum_slot!=1||v.minimum_slot!=0||
 !eq(v.maximum.newtons,8)||!eq(v.minimum.newtons,3)||!eq(v.gain_ratio,4)||
 !v.inverse_present||!eq(v.inverse_minimum,1,4))return 2;
 if(!make(2,1,s[1].inclination.radians)||J::evaluate(s,3,v)!=J::STATUS::REJECTED||!eq(v.maximum.newtons,8))return 3;
 if(!make(1,1,s[1].inclination.radians))return 4;
 for(auto& x:s)x.gained.newtons={};
 if(J::evaluate(s,3,v)!=J::STATUS::EXACT||v.inverse_present||!eq(v.maximum.newtons,0))return 5;
 J::ENERGY_RATE rest{},active{};
 if(!make(80,1,rest.joules_per_second)||J::activity_scenario(rest,active)!=J::STATUS::EXACT||!eq(active.joules_per_second,160))return 6;
 return J::RELEASE_HOLD&&!J::PHYSICAL_VALIDATED&&!J::METABOLIC_VALIDATED&&!J::GI_FORCE_ATTRIBUTION_VALIDATED?0:7;
}
