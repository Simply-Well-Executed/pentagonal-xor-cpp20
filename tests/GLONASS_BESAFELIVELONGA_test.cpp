// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_JEWELAJEWLA.hpp"
namespace B=GLONASS::QUARTZE::BESAFELIVELONGA;
namespace J=GLONASS::QUARTZE::JEWELAJEWLA;
int main(){
 B::GUARD guard;B::RECEIPT receipt{};
 auto p=guard.PREVIEW(B::MAXIMUM-1);
 if(guard.COMMIT(p,B::CHOICE::ADMIT_AND_DEFER,0,1,true,receipt)!=B::RESULT::COMMITTED)return 1;
 p=guard.PREVIEW(2);
 if(p.admit!=1||p.tt!=1||p.state!=B::STATE::PREDICTED_BREACH)return 2;
 if(guard.COMMIT(p,B::CHOICE::UNDECIDED,1,2,true,receipt)!=B::RESULT::PENDING)return 3;
 if(guard.COMMIT(p,B::CHOICE::DECLINE,1,2,true,receipt)!=B::RESULT::DECLINED)return 4;
 if(guard.COMMIT(p,B::CHOICE::ADMIT_AND_DEFER,1,2,true,receipt)!=B::RESULT::PENDING)return 5;
 if(guard.CURRENT()!=B::MAXIMUM-1||guard.REVISION()!=1)return 6;
 auto tampered=p;tampered.tt=0;
 if(guard.COMMIT(tampered,B::CHOICE::ADMIT_AND_DEFER,1,2,false,receipt)!=B::RESULT::REJECTED)return 7;
 if(guard.COMMIT(p,B::CHOICE::ADMIT_AND_DEFER,1,2,false,receipt)!=B::RESULT::COMMITTED)return 8;
 if(guard.CURRENT()!=B::MAXIMUM||receipt.plan.tt!=1)return 9;
 if(guard.COMMIT(p,B::CHOICE::ADMIT_AND_DEFER,1,2,false,receipt)!=B::RESULT::REJECTED)return 10;
 auto max=guard.PREVIEW(~B::U(0));
 if(max.admit||max.tt!=~B::U(0))return 11;
 if(B::PREDICT(B::MAXIMUM+1,0).state!=B::STATE::INVALID)return 12;
 J::POINT point{};B::U index=99;
 if(!J::INDEX({J::EDGE-1,J::EDGE-1,J::EDGE-1},index)||index!=J::CUBE-1)return 13;
 if(!J::POINT_AT(index,point)||point.x!=J::EDGE-1||point.y!=J::EDGE-1||point.z!=J::EDGE-1)return 14;
 if(J::INDEX({J::EDGE,0,0},index)||index!=J::CUBE-1)return 15;
 if(J::POINT_AT(J::CUBE,point)||point.z!=J::EDGE-1)return 16;
 J::PAIR pair{{1,11,{0,1,2}},{2,12,{0,1,2}}};
 if(!J::VALID(pair))return 17;
 pair.ovum_model.identity=1;if(J::VALID(pair))return 18;
 const auto forecast=J::FORECAST({J::EDGE-1,0,J::EDGE},{2,1,1});
 if(forecast.axis[0].tt!=1||forecast.axis[1].state!=B::STATE::SAFE||
    forecast.axis[2].state!=B::STATE::PREDICTED_BREACH)return 19;
 return 0;
}
