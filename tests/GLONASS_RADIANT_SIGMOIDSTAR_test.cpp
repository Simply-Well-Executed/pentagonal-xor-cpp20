// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_SIGMOIDSTAR.hpp"
namespace S=GLONASS::RADIANT::SIGMOIDSTAR;
namespace M=GLONASS::RADIANT::CALCI;
namespace T=GLONASS::RADIANT::SOLIDSTAR;
namespace C=GLONASS::RADIANT::CROWN;
namespace G=GLONASS::RADIANT::COMPASS;
using U=M::U;
constexpr M::Exact rational(U n,U d=1,bool negative=false) noexcept {
 M::Exact x{};x.negative=negative;
 x.numerator.limb[0]=static_cast<M::R::W>(n);
 x.numerator.limb[1]=static_cast<M::R::W>(n>>32);
 x.denominator.limb[0]=static_cast<M::R::W>(d);
 x.denominator.limb[1]=static_cast<M::R::W>(d>>32);return x;
}
// Independent integer oracle, with all cross-products bounded by 2^64.
constexpr bool match(const M::Exact& x,U n,U d=1) noexcept {
 return x.kind==M::R::KIND::FINITE&&!x.negative&&
 !x.numerator.limb[1]&&!x.denominator.limb[1]&&x.denominator.limb[0]&&
 U(x.numerator.limb[0])*d==n*x.denominator.limb[0];
}
constexpr bool oracle() noexcept {
 for(U d=1;d<=64;++d){
  U previous=0,den=d*d*d;
  for(U n=0;n<=d;++n){
   S::Weights w{},reverse{};
   const U up=n*n*(3*d-2*n),down=den-up;
   if(up<previous||up>den||
      S::evaluate({rational(n,d)},w)!=S::State::EXACT||
      !match(w.s1,up,den)||!match(w.s2,down,den)||
      S::evaluate({rational(d-n,d)},reverse)!=S::State::EXACT||
      !match(reverse.s1,down,den)||!match(reverse.s2,up,den))return false;
   previous=up;
  }
 }
 return true;
}
constexpr bool negatives() noexcept {
 S::Weights out{rational(7),rational(9)};
 if(S::evaluate({rational(1,0)},out)!=S::State::UNDEFINED||
 S::evaluate({rational(1,2,true)},out)!=S::State::UNDEFINED||
 S::evaluate({rational(3,2)},out)!=S::State::UNDEFINED||
 S::evaluate({rational(1,~U{0})},out)!=S::State::HOLD)return false;
 return match(out.s1,7)&&match(out.s2,9);
}
constexpr bool integration() noexcept {
 C::Identity id{1,2,3,4};T::Trace t{};S::Report r{};
 G::Witness ew{5,2,3,{3,0},{0,3},G::Turn::LEFT};
 G::Witness ns{6,2,3,{0,4},{4,0},G::Turn::RIGHT};
 C::Input ev[3]={{id,1,C::Event::STAGE_EW,ew},
 {id,2,C::Event::STAGE_NS,ns},{id,3,C::Event::CLOSE,{}}};
 if(!T::initialize(id,{{rational(2)},{rational(3)},{rational(1)}},t))return false;
 if(S::derive(t,{rational(1,4)},r)!=S::State::UNDEFINED)return false;
 for(unsigned i=0;i<3;++i)
  if(!T::advance(t,ev[i],{rational(i+1)},t))return false;
 if(S::derive(t,{rational(1,4)},r)!=S::State::EXACT||
 !C::same(r.id,id)||r.profile!=S::PROFILE||
 !match(r.weights.s1,5,32)||!match(r.weights.s2,27,32)||
 !match(r.arcs.total.value,27))return false;
 t.history[1].sample.phase.value=rational(0);
 return S::derive(t,{rational(1,2)},r)==S::State::UNDEFINED&&
 match(r.weights.s1,5,32)&&match(r.weights.s2,27,32);
}
int main(){
 if(!oracle())return 1;
 if(!negatives())return 2;
 if(!integration())return 3;
 return 0;
}
