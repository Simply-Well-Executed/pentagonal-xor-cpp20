// SPDX-License-Identifier: 0BSD
#include "../heptadi/HEPTADI_NATIVE.hpp"
namespace H=SWE::HEPTADI;
bool exhaustive() noexcept {
 for(unsigned a=0;a<256;++a){
  for(unsigned b=0;b<256;++b){
   unsigned out=999;
   if(!H::xor_byte(a,b,out)||out!=(a^b))return false;
  }
  unsigned encoded=999,decoded=999;
  if(!H::forward(a,encoded)||encoded!=255-a||
     !H::reverse(encoded,decoded)||decoded!=a)return false;
 }
 return true;
}
constexpr bool negative() noexcept {
 unsigned out=777;
 if(H::xor_byte(256,0,out)||out!=777)return false;
 if(H::xor_byte(0,256,out)||out!=777)return false;
 if(H::xor_byte(~0u,~0u,out)||out!=777)return false;
 if(H::forward(256,out)||out!=777)return false;
 if(H::reverse(~0u,out)||out!=777)return false;
 return true;
}
constexpr bool mutation() noexcept {
 unsigned original{},changed{};
 return H::forward(219,original)&&H::forward(223,changed)&&
 original==36&&changed==32&&original!=changed&&
 (36u|original)==(36u|changed);
}
static_assert(negative()&&mutation());
int main(){return exhaustive()&&negative()&&mutation()&&H::verify()?0:1;}
