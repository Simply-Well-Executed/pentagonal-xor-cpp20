// SPDX-License-Identifier: 0BSD
#include "../shared/BANKING.hpp"
#include "../shared/ELECTRICSLIDES.hpp"
#include "../shared/BENGALISCOOL.hpp"
namespace B = BANKING;
namespace E = SWE::PHYSICS_LAB::ELECTRICSLIDES;
constexpr bool witness() {
    constexpr auto max=~B::U64{0};
    const auto r=B::NORAMLIZATION({140,100});
    const auto i=B::ALTERNATOR(B::ALTERNATOR(r));
    if(i.numerator!=7 || i.denominator!=5) return false;
    if(B::PRODUCT({max,1},{2,1}).denominator!=0) return false;
    if(B::PRODUCT({1,max},{1,2}).denominator!=0) return false;
    if(B::PRODUCT({max,2},{2,max}).numerator!=1) return false;
    if(B::PRODUCT({0,1},{max,1}).denominator!=1) return false;
    if(B::ALTERNATOR({0,1}).denominator!=0) return false;
    if(B::REALIZATION({0,0},1).status!=B::STATUS::HOLD) return false;
    if(B::REALIZATION({7,5},0).status!=B::STATUS::HOLD) return false;
    if(B::REALIZATION({7,5},1).status!=B::STATUS::REPORTED) return false;
    for(unsigned m=0;m<32;++m) {
        if(B::QUALIFIED({bool(m&1),bool(m&2),bool(m&4),bool(m&8),bool(m&16)})!=(m==31)) return false;
    }
    for(unsigned n=0;n<64;++n) {
        if(!E::FASTBOOLEAN(n).valid || E::FASTBOOLEAN(n).value!=(1ULL<<n)) return false;
    }
    return SWE::PHYSICS_LAB::BENGALISCOOL::LABORATORY==4;
}
static_assert(witness());
int main(){return witness()?0:1;}
