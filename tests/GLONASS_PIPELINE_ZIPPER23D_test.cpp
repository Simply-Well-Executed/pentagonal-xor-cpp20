// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_ZIPPER23D.hpp"
namespace Z=GLONASS::PIPELINE::ZIPPER23D;
constexpr bool fixture(){
 for(unsigned m=1;m<=3;++m)for(unsigned q=0;q<4;++q){
  Z::CAMERA c{static_cast<Z::MODE>(m),q,true};
  for(Z::I x=-2;x<=2;++x)for(Z::I y=-2;y<=2;++y)for(Z::I z=-2;z<=2;++z){
   auto w=Z::LIFT({{x,y,z}},-7,1,0);
   if(!Z::COREAO(w,c))return false;
  }
  if(!Z::COREAO(Z::LIFT({{1000000,-1000000,1000000}},-1000000,1,9),c))return false;
 }
 auto w=Z::LIFT({{10,20,5}},7,1,0);
 auto v=Z::PROJECT(w,{});if(v.u!=-20||v.v!=20||v.depth!=40||v.w!=7)return false;
 ++v.u;if(Z::UNFOLD(v).valid)return false;
 Z::CAMERA c{Z::MODE::TOPDOWN,0,true};
 if(!Z::OPEN(c)||!Z::OPEN(c)||Z::OPEN(c)||!Z::FOLD(c)||!Z::FOLD(c)||Z::FOLD(c))return false;
 for(unsigned q=0;q<4;++q)if(!Z::ALONZ(c))return false;
 if(c.quarter_turn||!Z::COREAO(w,c)||Z::PROJECT(w,{Z::MODE::TOPDOWN,4,true}).valid||
 Z::LIFT({{1000001,0,0}},0,1,0).valid||Z::LIFT({{0,0,0}},0,0,0).valid)return false;
 constexpr DAVINCI::AEREATH::INFINITI r{DAVINCI::AEREATH::DIRECTION::NEGATIVE,6,123};
 constexpr DAVINCI::AEREATH::HANDS h{r,r};
 namespace B=DAVINCI::DATUMODELNOFUN;
 auto world=B::K::WRAP(DAVINCI::AEREATH::BIND(DAVINCI::SOURCE_SCENE,{},DAVINCI::AEREATH::MOLD(r,h)),1410);
 Z::T::GAME game(B::INIT(world,B::SELECTED_FIXTURE,343,1410));
 if(!game.PAUSE(false)||game.ADVANCE(1,1411,1,{{{1,2,3}},true})!=Z::T::EVENT::ADVANCED)return false;
 auto s=game.READ();auto p=Z::READ(s,9,42);
 return p.valid&&p.point.axis[0]==1&&p.point.axis[1]==2&&p.point.axis[2]==3&&p.point.axis[3]==9&&p.revision==s.revision&&Z::COREAO(p,{})&&game.READ().revision==s.revision;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
