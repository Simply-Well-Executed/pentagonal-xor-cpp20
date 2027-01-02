// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_STORMING_RECOVERY.hpp"
namespace S=GLONASS::STORMING::RECOVERY;
namespace L=GLONASS::LITERACY;
namespace X=L::TEXTILE;
namespace D=X::DOWELL;
using S::FLOW;using S::RESULT;using L::EVIDENCE;
int main(){
 X::YAWN::STRAND s{};s.provenance={1,1,1,{}};s.original.size=2;s.original.bytes[0]=65;s.original.bytes[1]=66;
 X::DARNING::FABRIC f{};D::COIL c{};
 if(X::DARNING::WEAVE(s,2,f)!=L::STATUS::READY||D::WIND(f,3,c)!=L::STATUS::READY)return 1;
 D::WITNESS original{s,2,3,EVIDENCE::SUPPORTED};
 static S::CONTROLLER ctrl;
 if(!ctrl.START(10)||!ctrl.REGISTER(1,1,c,original)||!ctrl.REGISTER(2,1,c,original)||ctrl.CIRCULATES(3))return 2;
 S::WITNESS w{{1,1,0,1},FLOW::STORMING,10,0,1,EVIDENCE::SUPPORTED,EVIDENCE::SUPPORTED};
 auto bad=w;bad.scope.length=3;
 if(ctrl.DETECT(bad)!=RESULT::REJECTED||!ctrl.CIRCULATES(1))return 3;
 if(ctrl.DETECT(w)!=RESULT::ADVANCED||ctrl.CIRCULATES(1)||!ctrl.CIRCULATES(2))return 4;
 w.stage=FLOW::PLATELETS;w.previous=10;w.receipt=11;w.tick=2;
 if(ctrl.ADVANCE(w,11)!=RESULT::EXHAUSTED||ctrl.RESERVE()!=10)return 5;
 w.independent=EVIDENCE::UNKNOWN;
 if(ctrl.ADVANCE(w,4)!=RESULT::DEFERRED||ctrl.COUNT()!=1)return 6;
 w.independent=EVIDENCE::SUPPORTED;
 if(ctrl.ADVANCE(w,4)!=RESULT::ADVANCED||ctrl.RESERVE()!=6)return 7;
 if(ctrl.ADVANCE(w,4)!=RESULT::REJECTED)return 8;
 const FLOW stages[]={FLOW::RECONSTRUCTING,FLOW::RECONCILING_MYLIN,FLOW::PROTECTING_MYLAR,FLOW::QUALIFYING_TESTOSTERONE};
 for(auto stage:stages){
  w.stage=stage;w.previous=w.receipt;++w.receipt;++w.tick;
  bad=w;bad.scope.begin=1;
  if(ctrl.ADVANCE(bad)!=RESULT::REJECTED)return 9;
  bad=w;bad.primary=EVIDENCE::CONTRADICTED;bad.independent=EVIDENCE::UNKNOWN;
  if(ctrl.ADVANCE(bad)!=RESULT::REJECTED)return 10;
  if(ctrl.ADVANCE(w)!=RESULT::ADVANCED||ctrl.CIRCULATES(1)||!ctrl.CIRCULATES(2))return 11;
 }
 w.stage=FLOW::RESTORED;w.previous=w.receipt;++w.receipt;++w.tick;
 if(ctrl.ADVANCE(w)!=RESULT::REJECTED)return 12;
 auto damaged=c;damaged.bytes[0]^=1;
 if(ctrl.RESTORE(w,damaged,original)!=RESULT::REJECTED)return 13;
 auto changed=s;changed.original.bytes[0]=67;
 X::DARNING::FABRIC alternate{};D::COIL other{};
 if(X::DARNING::WEAVE(changed,2,alternate)!=L::STATUS::READY||D::WIND(alternate,3,other)!=L::STATUS::READY)return 14;
 D::WITNESS substituted{changed,2,3,EVIDENCE::SUPPORTED};
 if(ctrl.RESTORE(w,other,substituted)!=RESULT::REJECTED)return 15;
 if(ctrl.RESTORE(w,c,original)!=RESULT::ADVANCED||!ctrl.CIRCULATES(1)||!ctrl.CIRCULATES(2))return 16;
 S::EVENT event{};
 if(!ctrl.READ(6,event)||event.after!=FLOW::RESTORED||event.reserve!=6)return 17;
 return ctrl.COUNT()==7&&ctrl.RESERVE()==6?0:18;
}
