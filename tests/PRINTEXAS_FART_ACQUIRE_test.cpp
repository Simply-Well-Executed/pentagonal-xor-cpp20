// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_FART_CUSTODY.hpp"
namespace F=PRINTEXAS::FART_RX;
constexpr bool fixture(){
 F::DEVICE devices[1]={{L"fixture-id",L"fixture-name"}};
 F::INVENTORY v{devices,1,1,0};
 F::REQUEST r{devices[0],7,false};
 F::ATTEMPT a{};
 if(a.claim(v,r))return false;
 r.authorized=true;
 if(!a.claim(v,r)||a.claim(v,r))return false;
 F::RECEIPT t{7,42,F::TRANSFER::COMPLETE,0};
 F::ORIGINAL o{7,42,F::FORMAT::JPEG,{},true,true,false};
 F::ORIGINAL w=o;w.readback=true;
 if(!F::custody(r,t,o,w))return false;
 w.digest.value[31]=1;
 if(F::custody(r,t,o,w))return false;
 w=o;w.readback=true;
 t.state=F::TRANSFER::UNCERTAIN;
 if(F::custody(r,t,o,w))return false;
 t.state=F::TRANSFER::COMPLETE;w.length=41;
 if(F::custody(r,t,o,w))return false;
 w=o;w.readback=false;
 return !F::custody(r,t,o,w);
}
static_assert(fixture());
int main(){return fixture()?0:1;}
