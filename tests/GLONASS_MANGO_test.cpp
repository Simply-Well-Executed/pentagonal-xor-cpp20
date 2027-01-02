// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_MANGO.hpp"
namespace M=GLONASS::MANGO;
namespace O=GLONASS::ORCHARD;
constexpr O::PAR PEAR(unsigned i) noexcept {
 O::CANDIDATE c{1,i,100+i,200+i,1,{1}};
 O::DIGEST a{},p{};a.bytes[0]=42;p.bytes[0]=static_cast<unsigned char>(i);
 return {{c,a,2*i,O::EVIDENCE::RECONCILED},{c,a,p,2*i+1,O::EVIDENCE::RECONCILED}};
}
constexpr bool SAME(const O::PAR& a,const O::PAR& b) noexcept {
 return O::SAME(a.arithmetic.candidate,b.arithmetic.candidate)&&
 O::SAME(a.provenance.candidate,b.provenance.candidate)&&
 O::SAME(a.arithmetic.arithmetic,b.arithmetic.arithmetic)&&
 O::SAME(a.provenance.arithmetic,b.provenance.arithmetic)&&
 O::SAME(a.provenance.provenance,b.provenance.provenance)&&
 a.arithmetic.receipt==b.arithmetic.receipt&&a.provenance.receipt==b.provenance.receipt&&
 a.arithmetic.state==b.arithmetic.state&&a.provenance.state==b.provenance.state;
}
constexpr bool FIXTURES() noexcept {
 M::TIMELINE t(7);unsigned n=999;
 if(t.PLANT(8,1,0,0,100,PEAR(1),n)!=M::STATUS::REJECTED||n!=999)return false;
 if(t.PLANT(7,1,10,0,100,PEAR(1),n)!=M::STATUS::READY||n!=1)return false;
 n=999;
 if(t.PLANT(7,1,10,100,101,PEAR(2),n)!=M::STATUS::REJECTED||
    t.PLANT(7,3,10,100,101,PEAR(2),n)!=M::STATUS::REJECTED||
    t.PLANT(7,2,9,100,101,PEAR(2),n)!=M::STATUS::REJECTED||
    t.PLANT(7,2,10,99,101,PEAR(2),n)!=M::STATUS::REJECTED||
    t.PLANT(7,2,10,100,100,PEAR(2),n)!=M::STATUS::REJECTED)return false;
 auto pending=PEAR(2);pending.arithmetic.state=O::EVIDENCE::PENDING;
 if(t.PLANT(7,2,10,100,101,pending,n)!=M::STATUS::HOLD||
    n!=999||t.COUNT()!=1)return false;
 if(t.PLANT(7,2,10,100,101,PEAR(2),n)!=M::STATUS::READY||n!=2)return false;
 if(t.FUSION(7,3,11,101,102,2,1,n)!=M::STATUS::READY||n!=3)return false;
 O::NODE old{},now{};O::PAR p{};
 if(!t.READ_AT(1,1,old)||old.parent||!t.READ_AT(3,1,now)||now.parent!=3||
    t.READ_AT(1,2,old)||t.READ_AT(2,3,old))return false;
 if(!t.HARVEST_AT(3,3,0,p)||!SAME(p,PEAR(2))||
    !t.HARVEST_AT(3,3,1,p)||!SAME(p,PEAR(1))||
    !t.HARVEST_AT(1,1,0,p)||!SAME(p,PEAR(1))||
    t.HARVEST_AT(2,3,0,p))return false;
 M::SEASON s{};
 if(!t.READ_SEASON(3,s)||s.previous_receipt!=101||s.receipt!=102||
    s.tick!=11||s.left!=2||s.right!=1||s.extent!=3)return false;
 n=999;
 if(t.FUSION(7,4,11,102,103,1,2,n)!=M::STATUS::REJECTED||
    t.COUNT()!=3||n!=999)return false;
 return true;
}
constexpr bool CAPACITY() noexcept {
 M::TIMELINE t(1);unsigned n=0;
 for(unsigned i=1;i<=63;++i)
  if(t.PLANT(1,i,i,i==1?0:1000+i-1,1000+i,PEAR(i),n)!=M::STATUS::READY||n!=i)return false;
 n=999;
 return t.PLANT(1,64,64,1063,1064,PEAR(64),n)==M::STATUS::HOLD&&
  n==999&&t.COUNT()==63;
}
static_assert(FIXTURES());
int main(){return FIXTURES()&&CAPACITY()?0:1;}
