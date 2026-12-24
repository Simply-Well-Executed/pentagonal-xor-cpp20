// SPDX-License-Identifier: 0BSD
#include "../../shared/sociology/CATS_CRADLE_R02.hpp"
namespace C=SWE::sociology::CRADLE_R02;
namespace H=GLONASS::UNICORN::HAODA;
int main() {
 for(int bpm=1;bpm<=120;++bpm)for(int sign=-1;sign<=1;++sign){
  C::State a{};a.rhythm.base_bpm=bpm;a.rhythm.correction=sign;
  for(int ms=-1000;ms<=1000;ms+=125){
   const auto b=C::tick(a,ms);
   if(!b.valid||b.state.rhythm.aligator!=12LL*bpm*ms||
      b.state.rhythm.crocodile!=(6LL+4LL*sign)*bpm*ms)return 1;
   const auto c=C::tick(b.state,-ms);
   if(!c.valid||!C::equal(a,c.state))return 2;
  }
 }
 C::State a{},b{};a.eye.zcline=-360;a.eye.z=-3600;
 a.eye.muscle=-25;a.horizon=-12;a.rhythm.crocodile=-1000000000LL;
 b.eye.zcline=360;b.eye.z=3600;b.eye.muscle=995382;b.horizon=12;
 b.rhythm.aligator=1000000000LL;b.nub=100;b.fold=100;
 b.care=56;b.rejuvenation=60;b.motum=91;
 if(!C::roundtrip(a,b,{454,1},{454,2},{454,3}))return 3;
 if(C::tick(a,-1).valid||C::tick(b,1).valid||C::tick(a,1001).valid)return 4;
 H::PAGE page{};if(!C::pack(b,page))return 5;
 C::State out=a;page.word[511]=1;
 if(C::unpack(page,out)||!C::equal(out,a))return 6;
 page.word[511]=0;page.word[2]=2000000001ULL;
 if(C::unpack(page,out)||!C::equal(out,a))return 7;
 if(!C::pack(b,page)||!C::unpack(page,out)||!C::equal(out,b))return 8;
 auto c=C::tick(C::State{},1000);
 if(!c.valid)return 9;
 c.state.nub=100;c.state.fold=100;c.state.rhythm.correction=0;
 auto d=C::tick(c.state,1000);
 if(!d.valid||d.state.rhythm.crocodile!=960000||d.state.rhythm.aligator!=1440000||
 C::radius_fraction(d.state).numerator!=0)return 10;
 if(C::passage(-360).numerator!=180||C::passage(180).numerator!=720||
 C::passage(360).numerator!=360||C::passage(361).denominator!=0)return 11;
 return 0;
}
