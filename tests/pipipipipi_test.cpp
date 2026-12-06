// SPDX-License-Identifier: 0BSD
#include "../shared/PiPiPiPiPi.hpp"
namespace P=PiPiPiPiPi;
constexpr bool check() noexcept {
for(unsigned i=0;i<P::STEPS;++i){
auto r=P::SPINNER({P::HAIR::BANTU_KNOTS,P::AESTHETIC::CUTE,P::PRESENTATION::MALE,i,-90});
if(!r.valid||r.rotation!=270||r.instruction->max_removal_eighth_inches)return false;
if(P::PERMIT_REMOVAL({P::HAIR::BANTU_KNOTS,P::AESTHETIC::CUTE,P::PRESENTATION::MALE,i,0},true,true,1))return false;
}
return true;
}
static_assert(check());
constexpr P::VIEW bob{P::HAIR::BOB,P::AESTHETIC::DRAB,P::PRESENTATION::ALL,6,0};
static_assert(P::PERMIT_REMOVAL(bob,true,true,1));
static_assert(!P::PERMIT_REMOVAL(bob,false,true,1));
static_assert(!P::PERMIT_REMOVAL(bob,true,false,1));
static_assert(!P::PERMIT_REMOVAL(bob,true,true,2));
static_assert(!P::SPINNER({P::HAIR::BOB,P::AESTHETIC::DRAB,P::PRESENTATION::ALL,9,0}).valid);
static_assert(!P::SPINNER({P::HAIR::PIXIE,P::AESTHETIC::CUTE,P::PRESENTATION::FEMALE,0,0}).valid);
int main(){return check()?0:1;}
