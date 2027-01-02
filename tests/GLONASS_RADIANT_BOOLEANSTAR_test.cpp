// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_BOOLEANSTAR.hpp"
namespace B=GLONASS::RADIANT::BOOLEANSTAR;
namespace T=GLONASS::RADIANT::SOLIDSTAR;
namespace C=GLONASS::RADIANT::CROWN;
namespace G=GLONASS::RADIANT::COMPASS;
namespace M=GLONASS::RADIANT::CALCI;
namespace D=B::D;
constexpr M::Exact integer(unsigned n) noexcept {
 M::Exact x{};x.numerator.limb[0]=n;return x;
}
constexpr bool trace(T::Trace& t) noexcept {
 C::Identity id{1,2,3,4};
 G::Witness ew{5,2,3,{3,0},{0,3},G::Turn::LEFT};
 G::Witness ns{6,2,3,{0,4},{4,0},G::Turn::RIGHT};
 C::Input ev[3]={{id,1,C::Event::STAGE_EW,ew},
 {id,2,C::Event::STAGE_NS,ns},{id,3,C::Event::CLOSE,{}}};
 if(!T::initialize(id,{{integer(2)},{integer(3)},{integer(1)}},t))return false;
 for(unsigned i=0;i<3;++i)if(!T::advance(t,ev[i],{integer(i+1)},t))return false;
 return true;
}
constexpr bool oracle() noexcept {
 T::Trace t{};if(!trace(t))return false;
 B::Binding b{t.id,{2,3,9,1,2,3},7,8};
 B::Report r{};
 // Independent ternary oracle for five gate claims; reuse existing wire engine.
 for(unsigned k=0;k<243;++k){
  D::CLAIM claims[5]{};unsigned code=k,p=0,q=0,rej=0;
  for(unsigned i=0;i<5;++i){
   unsigned s=code%3;code/=3;
   claims[i]={static_cast<D::GATE>(i),b.frame,b.transaction,s?B::U(i+1):0,static_cast<D::STATE>(s)};
   if(s)q+=1u<<i;
   if(s==2)p+=1u<<i;
   if(s==1)rej+=1u<<i;
  }
  if(!B::inspect(b,t,{},claims,r)||
   B::outcomes(r).bits!=p||B::receipts(r).bits!=q||
   r.evidence.stars.observed!=q*33||r.evidence.rejected!=rej||
   r.supplied_claims_eligible!=(k==242))return false;
 }
 D::CLAIM claims[5]{};
 for(unsigned i=0;i<5;++i)claims[i]={static_cast<D::GATE>(i),b.frame,b.transaction,i+1,D::STATE::ACCEPTED};
 auto wrong=b;++wrong.cycle.generation;
 if(B::inspect(wrong,t,{},claims,r))return false;
 claims[4].witness=claims[0].witness;
 if(B::inspect(b,t,{},claims,r))return false;
 claims[4].witness=5;
 auto corrupt=t;corrupt.history[1].sample.phase.value=integer(0);
 if(B::inspect(b,corrupt,{},claims,r))return false;
 auto stale=b;++stale.transaction;
 if(B::inspect(stale,t,{},claims,r))return false;
 // Old report retained after rejection; never reuse it as admission.
 return r.supplied_claims_eligible&&r.binding.transaction==7&&
 !B::PUBLICATION_AUTHORIZED&&!B::TIMING_ESTABLISHED&&!B::AUTHENTICATED;
}
int main(){return oracle()?0:1;}
