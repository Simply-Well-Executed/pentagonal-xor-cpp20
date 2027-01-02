// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_MEMORYGON.hpp"
namespace M=GLONASS::RADIANT::MEMORYGON;
namespace F=M::F;
namespace O=M::O;
using U=M::U;
constexpr bool footprint_oracle() noexcept {
 for(U p=0;p<=8;++p)for(U f=0;f<=4;++f)for(U c=0;c<=4;++c){
  F::CHARGE actual{};U total{};
  const U expected=p*4096+f*sizeof(M::P::F::FRAME)+c*sizeof(M::P::M::Composite)+15;
  if(!M::charge({p,f,c,1,2,3,4,5},actual)||
     actual.bytes[0]!=p*4096||actual.bytes[1]!=1||
     actual.bytes[2]!=f*sizeof(M::P::F::FRAME)+c*sizeof(M::P::M::Composite)||
     actual.bytes[3]!=2||actual.bytes[4]!=3||actual.bytes[5]!=4||
     actual.bytes[6]!=5||!F::sum(actual,total)||total!=expected)return false;
 }
 return true;
}
constexpr bool ledger() noexcept {
 F::LEDGER<3> l;F::TOKEN a{},b{},c{},sentinel{99,99,99,99};
 if(!l.initialize(1))return false;
 const U base=l.snapshot().committed;
 // Fill the same authority using both pre-existing host and RADIANT charges.
 if(!l.reserve(1,{{F::CAP-base-8192}},a)||!l.commit(a)||
 !M::reserve(l,2,{1},b)||!M::reserve(l,3,{1},c)||
 !M::conserved(l.snapshot())||l.snapshot().free||
 M::reserve(l,4,{1},sentinel)||sentinel.authority!=99||
 !l.commit(b)||!l.cancel(c)||l.cancel(c)||!l.audit()||
 !M::reserve(l,4,{1},c)||l.commit({c.authority,c.serial,3,c.slot})||
 !l.commit(c)||!l.release(b)||l.release(b)||!l.release(c)||!l.release(a))return false;
 return l.audit()&&M::conserved(l.snapshot())&&
 l.snapshot().committed==base&&l.snapshot().reserved==0;
}
constexpr bool addresses() noexcept {
 const U pages[]={0,1,1048574,1048575},offsets[]={0,1,4094,4095};
 for(U bank=0;bank<8;++bank)for(U page:pages)for(U byte:offsets){
  const U address=bank*4294967296ULL+page*4096+byte;
  O::TUCKEDINJEWEL c{};U back{};
  if(!M::logical_address(address,c)||c.bank!=bank||c.page!=page||c.byte!=byte||
     !M::logical_reconstruct(c,back)||back!=address)return false;
 }
 return true;
}
constexpr bool boundaries() noexcept {
 F::CHARGE c{{7}};U total=9;
 if(M::charge({},c)||M::charge({~U{0}},c)||
 M::charge({1048577},c)||M::charge({1048576,1},c)||
 M::charge({0,0,0,F::CAP,1},c)||c.bytes[0]!=7)return false;
 if(!M::charge({1048576},c)||!F::sum(c,total)||total!=F::CAP)return false;
 if(M::conserved({F::CAP,1,0})||M::conserved({1,1,F::CAP}))return false;
 O::TUCKEDINJEWEL v{9,9,9};
 return !M::logical_address(O::CAP,v)&&v.bank==9&&
 !M::logical_reconstruct({8,0,0},total)&&total==F::CAP;
}
int main(){if(!footprint_oracle())return 1;if(!ledger())return 2;
 if(!addresses())return 3;if(!boundaries())return 4;
 if(!::GLONASS::MEMORYGON_UNIFIED::regression())return 5;return 0;}
