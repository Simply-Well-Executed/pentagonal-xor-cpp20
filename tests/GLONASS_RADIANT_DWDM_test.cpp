// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_DWDM.hpp"
namespace D=GLONASS::RADIANT::DWDM;
namespace C=GLONASS::RADIANT::CALCI;
constexpr bool grid_oracle() noexcept {
 // Independent oracle in units of 6.25 GHz: anchor = 30896 units.
 for(int n=-64;n<=64;++n)for(unsigned m=1;m<=16;++m){
  D::Bounds b{};
  if(!D::bounds({n,m},b)||
     b.center/6250000000ULL!=D::U(30896+n)||
     b.lower!=D::U(30896+n-int(m))*6250000000ULL||
     b.upper!=D::U(30896+n+int(m))*6250000000ULL||
     b.width!=D::U(m)*12500000000ULL||
     b.center!=D::U(30896+n)*6250000000ULL)return false;
 }
 return true;
}
constexpr bool overlap_oracle() noexcept {
 for(int a=-8;a<=8;++a)for(int b=-8;b<=8;++b)
 for(unsigned m=1;m<=4;++m)for(unsigned n=1;n<=4;++n){
  D::Bounds x{},y{};
  int distance=a>b?a-b:b-a;
  if(!D::bounds({a,m},x)||!D::bounds({b,n},y)||
     D::overlap(x,y)!=(distance<int(m+n)))return false;
 }
 return true;
}
constexpr bool plans() noexcept {
 D::Plan p{};p.epoch=1;
 if(!D::append(p,{1,1,1,1,1,{0,2}},p)||
    !D::append(p,{1,1,2,1,2,{4,2}},p))return false;
 // Same fiber/direction overlap rejected; separate modeled resources allowed.
 if(D::append(p,{1,1,3,1,3,{1,1}},p)||p.count!=2)return false;
 if(!D::append(p,{1,2,3,1,3,{1,1}},p)||
    !D::append(p,{2,1,4,1,4,{1,1}},p))return false;
 if(D::append(p,{3,1,4,2,5,{1,1}},p)||
    D::append(p,{3,1,5,1,4,{1,1}},p)||
    D::append(p,{3,0,5,1,5,{1,1}},p)||p.count!=4)return false;
 for(unsigned k=4;k<16;++k)
  if(!D::append(p,{D::U(k+1),1,k+1,1,k+1,{0,1}},p))return false;
 return !D::append(p,{18,1,18,1,18,{0,1}},p)&&p.count==16&&D::valid(p);
}
constexpr bool boundaries() noexcept {
 D::Bounds b{1,2,3,4};
 if(D::bounds({4097,1},b)||D::bounds({-4097,1},b)||
    D::bounds({0,0},b)||D::bounds({0,4097},b)||b.center!=2)return false;
 if(!D::bounds({-4096,4096},b)||!D::bounds({4096,4096},b))return false;
 C::Metres w{};
 if(D::vacuum_wavelength({0,1},w)!=D::State::EXACT||
 !C::J::equal(w.value,false,149896229ULL,96550000000000ULL))return false;
 return D::vacuum_wavelength({0,0},w)==D::State::UNDEFINED&&
 C::J::equal(w.value,false,149896229ULL,96550000000000ULL);
}
int main(){if(!grid_oracle())return 1;if(!overlap_oracle())return 2;if(!plans())return 3;if(!boundaries())return 4;return 0;}
