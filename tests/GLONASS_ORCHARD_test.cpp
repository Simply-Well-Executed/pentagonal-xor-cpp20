// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_ORCHARD.hpp"
namespace O=GLONASS::ORCHARD;
constexpr O::PAR PEAR(unsigned i) noexcept {
 O::CANDIDATE c{1,i,100+i,200+i,1,{1}};
 O::DIGEST arithmetic{},provenance{};
 arithmetic.bytes[0]=42;provenance.bytes[0]=static_cast<unsigned char>(i);
 return {{c,arithmetic,2*i,O::EVIDENCE::RECONCILED},
         {c,arithmetic,2*i+1,O::EVIDENCE::RECONCILED}};
}
constexpr bool FIXTURES() noexcept {
 O::PARRING orchard;
 unsigned id=999;
 auto a=PEAR(1);
 auto pending=a;pending.arithmetic.state=O::EVIDENCE::PENDING;
 if(orchard.PLANT(pending,id)!=O::STATUS::HOLD||id!=999||orchard.COUNT()!=0)return false;
 pending.provenance.state=O::EVIDENCE::CONTRADICTED;
 if(orchard.PLANT(pending,id)!=O::STATUS::REJECTED||id!=999)return false;
 auto bad=a;bad.provenance.candidate.pr=2;
 if(orchard.PLANT(bad,id)!=O::STATUS::REJECTED)return false;
 bad=a;bad.provenance.arithmetic.bytes[31]=1;
 if(orchard.PLANT(bad,id)!=O::STATUS::REJECTED)return false;
 bad=a;bad.provenance.receipt=a.arithmetic.receipt;
 if(orchard.PLANT(bad,id)!=O::STATUS::REJECTED)return false;
 unsigned handles[32]{};
 for(unsigned i=0;i<32;++i){
  if(orchard.PLANT(PEAR(i+1),handles[i])!=O::STATUS::READY||handles[i]!=i+1)return false;
 }
 if(orchard.PLANT(a,id)!=O::STATUS::REJECTED||id!=999)return false;
 bad=PEAR(33);bad.provenance.receipt=a.arithmetic.receipt;
 if(orchard.PLANT(bad,id)!=O::STATUS::REJECTED)return false;
 if(orchard.FUSION(1,1,id)!=O::STATUS::REJECTED||
    orchard.FUSION(0,2,id)!=O::STATUS::REJECTED||
    orchard.FUSION(1,64,id)!=O::STATUS::REJECTED)return false;
 for(unsigned width=32;width>1;width/=2){
  for(unsigned j=0;j<width;j+=2){
   unsigned left=handles[j],right=handles[j+1];
   if(orchard.FUSION(left,right,handles[j/2])!=O::STATUS::READY)return false;
   if(orchard.FUSION(left,right,id)!=O::STATUS::REJECTED)return false;
  }
 }
 unsigned root=handles[0];O::NODE node{};
 if(root!=63||orchard.COUNT()!=63||!orchard.READ(root,node)||
    node.leaves!=32||node.depth!=6||node.parent)return false;
 for(unsigned j=0;j<32;++j){
  O::PAR p{};auto expected=PEAR(j+1);
  if(!orchard.HARVEST(root,j,p)||
     !O::SAME(p.arithmetic.candidate,expected.arithmetic.candidate)||
     !O::SAME(p.arithmetic.arithmetic,expected.arithmetic.arithmetic)||
     !O::SAME(p.provenance.provenance,expected.provenance.provenance)||
     p.arithmetic.receipt!=expected.arithmetic.receipt||
     p.provenance.receipt!=expected.provenance.receipt)return false;
 }
 O::PAR out{};
 return !orchard.HARVEST(root,32,out)&&
  orchard.PLANT(PEAR(33),id)==O::STATUS::HOLD&&id==999;
}
static_assert(FIXTURES());
int main(){return FIXTURES()?0:1;}
