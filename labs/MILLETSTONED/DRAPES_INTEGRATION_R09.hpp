#pragma once
// SPDX-License-Identifier: 0BSD
#include "COREAO_DRAPES_R08.hpp"
#include "Q62_ARITHMETIC_R04.hpp"
namespace milletstoned::lot20 {
constexpr bool drapes_witness(){
 constexpr unsigned weights[]={9,8,7,7,1};
 const unsigned actual[]={lot19::coreao.white,lot19::coreao.black,lot19::coreao.yin,lot19::coreao.yang,lot19::coreao.airgap};
 long long sum=0;
 for(unsigned i=0;i<5;++i){
 if(actual[i]!=weights[i])return false;
 long long raw=0,next=0;
 if(!lot14::q62_encode({static_cast<long long>(actual[i]),32},raw)||
 raw!=static_cast<long long>(lot19::q62_weight(actual[i]))||
 !lot15::qadd(sum,raw,next))return false;
 sum=next;
 }
 return sum==(1LL<<62)&&!lot19::core_visible;
}
static_assert(drapes_witness());
}
