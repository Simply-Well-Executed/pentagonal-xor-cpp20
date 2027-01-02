// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_MODULATION.hpp"
namespace M=GLONASS::RADIANT::MODULATION;
namespace C=GLONASS::RADIANT::CALCI;
namespace Q=GLONASS::RADIANT::QUADRATURE;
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
constexpr bool am_oracle() noexcept {
 for(int i=-4;i<=4;++i)for(int q=-4;q<=4;++q)for(int g=0;g<=8;++g){
  Q::IQ z{{rat(i,3)},{rat(q,3)}},y{},back{};
  if(M::am(z,rat(g,2),y)!=M::State::EXACT||
     !match(y.i.amplitude,i*g,6)||!match(y.q.amplitude,q*g,6))return false;
  if(g&&(M::undo_am(y,rat(g,2),back)!=M::State::EXACT||
     !match(back.i.amplitude,i,3)||!match(back.q.amplitude,q,3)))return false;
 }
 return true;
}
constexpr bool pm_oracle() noexcept {
 const int re[4]={3,-4,-3,4},im[4]={4,3,-4,-3};
 for(int n=-16;n<=16;++n){
  int k=n%4;if(k<0)k+=4;
  Q::IQ z{{rat(3)},{rat(4)}},y{},back{};
  if(M::pm(z,{rat(n,4)},y)!=M::State::EXACT||
     !match(y.i.amplitude,re[k])||!match(y.q.amplitude,im[k])||
     M::pm(y,{rat(n,4)},back,true)!=M::State::EXACT||
     !match(back.i.amplitude,3)||!match(back.q.amplitude,4))return false;
 }
 return true;
}
constexpr bool fm_oracle() noexcept {
 for(int p=-8;p<=8;++p)for(int f=-8;f<=8;++f)for(int t=1;t<=8;++t){
  C::Turns end{};C::SignedCycleRate recovered{};
  if(M::fm_step({rat(p,3)},{rat(f,2)},{rat(t,4)},end)!=M::State::EXACT||
     !match(end.value,8*p+3*f*t,24)||
     M::fm_rate({rat(p,3)},end,{rat(t,4)},recovered)!=M::State::EXACT||
     !match(recovered.value,f,2))return false;
 }
 return true;
}
constexpr bool rejects() noexcept {
 Q::IQ z{{rat(3)},{rat(4)}},out{{rat(7)},{rat(9)}};
 C::Turns phase{rat(11)};
 if(M::am(z,rat(-1),out)!=M::State::UNDEFINED||
    M::undo_am(z,rat(0),out)!=M::State::UNDEFINED||
    M::pm(z,{rat(1,8)},out)!=M::State::HOLD||
    M::fm_step({rat(0)},{rat(1)},{rat(0)},phase)!=M::State::UNDEFINED)return false;
 C::Exact huge{};huge.numerator.limb[0]=~C::R::W{0};huge.numerator.limb[1]=~C::R::W{0};
 if(M::am(z,huge,out)!=M::State::HOLD)return false;
 return match(out.i.amplitude,7)&&match(out.q.amplitude,9)&&match(phase.value,11);
}
int main(){if(!am_oracle())return 1;if(!pm_oracle())return 2;if(!fm_oracle())return 3;if(!rejects())return 4;return 0;}
