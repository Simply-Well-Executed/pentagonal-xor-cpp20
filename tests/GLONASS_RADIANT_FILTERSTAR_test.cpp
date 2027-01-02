// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_FILTERSTAR.hpp"
namespace F=GLONASS::RADIANT::FILTERSTAR;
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
constexpr bool oracle() noexcept {
 // 81 real kernels with coefficients -1/2,0,1/2; independent convolution.
 for(unsigned code=0;code<81;++code){
  unsigned v=code;int h[4]{};F::Kernel k{};int gain=0;
  for(unsigned j=0;j<4;++j){h[j]=int(v%3)-1;v/=3;k.h[j]=rat(h[j],2);gain+=h[j]<0?-h[j]:h[j];}
  C::Exact bound{};
  if(F::gain_bound(k,bound)!=F::State::EXACT||!match(bound,gain,2))return false;
  for(unsigned pattern=0;pattern<3;++pattern){
   int a[8]{},b[8]{};F::History hist{};
   for(unsigned n=0;n<8;++n){
    a[n]=pattern==0?(n==0?1:0):pattern==1?1:int(n%3)-1;
    b[n]=pattern==0?(n==1?1:0):pattern==1?-1:int((n+1)%3)-1;
    Q::IQ x{{rat(a[n],3)},{rat(b[n],3)}},y{};
    int er=0,ei=0;
    for(unsigned j=0;j<4&&j<=n;++j){er+=h[j]*a[n-j];ei+=h[j]*b[n-j];}
    if(F::step(k,x,hist,y)!=F::State::EXACT||
       !match(y.i.amplitude,er,6)||!match(y.q.amplitude,ei,6))return false;
   }
  }
  GLONASS::RADIANT::SPECTRUM::Block bins{};
  const int re[4]={h[0]+h[1]+h[2]+h[3],h[0]-h[2],h[0]-h[1]+h[2]-h[3],h[0]-h[2]};
  const int im[4]={0,h[3]-h[1],0,h[1]-h[3]};
  if(F::response(k,bins)!=F::State::EXACT)return false;
  for(unsigned j=0;j<4;++j)if(!match(bins.value[j].i.amplitude,re[j],2)||
      !match(bins.value[j].q.amplitude,im[j],2))return false;
 }
 return true;
}
constexpr bool rejects() noexcept {
 F::Kernel k{{rat(1),rat(0),rat(0),rat(0)}};
 F::History hist{};hist.delay[0].i.amplitude=rat(3);
 Q::IQ x{{rat(2)},{rat(0)}},out{{rat(7)},{rat(9)}};
 if(F::step(k,x,hist,hist.delay[0])!=F::State::UNDEFINED||
    !match(hist.delay[0].i.amplitude,3))return false;
 auto bad=k;bad.h[0]=rat(1,0);
 if(F::step(bad,x,hist,out)!=F::State::UNDEFINED||
    !match(out.i.amplitude,7)||!match(hist.delay[0].i.amplitude,3))return false;
 C::Exact huge{};huge.numerator.limb[0]=~C::R::W{0};huge.numerator.limb[1]=~C::R::W{0};
 k.h[0]=huge;
 if(F::step(k,x,hist,out)!=F::State::HOLD||
    !match(out.i.amplitude,7)||!match(out.q.amplitude,9)||
    !match(hist.delay[0].i.amplitude,3))return false;
 return true;
}
int main(){if(!oracle())return 1;if(!rejects())return 2;return 0;}
