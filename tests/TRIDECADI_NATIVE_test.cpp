// SPDX-License-Identifier: 0BSD
#include "../tridecadi/TRIDECADI_NATIVE.hpp"
namespace H=SWE::TRIDECADI;
bool exhaustive() noexcept {
 for(unsigned x=0;x<256;++x){
  unsigned y=999,z=999;
  if(!H::shell(x,y)||y!=255-x||!H::inverse(y,z)||z!=x)return false;
  for(unsigned i=0;i<8;++i)
   if(((x>>i)&1u)+((y>>i)&1u)!=1u)return false;
 }
 return true;
}
constexpr bool negative() noexcept {
 unsigned out=777;
 return !H::shell(256,out)&&out==777&&!H::inverse(256,out)&&out==777&&
 !H::shell(~0u,out)&&out==777&&!H::inverse(~0u,out)&&out==777;
}
constexpr bool mutation() noexcept {
 unsigned a{},b{};
 return H::shell(219,a)&&H::shell(223,b)&&a==36&&b==32&&a!=b&&
 (a|36u)==(b|36u);
}
static_assert(negative()&&mutation());
int main(){return exhaustive()&&negative()&&mutation()&&H::verify()?0:1;}
