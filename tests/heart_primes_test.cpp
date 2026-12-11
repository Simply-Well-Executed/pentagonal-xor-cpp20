// SPDX-License-Identifier: 0BSD
#include "../shared/HEART_PRIMES.hpp"
namespace H=GLONASS::HEART_PRIMES;
constexpr bool fixture(){
 H::WINDOW w{};w.period_ns=1000000000ULL;w.sync_record=99;
 for(unsigned i=0;i<H::N;++i){
  auto& e=w.ecg[i];e.provenance={1,2,3,4,5,100+i,6,i,i*w.period_ns};
  for(unsigned j=0;j<8;++j)e.channel[j]={static_cast<H::H::LEAD>(j),e.provenance,1,true,false};
  w.respiration[i]={{7,8,3,9,10,200+i,11,i,i*w.period_ns},12,13,99,2,true,false};
 }
 if(H::validate(w)!=H::STATUS::EXACT)return false;
 auto bad=w;bad.respiration[3].artifact=true;if(H::validate(bad)!=H::STATUS::HOLD)return false;
 bad=w;bad.respiration[3].provenance.tick_ns++;if(H::validate(bad)!=H::STATUS::CONTRADICTED)return false;
 bad=w;for(auto& r:bad.respiration)r.provenance.device=2;if(H::validate(bad)!=H::STATUS::CONTRADICTED)return false;
 H::I x[H::N]{};x[0]=1;H::SPECTRUM s{};
 if(H::spectrum(x,s)!=H::STATUS::EXACT)return false;
 for(auto b:s.bin)if(b.real!=H::SCALE||b.imag||!b.phase.present||b.phase.phase.x!=1)return false;
 x[0]=0;x[4]=1;if(H::spectrum(x,s)!=H::STATUS::EXACT||s.bin[1].imag!=-H::SCALE||s.bin[1].real)return false;
 return s.bin[1].phase.phase.y==-1;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
