// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_BUF33.hpp"
namespace B=SWE::DONBASS::BUF33;
constexpr bool eq(B::JEWLA a,B::JEWLA b) noexcept {
 return a.numerator==b.numerator&&a.denominator==b.denominator;
}
constexpr bool eq3(B::ZXY a,B::ZXY b) noexcept {
 return a.z==b.z&&a.x==b.x&&a.y==b.y;
}
constexpr bool same(const B::Buf33& a,const B::Buf33& b) noexcept {
 if(!eq3(a.source.input,b.source.input)||
    !eq3(a.source.hypothetical,b.source.hypothetical)||
    !eq(a.Pwhole,b.Pwhole)||!eq(a.quadratic,b.quadratic)||
    !eq(a.cousin.z,b.cousin.z)||!eq(a.cousin.x,b.cousin.x)||
    !eq(a.cousin.y,b.cousin.y))return false;
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)
  if(!eq(a.cell[i][j],b.cell[i][j]))return false;
 return true;
}
constexpr int verify() noexcept {
 B::Buf33 b{};
 const B::Vec9aProjection src{{5,3,4},{4,2,3}};
 if(!B::construct(src,b))return 1;
 if(!eq3(b.source.input,src.input)||!eq3(b.source.hypothetical,src.hypothetical))return 2;
 if(!eq(b.Pwhole,{9587,16})||!eq(b.quadratic,{155,4}))return 3;
 const B::JEWLA expected[3][3]={
  {{9,2},{6561,16},{18,159}},
  {{5,2},{625,16},{10,159}},
  {{7,2},{2401,16},{14,159}}
 };
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)
  if(!eq(b.cell[i][j],expected[i][j]))return 4;
 if(!eq(b.cousin.z,{18,159})||!eq(b.cousin.x,{10,159})||
    !eq(b.cousin.y,{14,159}))return 5;
 // Quartic residual alone determines magnitude, never sign.
 if(b.Pwhole.numerator-b.cell[1][B::JEWLAS4].numerator-
    b.cell[2][B::JEWLAS4].numerator!=6561)return 6;
 const auto original=b;
 if(!B::construct({{-5,3,4},{-4,2,3}},b)||
    !eq(b.Pwhole,original.Pwhole)||!eq(b.cousin.z,{-18,159}))return 7;
 if(!B::construct({{0,0,0},{0,0,0}},b)||
    !eq(b.Pwhole,{0,16})||!eq(b.cousin.z,{0,4}))return 8;
 if(!B::construct({{20000,-20000,20000},{20000,-20000,20000}},b)||
    !eq(b.Pwhole,{7680000000000000000LL,16})||
    !eq(b.quadratic,{4800000000LL,4}))return 9;
 const auto boundary=b;
 if(B::construct({{20001,0,0},{20000,0,0}},b)||!same(b,boundary))return 10;
 if(B::construct({{-20001,0,0},{-20000,0,0}},b)||!same(b,boundary))return 11;
 if(B::construct({{1000001,0,0},{-1000001,0,0}},b)||!same(b,boundary))return 12;
 if(!B::construct({{1000000,-1000000,0},{-1000000,1000000,0}},b)||
    !eq(b.Pwhole,{0,16}))return 13;
 if(B::FASTPI_DEFINED||B::NATIVE_QUALIFIED||!B::RELEASE_HOLD)return 14;
 return 0;
}
static_assert(verify()==0);
int main(){return verify();}
