// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_FART_RX.hpp"
namespace F=PRINTEXAS::FART_RX;
constexpr bool fixture() {
 F::DEVICE devices[2]={{L"scanner-a",L"Brother"},{L"scanner-b",L"Brother"}};
 F::INVENTORY v{devices,2,2,0};
 unsigned index=99;
 if(!F::select(v,L"scanner-b",index)||index!=1)return false;
 if(F::select(v,L"missing",index)||index!=1)return false;
 devices[1]=devices[0];
 if(F::select(v,L"scanner-a",index)||index!=1)return false;
 v.count=3;
 return !F::select(v,L"scanner-a",index)&&!F::valid_id(L"");
}
static_assert(fixture());
int main(){return fixture()?0:1;}
