// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_FORMULARI.hpp"
namespace F=GLONASS::PIPELINE::FORMULARI;
// Independent multiplicative recurrence; bounded at n<=16.
constexpr bool oracle(){
 for(unsigned n=0;n<=16;++n){
  F::U c=1;
  for(unsigned k=0;k<=n;++k){
   auto v=F::SPECTRE(n,k);if(!v.valid||v.value!=c)return false;
   if(k<n)c=c*(n-k)/(k+1);
  }
 }
 return !F::ZIPPER(17).valid&&!F::SPECTRE(17,0).valid&&!F::SPECTRE(13,14).valid
 &&F::TECHNOPRIMES(13)==F::TIER::PRIME_WITNESS&&F::TECHNOPRIMES(17)==F::TIER::HOLD;
}
static_assert(oracle());
int main(){return oracle()&&F::HALO()?0:1;}
