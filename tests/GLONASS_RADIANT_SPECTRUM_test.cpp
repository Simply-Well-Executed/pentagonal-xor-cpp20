// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_SPECTRUM.hpp"
namespace S=GLONASS::RADIANT::SPECTRUM;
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
constexpr int im[4][4]={{0,0,0,0},{0,-1,0,1},{0,0,0,0},{0,1,0,-1}};
constexpr bool oracle() noexcept {
 // All 3^8 vectors with independent real and imaginary coordinates.
 for(unsigned code=0;code<6561;++code){
  unsigned v=code;int a[4]{},b[4]{};S::Block x{},y{},z{};
  for(unsigned n=0;n<4;++n){
   a[n]=int(v%3)-1;v/=3;b[n]=int(v%3)-1;v/=3;
   x.value[n]={{rat(a[n],3)},{rat(b[n],3)}};
  }
  if(S::forward(x,y)!=S::State::EXACT||S::inverse(y,z)!=S::State::EXACT)return false;
  for(unsigned k=0;k<4;++k){
   int real=0,imag=0;
   for(unsigned n=0;n<4;++n){real+=re[k][n]*a[n]-im[k][n]*b[n];imag+=im[k][n]*a[n]+re[k][n]*b[n];}
   if(!match(y.value[k].i.amplitude,real,3)||!match(y.value[k].q.amplitude,imag,3)||
      !match(z.value[k].i.amplitude,a[k],3)||!match(z.value[k].q.amplitude,b[k],3))return false;
  }
 }
 return true;
}
constexpr bool aliases_and_bins() noexcept {
 S::SampleRate rate{{rat(100)}};C::SignedCycleRate f{};
 const int expected[4]={0,25,-50,-25};
 for(unsigned k=0;k<4;++k)if(S::bin_frequency(rate,k,f)!=S::State::EXACT||!match(f.value,expected[k]))return false;
 for(int a=-200;a<=200;a+=25)for(int b=-200;b<=200;b+=25){
  bool result=false;
  if(S::aliases(rate,{rat(a)},{rat(b)},result)!=S::State::EXACT||result!=((a-b)%100==0))return false;
 }
 // Explicit sampled complex tones f=25 and f=125, fs=100.
 // Both give [1,j,-1,-j] on n=0..3, with all energy in bin one.
 S::Block tone{},bins{};const int a[4]={1,0,-1,0},b[4]={0,1,0,-1};
 for(unsigned n=0;n<4;++n)tone.value[n]={{rat(a[n])},{rat(b[n])}};
 if(S::forward(tone,bins)!=S::State::EXACT)return false;
 for(unsigned k=0;k<4;++k)if(!match(bins.value[k].i.amplitude,k==1?4:0)||!match(bins.value[k].q.amplitude,0))return false;
 bool sentinel=true;
 if(S::aliases({{rat(0)}},{rat(1)},{rat(2)},sentinel)!=S::State::UNDEFINED||!sentinel)return false;
 return S::bin_frequency(rate,4,f)==S::State::UNDEFINED&&match(f.value,-25);
}
constexpr bool rejects() noexcept {
 S::Block x{},out{};out.value[0].i.amplitude=rat(7);
 x.value[2].q.amplitude=rat(1,0);
 if(S::forward(x,out)!=S::State::UNDEFINED||!match(out.value[0].i.amplitude,7))return false;
 x={};C::Exact huge{};huge.numerator.limb[0]=~C::R::W{0};huge.numerator.limb[1]=~C::R::W{0};
 for(auto& z:x.value)z.i.amplitude=huge;
 return S::forward(x,out)==S::State::HOLD&&match(out.value[0].i.amplitude,7);
}
int main(){if(!oracle())return 1;if(!aliases_and_bins())return 2;if(!rejects())return 3;return 0;}
