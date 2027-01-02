// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_DOWELL_TEMPORAL_RECOVERY.hpp"
namespace L=GLONASS::LITERACY;
namespace X=L::TEXTILE;
namespace D=X::DOWELL;
namespace R=D::TELOMERE::LOOP0;
namespace M=GLONASS::MANGO;
namespace O=M::O;
using R::STATE;
constexpr bool ARITHMETIC() noexcept {
 R::SNAPSHOT s{},next{};
 if(R::TRANSITION(s,R::OP::PUNT,42858,42858000000000ULL,133000,10,0,next)!=STATE::READY)return false;
 if(next.extra!=300000||next.reserve||next.rounds!=42858||next.clock.femtoseconds!=42858000000000ULL)return false;
 auto old=next;
 if(R::TRANSITION(old,R::OP::PUNT,1,1,100000,11,0,next)==STATE::READY)return false;
 if(!R::SAME_SNAPSHOT(old,next))return false;
 s.clock={~L::U(0),R::T::FS_PER_SECOND-1};
 return R::TRANSITION(s,R::OP::PUNT,1,1,100000,10,0,next)==STATE::HOLD;
}
static_assert(ARITHMETIC());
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
 static R::SCHEDULER scheduler;
 if(scheduler.START(history,anchor,c,w,{0,0},100)!=STATE::READY)return 3;
 if(scheduler.PUNT(42858,1000000000000ULL,133000,31)!=STATE::READY)return 4;
 auto exhausted=scheduler.READ();
 if(exhausted.reserve||exhausted.clock.seconds!=42||exhausted.clock.femtoseconds!=858000000000000ULL)return 5;
 R::EVENT e{};
 if(!scheduler.READ_EVENT(1,e)||scheduler.ACK(e,L::EVIDENCE::UNKNOWN)!=STATE::HOLD)return 6;
 if(scheduler.REGENERATE(w,100,32,33)!=STATE::HOLD)return 7;
 auto bad=e;bad.after.extra--;
 if(scheduler.ACK(bad,L::EVIDENCE::SUPPORTED)!=STATE::REJECTED)return 8;
 if(scheduler.ACK(e,L::EVIDENCE::SUPPORTED)!=STATE::READY)return 9;
 if(scheduler.REGENERATE(w,99,32,33)!=STATE::HOLD)return 10;
 if(scheduler.REGENERATE(w,100,32,33)!=STATE::READY)return 11;
 if(scheduler.READ().reserve!=300000||scheduler.READ().extra||scheduler.READ().rounds)return 12;
 if(scheduler.PUNT(1,1,133001,34)!=STATE::REJECTED)return 13;
 if(scheduler.PUNT(1,1,133000,34)!=STATE::HOLD)return 14;
 if(!scheduler.READ_EVENT(2,e)||scheduler.ACK(e,L::EVIDENCE::SUPPORTED)!=STATE::READY)return 15;
 if(scheduler.PUNT(1,1,133000,33)!=STATE::REJECTED)return 16;
 if(scheduler.PUNT(1,1,133000,34)!=STATE::READY)return 17;
 if(history.COUNT()!=1||!R::K::EQUAL(anchor.frame,R::K::PREPARE(history,1)))return 18;
 return scheduler.READ().extra==7&&scheduler.COUNT()==3&&scheduler.ACKNOWLEDGED()==2?0:19;
}
