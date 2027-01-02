// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_MULTIPLEX.hpp"
namespace M=GLONASS::RADIANT::MULTIPLEX;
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
constexpr int re[4][4]={{1,1,1,1},{1,0,-1,0},{1,-1,1,-1},{1,0,-1,0}};
constexpr int im[4][4]={{0,0,0,0},{0,1,0,-1},{0,0,0,0},{0,-1,0,1}};
constexpr bool oracle() noexcept {
 for(unsigned mask=0;mask<16;++mask)for(int pattern=0;pattern<5;++pattern){
  M::Plan p{};p.epoch=1;p.block=2;p.rate={{rat(100)}};
  M::Channel channels[4]{};unsigned count=0;int a[4]{},b[4]{};
  // Supply channels in reverse bin order to test explicit routing.
  for(int k=3;k>=0;--k)if(mask&(1u<<k)){
   p.slot[k]={M::U(k+1),M::U(k+11),M::U(k+21)};
   a[k]=pattern?(k-2)*pattern:0;b[k]=pattern?(3-k)*pattern:0;
   channels[count++]={static_cast<unsigned>(k),p.slot[k],{{rat(a[k],3)},{rat(b[k],3)}}};
  }
  M::Composite x{};M::Decoded y{};
  if(M::encode(p,channels,count,x)!=M::State::EXACT||
     M::decode(p,x,y)!=M::State::EXACT)return false;
  for(unsigned n=0;n<4;++n){
   int i=0,q=0;
   for(unsigned k=0;k<4;++k){i+=re[n][k]*a[k]-im[n][k]*b[k];q+=im[n][k]*a[k]+re[n][k]*b[k];}
   if(!match(x.samples.value[n].i.amplitude,i,12)||!match(x.samples.value[n].q.amplitude,q,12)||
      !match(y.bins.value[n].i.amplitude,a[n],3)||!match(y.bins.value[n].q.amplitude,b[n],3)||
      !M::same(y.plan.slot[n],p.slot[n]))return false;
  }
 }
 return true;
}
constexpr bool rejects() noexcept {
 M::Plan p{};p.epoch=1;p.block=2;p.rate={{rat(100)}};p.slot[0]={1,2,3};
 M::Channel c[2]={{0,p.slot[0],{{rat(4)},{rat(0)}}},{0,p.slot[0],{{rat(4)},{rat(0)}}}};
 M::Composite x{};
 if(M::encode(p,c,1,x)!=M::State::EXACT)return false;
 if(M::encode(p,c,2,x)!=M::State::UNDEFINED||
    M::encode(p,nullptr,1,x)!=M::State::UNDEFINED||
    M::encode(p,c,0,x)!=M::State::UNDEFINED||
    !match(x.samples.value[0].i.amplitude,1))return false;
 auto bad=p;bad.slot[1]={1,4,5};
 if(M::valid(bad))return false;
 bad=p;bad.slot[1]={2,2,3};if(M::valid(bad))return false;
 bad=p;bad.slot[1]={0,4,0};if(M::valid(bad))return false;
 M::Decoded y{};y.bins.value[0].i.amplitude=rat(9);
 bad=p;++bad.block;
 if(M::decode(bad,x,y)!=M::State::UNDEFINED)return false;
 x.samples.value[0].i.amplitude=rat(2);
 if(M::decode(p,x,y)!=M::State::UNDEFINED||!match(y.bins.value[0].i.amplitude,9))return false;
 return true;
}
int main(){if(!oracle())return 1;if(!rejects())return 2;return 0;}
