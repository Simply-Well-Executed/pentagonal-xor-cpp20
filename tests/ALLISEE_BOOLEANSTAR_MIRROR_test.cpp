// SPDX-License-Identifier: 0BSD
#include "../shared/ALLISEE_BOOLEANSTAR_MIRROR.hpp"
namespace O=GLONASS::ALLISEE::ODBD;
namespace M=O::MIRROR;
constexpr bool fixture(){
 O::REQUEST req{1,2,3,4,5,6,O::FORMAT::PDF};
 O::REPLICA replicas[3]={{1,req,true},{2,req,true},{3,req,false}};
 M::SAMPLE s{};s.node=1;s.session=1;s.epoch=2;s.sequence=1;s.clock_source=9;s.clock={1,0};
 M::MAILBOX<1> box{};M::SAMPLE copy{};
 if(!box.offer(s)||box.offer(s)||box.dropped()!=1||!box.take(copy)||!M::equal(s,copy)||box.take(copy))return false;
 auto r=M::inspect<2>(s,nullptr,&copy,req,replicas,true,true);
 if(r.health!=M::HEALTH::HEALTHY||r.interval_known)return false;
 if(M::inspect<2>(s,nullptr,nullptr,req,replicas,true,true).health!=M::HEALTH::HOLD)return false;
 auto next=s;next.sequence=2;next.clock={2,0};next.attempts=2;next.accepted=1;next.busy=1;
 next.account.queue.admitted=1;next.account.queue.pending=1;next.lost=1;
 r=M::inspect<2>(next,&s,&next,req,replicas,true,true);
 if(r.health!=M::HEALTH::DEGRADED||!r.interval_known||r.accepted_delta!=1||r.busy_delta!=1||r.lost_delta!=1)return false;
 auto bad=next;bad.account.queue.pending=2;
 if(M::inspect<2>(bad,&s,&bad,req,replicas,true,true).health!=M::HEALTH::CONTRADICTED)return false;
 if(M::inspect<2>(s,&next,&s,req,replicas,true,true).health!=M::HEALTH::CONTRADICTED)return false;
 replicas[1].available=false;
 if(M::inspect<2>(s,nullptr,&s,req,replicas,true,true).health!=M::HEALTH::HOLD)return false;
 replicas[1].available=true;replicas[1].request.object++;
 if(M::inspect<2>(s,nullptr,&s,req,replicas,true,true).health!=M::HEALTH::CONTRADICTED)return false;
 return !M::OPERATIONAL_REPLICA&&!M::VOTING;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
