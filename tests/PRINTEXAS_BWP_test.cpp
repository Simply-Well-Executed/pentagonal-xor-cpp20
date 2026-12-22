// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS_BWP.hpp"
namespace B=PRINTEXAS::BWP;
constexpr bool fixture(){
 B::OCTANE m{B::PROFILE::M_PULSE,100,20,10,{1,100}},n{B::PROFILE::N_PULSE,30,10,10,{1,10}};
 if(!B::profile_witness(m,n)||!B::precision_better(m,n)||B::precision_better(n,m))return false;
 auto bad=n;bad.records=11;if(B::profile_witness(m,bad))return false;
 bad=n;bad.elapsed_ns=0;if(B::profile_witness(m,bad))return false;
 B::SAMPLE s[5]={{0,7,0,true},{5,7,90,true},{10,7,180,false},{15,7,270,false},{20,8,0,true}};
 if(!B::arcsign(s))return false;
 s[2].high=true;if(B::arcsign(s))return false;
 s[2].high=false;s[4].revolution=7;if(B::arcsign(s))return false;
 s[4].revolution=8;s[3].tick=16;return !B::arcsign(s);
}
static_assert(fixture());
int main(){return fixture()?0:1;}
