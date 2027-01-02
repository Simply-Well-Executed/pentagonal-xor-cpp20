// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_PIPELINE_FEARMYID.hpp"
namespace F=GLONASS::PIPELINE::FEARMYID;
namespace T=GLONASS::PIPELINE::THAILONGA;
namespace C=GLONASS::CENTRAL_AXIOM;
namespace FEARMYID_AUDIT {
struct CASE { T::FOOTBALL f{}; T::QUALIFICATION q{}; F::FUNSION s{}; };
constexpr CASE SEED() noexcept {
 CASE a{};
 a.f={{C::DOMAIN::OSI,1,2,3,4},5,6,7,8,9,
 T::LAYER::APPLICATION,T::LAYER::PHYSICAL,T::ROUTE::OFFLOAD,true};
 a.q.descriptor=a.f;a.q.awaits_route_review=false;a.s.descriptor=a.f;
 for(unsigned i=0;i<7;++i)
  a.q.layer[i]={static_cast<T::LAYER>(i+1),
   {a.f.subject,10+2*i,1,false,false,false},
   {a.f.subject,11+2*i,2,3,4,false,false}};
 for(unsigned i=0;i<28;++i)
  a.s.halo.cells[i]={a.f,static_cast<T::LAYER>(i/4+1),
   static_cast<F::OBLIGATION>(i%4+1),100+i,
   10+2*(i/4)+(i%4==3?1:0),i?99+i:0,i+1,F::EVIDENCE::RECONCILED};
 return a;
}
// Independent six-term determinant oracle; coordinates bounded by +/-1.
constexpr int ORIENTATION(F::POINT a,F::POINT b,F::POINT c,F::POINT d) noexcept {
 int x=b.x-a.x,y=b.y-a.y,z=b.z-a.z;
 int p=c.x-a.x,q=c.y-a.y,r=c.z-a.z;
 int u=d.x-a.x,v=d.y-a.y,w=d.z-a.z;
 return x*q*w+y*r*u+z*p*v-z*q*u-y*p*w-x*r*v;
}
constexpr bool GEOMETRY() noexcept {
 auto a=F::VERTICES[0],b=F::VERTICES[1],c=F::VERTICES[2],d=F::VERTICES[3];
 if(ORIENTATION(a,b,c,d)!=-16||ORIENTATION(a,c,b,d)!=16||
    ORIENTATION(a,a,c,d)!=0||F::VOLUME_TIMES_SIX()!=16)return false;
 a.x=-a.x;b.x=-b.x;c.x=-c.x;d.x=-d.x;
 return ORIENTATION(a,b,c,d)==16;
}
// All ordered distinct cell pairs, both missing and pending preceding or
// following explicit contradictions. These are required R01 behaviors.
constexpr bool CELL_COMPOUNDS(unsigned first) noexcept {
 for(unsigned second=0;second<28;++second){
  if(first==second)continue;
  for(unsigned mode=0;mode<2;++mode){
   auto a=SEED();
   a.s.halo.cells[first].state=mode?F::EVIDENCE::PENDING:F::EVIDENCE::MISSING;
   a.s.halo.cells[second].state=F::EVIDENCE::CONTRADICTED;
   if(F::RECONCILE(a.f,a.q,a.s).state!=F::RESULT::REJECTED)return false;
  }
 }
 return true;
}
constexpr bool ALL_COMPOUNDS() noexcept {
 for(unsigned i=0;i<28;++i)if(!CELL_COMPOUNDS(i))return false;
 return true;
}
// Baseline characterization, not a desired policy. A future correction
// must change these expectations in a new fixture revision, not erase history.
constexpr bool KNOWN_LAYER_PRECEDENCE_GAP() noexcept {
 auto a=SEED();
 a.q.layer[0].halo.awaits_integrity_verified=true;
 a.q.layer[6].halo.subject.revision++;
 return F::RECONCILE(a.f,a.q,a.s).state==F::RESULT::HOLD;
}
constexpr bool KNOWN_ROUTE_PRECEDENCE_GAP() noexcept {
 auto a=SEED();a.q.awaits_route_review=true;
 a.q.layer[6].halo.subject.revision++;
 return F::RECONCILE(a.f,a.q,a.s).state==F::RESULT::HOLD;
}
constexpr bool KNOWN_BYPASS() noexcept {
 auto a=SEED();a.s.halo.cells[13].state=F::EVIDENCE::MISSING;
 T::PIPE guarded,direct;
 return F::THROW(guarded,a.f,a.q,a.s)==T::RESULT::HOLD&&guarded.COUNT()==0&&
  direct.THROW(a.f,a.q)==T::RESULT::THROWN&&direct.COUNT()==1;
}
// Demonstrate that distinct valid FUNSION chains project to the same public
// admitted record, and that CATCH/RECLAIM do not require the original chain.
constexpr bool KNOWN_CUSTODY_GAP() noexcept {
 auto a=SEED(),b=a;
 for(unsigned i=0;i<28;++i){
  b.s.halo.cells[i].receipt+=1000;
  if(i)b.s.halo.cells[i].previous_receipt+=1000;
 }
 T::PIPE p,q;
 if(F::THROW(p,a.f,a.q,a.s)!=T::RESULT::THROWN||
    F::THROW(q,b.f,b.q,b.s)!=T::RESULT::THROWN)return false;
 T::ENTRY x{},y{};
 if(!p.READ(0,x)||!q.READ(0,y)||!T::SAME(x.descriptor,y.descriptor)||
    !T::SAME(x.qualification.descriptor,y.qualification.descriptor)||
    x.state!=y.state)return false;
 for(unsigned i=0;i<7;++i)
  if(x.qualification.layer[i].halo.receipt!=y.qualification.layer[i].halo.receipt||
     x.qualification.layer[i].permanence.receipt!=y.qualification.layer[i].permanence.receipt)return false;
 if(p.RECLAIM(a.f.transfer,999)!=T::RESULT::HOLD)return false;
 T::ACK ack{a.f,999,a.f.fence,false};
 if(p.CATCH(ack)!=T::RESULT::CAUGHT||q.CATCH(ack)!=T::RESULT::CAUGHT)return false;
 if(p.RECLAIM(a.f.transfer,998)!=T::RESULT::REJECTED)return false;
 if(p.RECLAIM(a.f.transfer,999)!=T::RESULT::RECLAIMED||
    q.RECLAIM(a.f.transfer,999)!=T::RESULT::RECLAIMED)return false;
 return p.READ(0,x)&&q.READ(0,y)&&x.state==T::STATE::RECLAIMED&&
  y.state==T::STATE::RECLAIMED&&x.completion.completion_receipt==y.completion.completion_receipt;
}
static_assert(GEOMETRY());
static_assert(KNOWN_LAYER_PRECEDENCE_GAP());
static_assert(KNOWN_ROUTE_PRECEDENCE_GAP());
static_assert(KNOWN_BYPASS());
static_assert(KNOWN_CUSTODY_GAP());
// Run the full pair sweep at runtime to avoid compiler constexpr step limits.
}
int main(){
 using namespace FEARMYID_AUDIT;
 return GEOMETRY()&&ALL_COMPOUNDS()&&KNOWN_LAYER_PRECEDENCE_GAP()&&
 KNOWN_ROUTE_PRECEDENCE_GAP()&&KNOWN_BYPASS()&&KNOWN_CUSTODY_GAP()?0:1;
}
