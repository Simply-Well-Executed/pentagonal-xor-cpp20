// SPDX-License-Identifier: 0BSD
#include "../shared/AUTOMATION.hpp"
namespace A=GLONASS::AUTOMATION;
namespace T=A::T;namespace B=A::B;namespace C=T::C;
constexpr A::PLAN plan(){
 return {{{C::DOMAIN::OSI,1,2,3,4},5,10,20,30,1,T::LAYER::APPLICATION,T::LAYER::PHYSICAL,T::ROUTE::OFFLOAD,true},
 {1,2,B::DOMAIN_KIND::DEVICE,{11,12,13,14,15},{0,1,2,3,4}},{1,true}};
}
constexpr T::QUALIFICATION qualification(T::FOOTBALL f){
 T::QUALIFICATION q{};q.descriptor=f;q.awaits_route_review=false;
 for(unsigned i=0;i<7;++i)q.layer[i]={static_cast<T::LAYER>(i+1),
 {f.subject,100+2*i,1,false,false,false},{f.subject,101+2*i,2,3,4,false,false}};
 return q;
}
constexpr bool fixture(){
 auto p=plan();A::AUTOMATION a(p);
 A::EVIDENCE x{p.football,51,1,42,100,7,{1,2,3,4},true},y=x;
 y.receipt=52;y.observer=2;
 B::RECEIPT bridge{};if(B::build(p.route,bridge)!=B::STATUS::EXACT)return false;
 if(a.THROW(qualification(p.football))!=T::RESULT::HOLD||a.acquire(x)!=A::STATE::HOLD)return false;
 for(unsigned i=0;i<4;++i)if(!a.advance())return false;
 if(a.advance()||a.acquire({})!=A::STATE::HOLD||a.acquire(x)!=A::STATE::VERIFY)return false;
 for(unsigned i=0;i<4;++i)if(!a.advance())return false;
 if(a.advance()||a.reconcile(y,{})!=A::STATE::HOLD||a.reconcile(y,bridge)!=A::STATE::READY)return false;
 auto q=qualification(p.football);auto pending=q;pending.awaits_route_review=true;
 if(a.THROW(pending)!=T::RESULT::HOLD||a.THROW(q)!=T::RESULT::THROWN)return false;
 if(a.RECLAIM(99)!=T::RESULT::HOLD||a.CATCH({p.football,99,1,true})!=T::RESULT::HOLD)return false;
 if(a.CATCH({p.football,99,1,false})!=T::RESULT::CAUGHT||a.RECLAIM(99)!=T::RESULT::RECLAIMED)return false;
 T::ENTRY out{};if(a.state()!=A::STATE::CLOSED||!a.READ(out)||out.state!=T::STATE::RECLAIMED)return false;
 if(a.THROW(q)!=T::RESULT::HOLD)return false;
 auto reused=y;reused.birth++;
 if(A::COREAEOINGWITHtorque(p,x,reused,bridge)||A::COREAEOINGWITHtorque(p,x,x,bridge))return false;
 auto bad=y;bad.image[3]^=1;
 if(A::COREAEOINGWITHtorque(p,x,bad,bridge))return false;
 bridge.bridge[0].twist.endpoint.positive++;
 return !A::COREAEOINGWITHtorque(p,x,y,bridge);
}
constexpr bool minza_fixture(){
 namespace M=A::MINZA;
 for(unsigned q=0;q<4;++q)for(unsigned r=0;r<2;++r){
  auto p=plan();p.torque={q,r!=0};A::AUTOMATION a(p);
  A::EVIDENCE x{p.football,51,1,42,100,7,{1,2,3,4},true},y=x;
  y.receipt=52;y.observer=2;
  B::RECEIPT bridge{};if(B::build(p.route,bridge)!=B::STATUS::EXACT)return false;
  if(a.minza().boundary!=M::BOUNDARY::ENGINEERING)return false;
  for(unsigned i=0;i<4;++i)if(!a.advance())return false;
  if(a.minza().station!=M::STATION::LOOPBACK0||a.minza().diamond!=M::DIAMOND::OPERATIONS||
     A::LOOPBACK1(a.step(),p.torque)||a.reconcile(y,bridge)!=A::STATE::HOLD||
     a.acquire(x)!=A::STATE::VERIFY)return false;
  for(unsigned i=0;i<4;++i)if(!a.advance())return false;
  if(a.minza().station!=M::STATION::LOOPBACK1||a.minza().diamond!=M::DIAMOND::TECHNOLOGY||
     a.minza().boundary!=M::BOUNDARY::DATAMODEL||a.acquire(x)!=A::STATE::HOLD||
     a.reconcile(y,bridge)!=A::STATE::READY)return false;
 }
 return true;
}
static_assert(minza_fixture());
static_assert(fixture());
int main(){return fixture()&&minza_fixture()?0:1;}
