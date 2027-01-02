// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_FAECALCULATOR.hpp"
namespace F=PRINTEXAS::FAECALCULATOR;
constexpr bool fixture(){
 F::RESULT r{};
 if(!F::calculate({{3,2},6,13,2,1},r))return false;
 if(r.jig.pi_r2.n!=9||r.jig.pi_r2.d!=4||r.jig.pi_r3.n!=27||r.jig.pi_r3.d!=8||
 r.isotope.neutrons!=7||r.isotope.quotient!=2||r.isotope.remainder!=1||
 r.subshell_capacity!=6||r.shell_capacity!=8)return false;
 if(F::calculate({{3,0},6,13,2,1},r)||F::calculate({{~F::U{0},1},6,13,2,1},r)||
 F::calculate({{1,1},0,13,2,1},r)||F::calculate({{1,1},6,5,2,1},r)||
 F::calculate({{1,1},6,13,2,2},r)||r.jig.pi_r3.n!=27)return false;
 F::EXPLORATORY_PLANQUE x{};
 if(!F::planque(6,13,x)||x.nanometres.n!=1000||x.nanometres.d!=3)return false;
 F::U c{};
 for(unsigned l=0;l<5;++l)if(!F::subshell(5,l,c)||c!=4*l+2)return false;
 for(unsigned n=1;n<=10;++n){
  F::U total=0;
  for(unsigned l=0;l<n;++l){if(!F::subshell(n,l,c))return false;total+=c;}
  if(!F::shell(n,c)||total!=c)return false;
 }
 return !F::shell(~0u,c)&&F::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
