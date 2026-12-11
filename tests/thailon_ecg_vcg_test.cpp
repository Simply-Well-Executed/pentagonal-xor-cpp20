// SPDX-License-Identifier: 0BSD
#include "../shared/THAILON_ECG_VCG.hpp"
namespace H=GLONASS::THAILON_ECG_VCG;
constexpr bool coefficients(){
 H::ECG e{};e.provenance={1,2,3,4,5,6,7,0,0};
 for(unsigned i=0;i<8;++i)e.channel[i]={static_cast<H::LEAD>(i),e.provenance,0,true,false};
 constexpr int expected[2][3][8]={
 {{380,-70,-130,50,-10,140,60,540},{-70,930,60,-20,-50,60,-170,130},{110,-230,-430,-60,-140,-200,-110,310}},
 {{156,-10,-172,-74,122,231,239,194},{-227,887,57,-19,-106,-22,41,48},{22,102,-229,-310,-246,-63,55,108}}};
 for(unsigned m=0;m<2;++m)for(unsigned i=0;i<8;++i){
  e.channel[i].microvolts=1;H::VCG v{};
  if(H::transform(e,static_cast<H::METHOD>(m),v)!=H::STATUS::EXACT)return false;
  for(unsigned j=0;j<3;++j)if(v.nanovolts[j]!=expected[m][j][i])return false;
  e.channel[i].microvolts=0;
 }
 H::VCG v{};e.channel[0].microvolts=-H::INPUT_LIMIT;
 if(H::transform(e,H::METHOD::KORS_REGRESSION,v)!=H::STATUS::EXACT||v.nanovolts[0]!=-380*H::INPUT_LIMIT)return false;
 auto saved=v;e.channel[0].microvolts=-H::INPUT_LIMIT-1;
 if(H::transform(e,H::METHOD::KORS_REGRESSION,v)!=H::STATUS::INVALID||!H::same(v,saved))return false;
 e.channel[0].microvolts=0;e.channel[1].provenance.tick_ns++;
 if(H::transform(e,H::METHOD::KORS_REGRESSION,v)!=H::STATUS::CONTRADICTED||!H::same(v,saved))return false;
 e.channel[1].provenance=e.provenance;e.channel[1].artifact=true;
 return H::transform(e,H::METHOD::KORS_REGRESSION,v)==H::STATUS::HOLD&&H::same(v,saved);
}
static_assert(coefficients());
int main(){return coefficients()?0:1;}
