// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_ARCSTAR.hpp"
namespace A=GLONASS::RADIANT::ARCSTAR;
namespace S=GLONASS::RADIANT::SOLIDSTAR;
namespace C=GLONASS::RADIANT::CROWN;
namespace G=GLONASS::RADIANT::COMPASS;
namespace M=GLONASS::RADIANT::CALCI;
constexpr M::Exact rational(long long n,unsigned d=1) noexcept {
 M::Exact x{};x.negative=n<0;
 x.numerator.limb[0]=static_cast<M::R::W>(n<0?-n:n);
 x.denominator.limb[0]=d;return x;
}
// Independent bounded integer oracle, not the production equality routine.
constexpr bool match(const M::Exact& x,long long n,unsigned d=1) noexcept {
 return x.kind==M::R::KIND::FINITE&&x.negative==(n<0)&&
 !x.numerator.limb[1]&&!x.denominator.limb[1]&&x.denominator.limb[0]&&
 static_cast<unsigned long long>(x.numerator.limb[0])*d==
 static_cast<unsigned long long>(n<0?-n:n)*x.denominator.limb[0];
}
constexpr bool wrap_oracle() noexcept {
 for(int n=-32;n<=32;++n)for(int d=1;d<=16;++d){
  M::Turns out{};
  int rem=n%d;if(rem<0)rem+=d;
  if(A::wrap({rational(n,d)},out)!=A::State::EXACT||
     !match(out.value,rem,d))return false;
 }
 return true;
}
constexpr bool trace(S::Trace& t,int a,int b,int c) noexcept {
 C::Identity id{1,2,3,4};
 G::Witness ew{5,2,3,{3,0},{0,3},G::Turn::LEFT};
 G::Witness ns{6,2,3,{0,4},{4,0},G::Turn::RIGHT};
 C::Input ev[3]={{id,1,C::Event::STAGE_EW,ew},
 {id,2,C::Event::STAGE_NS,ns},{id,3,C::Event::CLOSE,{}}};
 if(!S::initialize(id,{{rational(a)},{rational(b)},{rational(c)}},t))return false;
 for(unsigned i=0;i<3;++i)if(!S::advance(t,ev[i],{rational(i+1)},t))return false;
 return true;
}
constexpr bool arc_oracle() noexcept {
 for(int a=-2;a<=2;++a)for(int b=-3;b<=3;++b){
  S::Trace t{};A::Report r{};
  if(!trace(t,a,b,1)||A::derive(t,r)!=A::State::EXACT||
     !match(r.initial.value,1)||!match(r.terminal.value,9*a+3*b+1)||
     !match(r.total.value,9*a+3*b)||!C::same(r.id,t.id))return false;
  for(int i=0;i<3;++i){
   int delta=a*(2*i+1)+b;
   auto direction=delta<0?A::Direction::NEGATIVE:delta>0?A::Direction::POSITIVE:A::Direction::STILL;
   if(!match(r.arcs[i].delta.value,delta)||!match(r.arcs[i].wrapped.value,0)||
      r.arcs[i].direction!=direction)return false;
  }
 }
 return true;
}
constexpr bool negatives() noexcept {
 M::Turns out{rational(7)};
 if(A::wrap({rational(1,0)},out)!=A::State::UNDEFINED||!match(out.value,7))return false;
 M::Exact huge{};huge.numerator.limb[0]=~M::R::W{0};huge.numerator.limb[1]=~M::R::W{0};
 auto negative=huge;negative.negative=true;
 if(A::difference({huge},{negative},out)!=A::State::HOLD||!match(out.value,7))return false;
 S::Trace t{};A::Report r{};r.total={rational(9)};
 if(A::derive(t,r)!=A::State::UNDEFINED||!match(r.total.value,9))return false;
 if(!trace(t,2,3,1))return false;
 t.history[1].sample.phase.value=rational(0);
 return A::derive(t,r)==A::State::UNDEFINED&&match(r.total.value,9);
}
// Runtime fixtures; no additional constexpr budget or execution claim.
int main(){
 if(!wrap_oracle())return 1;
 if(!arc_oracle())return 2;
 if(!negatives())return 3;
 return 0;
}
