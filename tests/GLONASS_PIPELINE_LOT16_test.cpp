// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_LOT16.hpp"
namespace L=GLONASS::PIPELINE::LOT16;
constexpr bool independent_expected() noexcept {
 L::RECORD original{{11,12,13,14,15,16},{-100,200,-300}};
 auto t=L::TWEAK(original,{100,-200,300},14);
 if(!t.valid||t.after.point.x||t.after.point.y||t.after.point.z||
    t.before.point.x!=-100||t.after.custody.source!=11||
    t.after.custody.identity!=12||t.after.custody.frame!=16)return false;
 L::VE66A g;
 for(unsigned row=0;row<6;++row)for(unsigned col=0;col<6;++col){
  auto r=original;r.custody.identity=1+row*6+col;
  r.point={static_cast<L::I>(row),static_cast<L::I>(col),-1};
  if(!g.PUT(row,col,r))return false;
 }
 for(unsigned row=0;row<6;++row)for(unsigned col=0;col<6;++col){
  L::RECORD r{};
  if(!g.READ(row,col,r)||r.custody.identity!=1+row*6+col||
    r.point.x!=row||r.point.y!=col||r.point.z!=-1)return false;
 }
 L::RECORD out=original;
 return !g.READ(6,0,out)&&L::SAME(out.point,original.point)&&
        !L::TWEAK(original,{0,0,0},13).valid;
}
static_assert(independent_expected());
int main(){return L::FIXTURES()&&independent_expected()?0:1;}
