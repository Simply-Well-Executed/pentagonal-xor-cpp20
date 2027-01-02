// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_OCTAPLEX.hpp"
#include "../shared/GLONASS/GLONASS_UNICORN_OCTAPLEX_GUARDED.hpp"
namespace O=GLONASS::RADIANT::OCTAPLEX;
namespace F=O::F;
using U=O::U;
bool masks() noexcept {
 for(unsigned mask=0;mask<256;++mask){
  F::LEDGER<9> l;F::TOKEN host{};
  if(!l.initialize(1)||!l.reserve(99,{{0,0,0,sizeof(O::Batch<9>)}},host)||!l.commit(host))return false;
  O::Batch<9> b(l,1);O::Ticket t[8]{};
  const U base=l.snapshot().committed;
  U count=0;
  for(unsigned k=0;k<8;++k)if(mask&(1u<<k)){
   if(!b.reserve(k,k+1,{1},t[k]))return false;
   ++count;
  }
  if(b.mask()!=mask||l.snapshot().reserved!=count*4096||!l.audit())return false;
  for(unsigned k=0;k<8;++k)if(mask&(1u<<k))
   if(!b.commit(t[k],true))return false;
  if(l.snapshot().committed!=base+count*4096||l.snapshot().reserved)return false;
  for(unsigned k=8;k>0;--k)if(mask&(1u<<(k-1)))
   if(!b.release(t[k-1],true,true))return false;
  if(b.mask()||l.snapshot().committed!=base||!l.audit())return false;
 }
 return true;
}
bool rejects() noexcept {
 F::LEDGER<4> l;F::TOKEN host{};
 if(!l.initialize(2)||!l.reserve(99,{{F::CAP-l.snapshot().committed-4096}},host)||!l.commit(host))return false;
 O::Batch<4> b(l,2);O::Ticket a{},fresh{},sentinel{99};
 if(!b.reserve(0,1,{1},a)||b.reserve(1,2,{1},sentinel)||
 b.reserve(0,3,{1},sentinel)||b.reserve(8,3,{1},sentinel)||
 b.commit(a,false)||b.cancel(a,false)||!b.cancel(a,true)||
 !b.reserve(0,1,{1},fresh)||b.commit(a,true)||!b.commit(fresh,true)||
 b.release(fresh,false,true)||b.release(fresh,true,false)||
 !b.release(fresh,true,true)||b.release(fresh,true,true))return false;
 return sentinel.batch==99&&b.mask()==0&&l.audit();
}
int main(){
 if(!masks())return 1;
 if(!rejects())return 2;
 if(!GLONASS::UNICORN::OCTAPLEX_GUARDED::regression())return 3;
 return 0;
}
