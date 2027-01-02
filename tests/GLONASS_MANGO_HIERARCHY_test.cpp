// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_MANGO_HIERARCHY.hpp"
namespace M=GLONASS::MANGO;
namespace H=M::HIERARCHY;
namespace K=M::KEEPERS;
namespace O=M::O;
H::OSI READY_OSI() noexcept {
 H::OSI o{};for(auto& s:o.layer)s=O::EVIDENCE::RECONCILED;return o;
}
K::FRAME PLANT(unsigned epoch,unsigned revision,unsigned receipt,unsigned previous,unsigned player) noexcept {
 K::EVENT e{};e.season.epoch=epoch;e.season.revision=revision;e.season.tick=revision;
 e.season.receipt=receipt;e.season.previous_receipt=previous;
 O::CANDIDATE c{1,player,100+player,200+player,1,{1}};
 O::DIGEST a{},p{};a.bytes[0]=42;p.bytes[0]=static_cast<unsigned char>(player);
 e.pair={{c,a,2*player,O::EVIDENCE::RECONCILED},{c,a,p,2*player+1,O::EVIDENCE::RECONCILED}};
 return K::ENCODE(e);
}
int main(){
 using H::ROLE;using O::STATUS;
 // Primary has a large bounded archive; static storage avoids native stack limit.
 static H::PRIMARY primary(100);
 H::INTERMEDIATE region(1,100,7,8,9);
 if(primary.ASSIGN({1,7,8,9})!=STATUS::READY||
    region.ASSIGN({10,1,7,11,12})!=STATUS::READY||
    region.ASSIGN({20,1,7,21,22})!=STATUS::READY)return 1;
 H::CLIENT_EVENT e{{{ROLE::CLIENT,10},{ROLE::INTERMEDIATE,1},1,7,11,12},1,PLANT(7,1,101,0,10),READY_OSI()};
 auto bad=e;bad.route.destination={ROLE::PRIMARY,100};
 if(region.RECEIVE(bad)!=STATUS::REJECTED)return 2;
 bad=e;bad.route.fence=13;
 if(region.RECEIVE(bad)!=STATUS::REJECTED)return 3;
 bad=e;bad.osi.layer[0]=O::EVIDENCE::PENDING;bad.osi.layer[6]=O::EVIDENCE::CONTRADICTED;
 if(region.RECEIVE(bad)!=STATUS::REJECTED)return 4;
 bad=e;bad.osi.layer[0]=O::EVIDENCE::PENDING;
 if(region.RECEIVE(bad)!=STATUS::HOLD||region.HISTORY().COUNT())return 5;
 if(region.RECEIVE(e)!=STATUS::READY||region.RECEIVE(e)!=STATUS::REJECTED)return 6;
 H::UPSTREAM up{};H::ACK ack{};
 if(region.EXPORT(READY_OSI(),up)!=STATUS::READY)return 7;
 auto wrong=up;wrong.route.source={ROLE::CLIENT,10};
 if(primary.RECEIVE(wrong,ack)!=STATUS::REJECTED)return 8;
 if(primary.RECEIVE(up,ack)!=STATUS::READY)return 9;
 auto forged=ack;forged.frame.bytes[0]^=1;
 if(region.ACCEPT(forged)!=STATUS::REJECTED||region.CONFIRMED())return 10;
 H::ACK retry{};
 if(primary.RECEIVE(up,retry)!=STATUS::READY||region.ACCEPT(retry)!=STATUS::READY||
    region.ACCEPT(retry)!=STATUS::REJECTED)return 11;
 e={{{ROLE::CLIENT,20},{ROLE::INTERMEDIATE,1},1,7,21,22},1,PLANT(7,2,102,101,20),READY_OSI()};
 if(region.RECEIVE(e)!=STATUS::READY||region.FUSE(3,3,102,103,2,1)!=STATUS::READY)return 12;
 for(unsigned i=2;i<=3;++i){
  if(region.EXPORT(READY_OSI(),up)!=STATUS::READY||primary.RECEIVE(up,ack)!=STATUS::READY||
     region.ACCEPT(ack)!=STATUS::READY||region.CONFIRMED()!=i)return 13;
  K::FRAME disk{};if(!primary.READ(1,i,disk)||!K::EQUAL(disk,K::PREPARE(region.HISTORY(),i)))return 14;
 }
 O::PAR p{};
 if(!region.HISTORY().HARVEST_AT(3,3,0,p)||p.arithmetic.candidate.pr!=20||
    !region.HISTORY().HARVEST_AT(1,1,0,p)||p.arithmetic.candidate.pr!=10)return 15;
 return region.EXPORT(READY_OSI(),up)==STATUS::HOLD?0:16;
}
