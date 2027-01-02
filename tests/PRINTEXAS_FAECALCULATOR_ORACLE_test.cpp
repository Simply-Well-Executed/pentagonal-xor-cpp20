// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_FAECALCULATOR.hpp"
namespace F=PRINTEXAS::FAECALCULATOR;
// Independent bounded-domain oracle: trial divisors, cross-products,
// repeated subtraction and explicit magnetic-state enumeration.
bool canonical(F::RATIO r,F::U n,F::U d){
 if(!r.d||r.n*d!=n*r.d)return false;
 for(F::U k=2;k<=r.d&&k<=r.n;++k)if(r.n%k==0&&r.d%k==0)return false;
 return r.n||r.d==1;
}
int main(){
 for(F::U n=0;n<=16;++n)for(F::U d=1;d<=16;++d){
  F::SIREDWIN s{};
  if(!F::siredwin({n,d},s)||!canonical(s.radius,n,d)||
   !canonical(s.pi_r2,n*n,d*d)||!canonical(s.pi_r3,n*n*n,d*d*d))return 1;
  for(F::U a=0;a<=16;++a)for(F::U b=1;b<=16;++b){
   F::RATIO p{};if(!F::multiply({n,d},{a,b},p)||!canonical(p,n*a,d*b))return 2;
  }
 }
 for(F::U z=1;z<=118;++z)for(F::U a=z;a<=3*z;++a){
  F::ATOM v{};F::U q=0,left=a;
  while(left>=z){left-=z;++q;}
  if(!F::atom(z,a,v)||v.atomic_number!=z||v.mass_number!=a||v.neutrons!=a-z||v.quotient!=q||v.remainder!=left)return 3;
 }
 for(unsigned n=1;n<=64;++n){
  F::U expected=0,actual=0;
  for(unsigned l=0;l<n;++l){
   F::U states=0;
   for(int m=-static_cast<int>(l);m<=static_cast<int>(l);++m)
    for(unsigned spin=0;spin<2;++spin)++states;
   if(!F::subshell(n,l,actual)||actual!=states)return 4;
   expected+=states;
  }
  if(!F::shell(n,actual)||actual!=expected)return 5;
 }
 F::RATIO p{17,19};if(F::multiply({~F::U{0},1},{2,1},p)||p.n!=17||p.d!=19)return 6;
 if(!F::multiply({~F::U{0},2},{2,~F::U{0}},p)||p.n!=1||p.d!=1)return 7;
 return F::RELEASE_HOLD?0:8;
}
