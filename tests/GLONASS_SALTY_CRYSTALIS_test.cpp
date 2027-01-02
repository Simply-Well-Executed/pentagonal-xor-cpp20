// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_SALTY_CRYSTALIS.hpp"
namespace L=GLONASS::LITERACY;
namespace X=L::TEXTILE;
namespace D=X::DOWELL;
namespace S=D::TELOMERE::SALTY_CRYSTALIS;
namespace R=D::TELOMERE::LOOP0;
namespace M=GLONASS::MANGO;
namespace O=M::O;
using R::STATE;
int main(){
 M::TIMELINE history(7);
 O::CANDIDATE id{1,2,3,4,1,{1}};
 O::DIGEST a{},p{};a.bytes[0]=1;p.bytes[0]=2;
 O::PAR pair{{id,a,21,O::EVIDENCE::RECONCILED},{id,a,p,22,O::EVIDENCE::RECONCILED}};
 unsigned node{};
 if(history.PLANT(7,1,0,0,23,pair,node)!=O::STATUS::READY)return 1;
 R::ANCHOR anchor{7,1,23,3,R::K::PREPARE(history,1)};
 X::YAWN::STRAND s{};s.provenance={1,1,1,{}};s.original.bytes[0]=65;s.original.size=1;
 X::DARNING::FABRIC f{};D::COIL c{};
 if(X::DARNING::WEAVE(s,2,f)!=L::STATUS::READY||D::WIND(f,3,c)!=L::STATUS::READY)return 2;
 D::WITNESS w{s,2,3,L::EVIDENCE::SUPPORTED};
 static S::CONTROLLER ctrl;
 if(ctrl.START(history,anchor,c,w,{0,0},{10,100})!=STATE::READY)return 3;
 if(ctrl.CONSUME(10,5,133000,31)!=STATE::READY||ctrl.READ().reserve!=299930)return 4;
 S::EVENT e{};
 if(!ctrl.READ_EVENT(1,e)||ctrl.ACK(e,L::EVIDENCE::UNKNOWN)!=STATE::HOLD)return 5;
 if(ctrl.SCHEDULE(30,{0,50},32)!=STATE::HOLD)return 6;
 if(ctrl.ACK(e,L::EVIDENCE::SUPPORTED)!=STATE::READY)return 7;
 if(ctrl.SCHEDULE(71,{0,50},32)!=STATE::REJECTED||
 ctrl.SCHEDULE(30,{0,50},32)!=STATE::READY)return 8;
 if(ctrl.READ().reserve!=299930||ctrl.READ().due.femtoseconds!=350)return 9;
 if(ctrl.CONSUME(1,5,133000,34)!=STATE::HOLD)return 10;
 if(!ctrl.READ_EVENT(2,e)||ctrl.ACK(e,L::EVIDENCE::SUPPORTED)!=STATE::READY)return 11;
 S::REPAIR repair{anchor,32,33,30,{0,349},w,L::EVIDENCE::SUPPORTED};
 if(ctrl.COMPLETE(repair,34)!=STATE::HOLD)return 12;
 repair.completed={0,350};repair.independent_review=L::EVIDENCE::UNKNOWN;
 if(ctrl.COMPLETE(repair,34)!=STATE::HOLD)return 13;
 repair.independent_review=L::EVIDENCE::CONTRADICTED;
 if(ctrl.COMPLETE(repair,34)!=STATE::REJECTED)return 14;
 repair.independent_review=L::EVIDENCE::SUPPORTED;repair.original.original.original.bytes[0]=66;
 if(ctrl.COMPLETE(repair,34)!=STATE::REJECTED)return 15;
 repair.original=w;
 if(ctrl.COMPLETE(repair,34)!=STATE::READY||ctrl.READ().reserve!=299960)return 16;
 if(ctrl.COMPLETE(repair,35)!=STATE::REJECTED)return 17;
 if(!ctrl.READ_EVENT(3,e))return 18;
 auto bad=e;bad.after.reserve++;
 if(ctrl.ACK(bad,L::EVIDENCE::SUPPORTED)!=STATE::REJECTED||
 ctrl.ACK(e,L::EVIDENCE::SUPPORTED)!=STATE::READY)return 19;
 if(ctrl.SCHEDULE(1,{0,350},35)!=STATE::READY||ctrl.READ().due.femtoseconds!=450)return 20;
 if(!ctrl.READ_EVENT(4,e)||ctrl.ACK(e,L::EVIDENCE::SUPPORTED)!=STATE::READY)return 21;
 if(ctrl.CANCEL({0,400},36)!=STATE::READY||ctrl.READ().reserve!=299960)return 22;
 if(!ctrl.READ_EVENT(5,e)||ctrl.ACK(e,L::EVIDENCE::SUPPORTED)!=STATE::READY)return 23;
 if(ctrl.CONSUME(1,5,133001,37)!=STATE::REJECTED||
 ctrl.CONSUME(1,5,133000,33)!=STATE::REJECTED)return 24;
 if(ctrl.CONSUME(1,5,133000,37)!=STATE::READY||ctrl.READ().reserve!=299953)return 25;
 return history.COUNT()==1&&R::K::EQUAL(anchor.frame,R::K::PREPARE(history,1))?0:26;
}
