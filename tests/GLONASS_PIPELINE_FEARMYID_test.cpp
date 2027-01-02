// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_FEARMYID.hpp"
namespace F=GLONASS::PIPELINE::FEARMYID;
namespace T=GLONASS::PIPELINE::THAILONGA;
namespace C=GLONASS::CENTRAL_AXIOM;
constexpr bool ORACLE() noexcept {
 T::FOOTBALL f{{C::DOMAIN::OSI,1,2,3,4},5,6,7,8,9,
 T::LAYER::APPLICATION,T::LAYER::PHYSICAL,T::ROUTE::OFFLOAD,true};
 T::QUALIFICATION q{};q.descriptor=f;q.awaits_route_review=false;
 F::FUNSION s{};s.descriptor=f;
 for(unsigned i=0;i<7;++i){
  q.layer[i]={static_cast<T::LAYER>(i+1),
    {f.subject,10+2*i,1,false,false,false},
    {f.subject,11+2*i,2,3,4,false,false}};
 }
 if(F::RECONCILE(f,q,s).state!=F::RESULT::HOLD)return false;
 for(unsigned i=0;i<28;++i){
  s.halo.cells[i]={f,static_cast<T::LAYER>(i/4+1),
   static_cast<F::OBLIGATION>(i%4+1),100+i,
   10+2*(i/4)+(i%4==3?1:0),i?99+i:0,i+1,F::EVIDENCE::RECONCILED};
  auto r=F::RECONCILE(f,q,s);
  if(r.reconciled!=i+1||r.state!=(i==27?F::RESULT::THROW_ELIGIBLE:F::RESULT::HOLD))
   return false;
 }
 for(unsigned i=0;i<28;++i){
  auto a=s;a.halo.cells[i].state=F::EVIDENCE::MISSING;
  if(F::RECONCILE(f,q,a).state!=F::RESULT::HOLD)return false;
  a=s;a.halo.cells[i].state=F::EVIDENCE::PENDING;
  if(F::RECONCILE(f,q,a).state!=F::RESULT::HOLD)return false;
  a=s;a.halo.cells[i].state=F::EVIDENCE::CONTRADICTED;
  if(F::RECONCILE(f,q,a).state!=F::RESULT::REJECTED)return false;
  a=s;a.halo.cells[i].descriptor.subject.revision++;
  if(F::RECONCILE(f,q,a).state!=F::RESULT::REJECTED)return false;
  a=s;a.halo.cells[i].previous_receipt++;
  if(F::RECONCILE(f,q,a).state!=F::RESULT::REJECTED)return false;
  a=s;a.halo.cells[i].parent_receipt++;
  if(F::RECONCILE(f,q,a).state!=F::RESULT::REJECTED)return false;
 }
 auto a=s;a.halo.cells[27].receipt=a.halo.cells[0].receipt;
 if(F::RECONCILE(f,q,a).state!=F::RESULT::REJECTED)return false;
 T::PIPE pipe;
 q.awaits_route_review=true;
 if(F::THROW(pipe,f,q,s)!=T::RESULT::HOLD||pipe.COUNT()!=0)return false;
 q.awaits_route_review=false;
 if(F::THROW(pipe,f,q,s)!=T::RESULT::THROWN||pipe.COUNT()!=1)return false;
 if(F::THROW(pipe,f,q,s)!=T::RESULT::REJECTED||pipe.COUNT()!=1)return false;
 constexpr int expected[4][4]={{0,8,8,8},{8,0,8,8},{8,8,0,8},{8,8,8,0}};
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)
  if(F::EDGE2(i,j)!=expected[i][j])return false;
 return F::VOLUME_TIMES_SIX()==16&&F::EDGE2(4,0)==-1;
}
static_assert(ORACLE());
int main(){return ORACLE()?0:1;}
