// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_THAILONGA.hpp"
namespace T=GLONASS::PIPELINE::THAILONGA;
namespace C=GLONASS::CENTRAL_AXIOM;
constexpr T::QUALIFICATION evidence(T::FOOTBALL f){
 T::QUALIFICATION q{};q.descriptor=f;q.awaits_route_review=false;
 for(unsigned i=0;i<7;++i){
  q.layer[i]={static_cast<T::LAYER>(i+1),
   {f.subject,100+2*i,1,false,false,false},
   {f.subject,101+2*i,2,3,4,false,false}};
 }
 return q;
}
constexpr bool fixture(){
 T::PIPE p{};
 T::FOOTBALL f{{C::DOMAIN::OSI,1,1,1,1},1,10,20,30,1,T::LAYER::APPLICATION,T::LAYER::PHYSICAL,T::ROUTE::OFFLOAD,true};
 auto q=evidence(f);
 auto bad=q;bad.layer[3].halo.awaits_integrity_verified=true;
 if(p.THROW(f,bad)!=T::RESULT::HOLD||p.COUNT()!=0)return false;
 bad=q;bad.layer[3].halo.receipt=bad.layer[0].halo.receipt;
 if(p.THROW(f,bad)!=T::RESULT::REJECTED)return false;
 auto wrong=f;wrong.route=T::ROUTE::NORMAL;
 if(p.THROW(wrong,evidence(wrong))!=T::RESULT::REJECTED)return false;
 if(p.THROW(f,q)!=T::RESULT::THROWN||p.THROW(f,q)!=T::RESULT::REJECTED)return false;
 T::ENTRY out{};if(!p.READ(0,out)||out.state!=T::STATE::IN_FLIGHT)return false;
 if(p.RECLAIM(1,99)!=T::RESULT::HOLD)return false;
 T::ACK a{f,99,0,false};
 if(p.CATCH(a)!=T::RESULT::HOLD)return false;
 a.completed_fence=1;a.descriptor.destination=21;
 if(p.CATCH(a)!=T::RESULT::REJECTED)return false;
 a.descriptor=f;a.awaits_backend_review=true;
 if(p.CATCH(a)!=T::RESULT::HOLD)return false;
 a.awaits_backend_review=false;
 if(p.CATCH(a)!=T::RESULT::CAUGHT||p.CATCH(a)!=T::RESULT::REJECTED||
 p.RECLAIM(1,98)!=T::RESULT::REJECTED||p.RECLAIM(1,99)!=T::RESULT::RECLAIMED||
 p.RECLAIM(1,99)!=T::RESULT::REJECTED)return false;
 for(T::U i=2;i<=16;++i){
  f.transfer=i;f.fence=i;
  if(p.THROW(f,evidence(f))!=T::RESULT::THROWN)return false;
 }
 a={f,99,16,false};if(p.CATCH(a)!=T::RESULT::REJECTED)return false;
 f.transfer=17;f.fence=16;
 if(p.THROW(f,evidence(f))!=T::RESULT::REJECTED)return false;
 f.fence=17;
 return p.THROW(f,evidence(f))==T::RESULT::HOLD&&p.COUNT()==16&&
 p.READ(0,out)&&out.state==T::STATE::RECLAIMED&&out.completion.completion_receipt==99;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
