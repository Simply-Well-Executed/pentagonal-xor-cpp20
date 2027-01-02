// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_MANGO_KEEPERS.hpp"
namespace M=GLONASS::MANGO;
namespace K=M::KEEPERS;
namespace O=M::O;
constexpr O::PAR PEAR(unsigned i) noexcept {
 O::CANDIDATE c{1,i,100+i,200+i,1,{1}};
 O::DIGEST a{},p{};a.bytes[0]=42;p.bytes[31]=static_cast<unsigned char>(i);
 return {{c,a,2*i,O::EVIDENCE::RECONCILED},{c,a,p,2*i+1,O::EVIDENCE::RECONCILED}};
}
constexpr bool FIXTURES() noexcept {
 M::TIMELINE source(7),recovered(7);unsigned node{};
 if(source.PLANT(7,1,10,0,101,PEAR(1),node)!=M::STATUS::READY||
 source.PLANT(7,2,10,101,102,PEAR(2),node)!=M::STATUS::READY||
 source.FUSION(7,3,11,102,103,2,1,node)!=M::STATUS::READY)return false;
 K::EVENT event{};
 if(!K::DECODE(K::PREPARE(source,2),event)||K::REPLAY(recovered,event)!=M::STATUS::REJECTED)return false;
 for(unsigned i=1;i<=3;++i){
  auto f=K::PREPARE(source,i);
  if(!K::DECODE(f,event)||K::REPLAY(recovered,event)!=M::STATUS::READY||
     !K::EQUAL(f,K::PREPARE(recovered,i)))return false;
  if(K::REPLAY(recovered,event)!=M::STATUS::REJECTED)return false;
 }
 O::PAR p{};
 if(!recovered.HARVEST_AT(3,3,0,p)||p.arithmetic.candidate.pr!=2||
    p.provenance.provenance.bytes[31]!=2)return false;
 auto f=K::PREPARE(source,1);
 for(unsigned i=0;i<f.size;++i){
  auto bad=f;bad.bytes[i]^=1;
  if(K::DECODE(bad,event))return false;
 }
 for(unsigned i=0;i<f.size;++i){
  auto bad=f;bad.size=i;if(K::DECODE(bad,event))return false;
 }
 return !K::PREPARE(source,4).size&&recovered.COUNT()==3;
}
int main(){return FIXTURES()?0:1;}
