// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_COMPASS.hpp"
namespace C=GLONASS::RADIANT::COMPASS;
// Independent matrix oracle, rather than production switch expressions.
constexpr int matrices[4][4]={{1,0,0,1},{0,-1,1,0},{-1,0,0,-1},{0,1,-1,0}};
constexpr bool oracle() noexcept {
 for(int x=-16;x<=16;++x)for(int y=-16;y<=16;++y)
 for(unsigned k=0;k<4;++k){
  C::Vector v{x,y},r{},back{};
  C::Turn inv{};
  const auto& m=matrices[k];
  if(!C::rotate(v,static_cast<C::Turn>(k),r)||
     r.east!=m[0]*x+m[1]*y||r.north!=m[2]*x+m[3]*y||
     !C::inverse(static_cast<C::Turn>(k),inv)||
     !C::rotate(r,inv,back)||back.east!=x||back.north!=y||
     r.east*r.east+r.north*r.north!=x*x+y*y)return false;
  for(unsigned j=0;j<4;++j){
   C::Vector sequential{},combined{};
   if(!C::rotate(r,static_cast<C::Turn>(j),sequential)||
      !C::rotate(v,static_cast<C::Turn>((k+j)%4),combined)||
      sequential.east!=combined.east||sequential.north!=combined.north)return false;
  }
 }
 return true;
}
constexpr bool negatives() noexcept {
 C::Vector out{7,8};
 C::Metric m{9,10};
 C::Witness w{1,2,3,{1,2},{-2,1},C::Turn::LEFT};
 if(C::unit(static_cast<C::Direction>(9),out)||
    C::rotate({-C::LIMIT-1,0},C::Turn::ZERO,out)||
    C::metric({0,C::LIMIT+1},{1,0},m)||
    C::witness(0,2,3,{1,2},C::Turn::LEFT,w)||
    out.east!=7||out.north!=8||m.dot!=9||m.determinant!=10||
    !C::check(w,1,2,3))return false;
 return !C::check(w,1,2,4)&&!C::check(w,2,2,3);
}
static_assert(negatives());
int main(){
 if(!C::regression())return 1;
 if(!oracle())return 2;
 if(!negatives())return 3;
 return 0;
}
