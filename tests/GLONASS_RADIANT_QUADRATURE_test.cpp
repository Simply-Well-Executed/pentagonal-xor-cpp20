// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_QUADRATURE.hpp"
namespace Q=GLONASS::RADIANT::QUADRATURE;
namespace C=GLONASS::RADIANT::CALCI;
constexpr C::Exact rat(int n,unsigned d=1) noexcept {
 C::Exact x{};x.negative=n<0;x.numerator.limb[0]=static_cast<unsigned>(n<0?-n:n);
 x.denominator.limb[0]=d;return x;
}
constexpr bool match(const C::Exact& x,int n,unsigned d=1) noexcept {
 return x.kind==C::R::KIND::FINITE&&x.negative==(n<0)&&
 !x.numerator.limb[1]&&!x.denominator.limb[1]&&x.denominator.limb[0]&&
 static_cast<unsigned long long>(x.numerator.limb[0])*d==
 static_cast<unsigned long long>(n<0?-n:n)*x.denominator.limb[0];
}
constexpr int matrix[4][4]={{1,0,0,1},{0,-1,1,0},{-1,0,0,-1},{0,1,-1,0}};
constexpr bool oracle() noexcept {
 for(int i=-8;i<=8;++i)for(int q=-8;q<=8;++q)for(unsigned k=0;k<4;++k){
  Q::IQ z{{rat(i,3)},{rat(q,3)}},r{},back{};C::Exact p{},n{};
  auto t=static_cast<Q::Turn>(k);const auto& m=matrix[k];
  int a=m[0]*i+m[1]*q,b=m[2]*i+m[3]*q;
  if(!Q::rotate(z,t,r)||!match(r.i.amplitude,a,3)||!match(r.q.amplitude,b,3)||
     !Q::inverse(r,t,back)||!match(back.i.amplitude,i,3)||!match(back.q.amplitude,q,3)||
     !Q::project(z,t,p)||!match(p,a,3)||
     Q::norm2(r,n)!=Q::State::EXACT||!match(n,i*i+q*q,9))return false;
 }
 return true;
}
constexpr bool boundaries() noexcept {
 Q::Turn t=Q::Turn::HALF;
 for(int n=-16;n<=16;++n){
  int k=n%4;if(k<0)k+=4;
  if(Q::quarter({rat(n,4)},t)!=Q::State::EXACT||static_cast<unsigned>(t)!=static_cast<unsigned>(k))return false;
 }
 t=Q::Turn::HALF;
 if(Q::quarter({rat(1,8)},t)!=Q::State::HOLD||t!=Q::Turn::HALF)return false;
 Q::IQ z{{rat(3)},{rat(4)}},out=z;C::Exact p=rat(9);
 if(Q::rotate(z,static_cast<Q::Turn>(9),out)||!match(out.i.amplitude,3))return false;
 C::PhaseLaw law{{rat(0)},{rat(1)},{rat(0)}};
 if(Q::modeled_projection(z,law,{10},{250000010},p)!=Q::State::EXACT||!match(p,-4))return false;
 if(Q::modeled_projection(z,law,{10},{125000010},p)!=Q::State::HOLD||!match(p,-4))return false;
 if(Q::modeled_projection(z,law,{10},{9},p)!=Q::State::UNDEFINED||!match(p,-4))return false;
 Q::IQ invalid=z;invalid.q.amplitude=rat(1,0);
 if(Q::norm2(invalid,p)!=Q::State::UNDEFINED||!match(p,-4))return false;
 return !Q::rotate(invalid,Q::Turn::LEFT,out)&&match(out.i.amplitude,3);
}
int main(){if(!oracle())return 1;if(!boundaries())return 2;return 0;}
