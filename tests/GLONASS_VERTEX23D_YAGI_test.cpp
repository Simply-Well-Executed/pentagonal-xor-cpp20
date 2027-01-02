// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_VERTEX23D_YAGI.hpp"
namespace Y=GLONASS::VERTEX23D::YAGI;
constexpr bool CARDINALS() noexcept {
 constexpr Y::POINT targets[4]={{0,10,0},{10,0,0},{0,-10,0},{-10,0,0}};
 for(unsigned i=0;i<4;++i){
  Y::CAMERA c{};c.direction=static_cast<Y::DIRECTION>(i);
  for(unsigned j=0;j<4;++j)
   if((Y::CLASSIFY(c,targets[j]).status==Y::VISIBILITY::INSIDE)!=(i==j))return false;
 }
 return true;
}
static_assert(CARDINALS());
int main(){
 Y::CAMERA c{};c.near_plane=2;c.far_plane=20;
 if(!CARDINALS()||!Y::GEOMETRY::VALID())return 1;
 if(Y::CLASSIFY(c,{0,1,0}).status!=Y::VISIBILITY::OUTSIDE)return 2;
 if(Y::CLASSIFY(c,{0,21,0}).status!=Y::VISIBILITY::OUTSIDE)return 3;
 if(Y::CLASSIFY(c,{20,20,15}).status!=Y::VISIBILITY::INSIDE)return 4;
 if(Y::CLASSIFY(c,{20,20,16}).status!=Y::VISIBILITY::OUTSIDE)return 5;
 auto p=Y::PROJECT(c,{20,20,15});
 if(p.awaits_projection||p.x.numerator!=p.x.denominator||p.y.numerator!=p.y.denominator)return 6;
 c.projection=Y::PROJECTION::ORTHOGRAPHIC;c.horizontal=10;c.vertical=5;
 if(Y::CLASSIFY(c,{10,2,5}).status!=Y::VISIBILITY::INSIDE||
 Y::CLASSIFY(c,{11,20,5}).status!=Y::VISIBILITY::OUTSIDE)return 7;
 p=Y::PROJECT(c,{-5,2,-5});
 if(p.awaits_projection||p.x.numerator!=-5||p.x.denominator!=10||p.y.numerator!=-5)return 8;
 Y::ARRAY a{};a.count=4;
 a.samples[0]={{0,10,0},100,2,1,Y::ACCESS::AUTHORIZED};
 a.samples[1]={{1,10,0},200,1,2,Y::ACCESS::AUTHORIZED};
 a.samples[2]={{0,10,0},60000,65535,3,Y::ACCESS::DENIED};
 a.samples[3]={{11,10,0},60000,65535,4,Y::ACCESS::AUTHORIZED};
 auto r=Y::DARNING(c,a);
 if(r.awaits_reconciliation||r.admitted!=2||r.value.numerator!=400||r.value.denominator!=3)return 9;
 a.samples[2].access=Y::ACCESS::UNKNOWN;r=Y::DARNING(c,a);
 if(r.awaits_reconciliation||r.value.numerator!=400)return 10;
 a.samples[3].receipt=1;if(!Y::DARNING(c,a).awaits_reconciliation)return 11;
 a.count=33;if(!Y::DARNING(c,a).awaits_reconciliation)return 12;
 c.direction=static_cast<Y::DIRECTION>(4);if(Y::CLASSIFY(c,{0,10,0}).status!=Y::VISIBILITY::INVALID)return 13;
 auto g=Y::GAIN(101,100);if(g.awaits_admission||g.value.numerator!=509||g.value.denominator!=5)return 14;
 if(!Y::GAIN(65535,0).awaits_admission||!Y::GAIN(0,65535).awaits_admission)return 15;
 return 0;
}
