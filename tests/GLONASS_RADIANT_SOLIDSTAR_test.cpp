// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_SOLIDSTAR.hpp"
namespace S=GLONASS::RADIANT::SOLIDSTAR;
namespace C=GLONASS::RADIANT::CROWN;
namespace G=GLONASS::RADIANT::COMPASS;
namespace A=GLONASS::RADIANT::CALCI;
// Independent bounded integer fixture construction and direct polynomial oracle.
constexpr A::Exact integer(unsigned n) noexcept {
 A::Exact x{};x.numerator.limb[0]=n;return x;
}
constexpr bool expected(const A::Exact& x,unsigned n) noexcept {
 return x.kind==A::R::KIND::FINITE&&!x.negative&&
 x.numerator.limb[1]==0&&x.numerator.limb[0]==n&&
 x.denominator.limb[0]==1&&x.denominator.limb[1]==0;
}
constexpr bool test() noexcept {
 const C::Identity id{1,2,3,4};
 const G::Witness ew{5,2,3,{3,0},{0,3},G::Turn::LEFT};
 const G::Witness ns{6,2,3,{0,4},{4,0},G::Turn::RIGHT};
 const C::Input events[3]={{id,1,C::Event::STAGE_EW,ew},
 {id,2,C::Event::STAGE_NS,ns},{id,3,C::Event::CLOSE,{}}};
 S::Trace t{};
 if(!S::initialize(id,{{integer(2)},{integer(3)},{integer(1)}},t)||
 !S::verify(t)||S::closed_candidate(t))return false;
 for(unsigned i=0;i<3;++i){
  unsigned k=i+1;
  if(!S::advance(t,events[i],{integer(k)},t)||!S::verify(t)||
     t.count!=k||static_cast<unsigned>(t.crown.stage)!=k||
     !expected(t.history[i].sample.phase.value,2*k*k+3*k+1)||
     !expected(t.history[i].sample.instantaneous.value,4*k+3))return false;
 }
 if(!S::closed_candidate(t))return false;
 auto bad=t;bad.history[1].sample.phase.value=integer(0);
 if(S::verify(bad)||S::closed_candidate(bad))return false;
 bad=t;bad.history[1].time=bad.history[0].time;
 if(S::verify(bad))return false;
 bad=t;bad.crown.ew.record++;
 if(S::verify(bad))return false;
 bad=t;bad.profile++;
 if(S::verify(bad))return false;
 bad=t;bad.count=4;
 if(S::verify(bad))return false;
 S::Trace partial{};
 if(!S::initialize(id,t.law,partial)||
 !S::advance(partial,events[0],{integer(1)},partial))return false;
 const auto sentinel=t;
 if(S::advance(partial,events[1],{integer(1)},t)||
    S::advance(partial,events[1],{},t)||
    S::advance(partial,events[0],{integer(2)},t)||
    S::advance(sentinel,events[2],{integer(4)},t))return false;
 return S::closed_candidate(t)&&t.count==sentinel.count&&
 S::equal_crown(t.crown,sentinel.crown)&&
 expected(t.history[2].sample.phase.value,28);
}
// Runtime oracle by design: do not enlarge the existing constexpr budget.
int main(){return test()?0:1;}
