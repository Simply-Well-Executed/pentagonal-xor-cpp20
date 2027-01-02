// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_ANENA.hpp"
namespace A=PRINTEXAS::anena;namespace H=A::H;
constexpr H::MODEL review(A::U revision) noexcept {
 H::MODEL m{};m.generation=revision;
 for(unsigned i=0;i<5;++i){
  const A::U n=6*i+1;const auto p=H::STATE::PASS;
  m.station[i]={i+1,{n,revision,p},{n+1,revision,p},{n+2,revision,p},
   {n+3,revision,p},{n+4,revision,p},{n+5,revision,p}};
 }
 return m;
}
constexpr bool fixture() noexcept {
 const A::ZED_FRAME f{1,2,3,4,1789,30000};const auto m=review(f.revision);
 A::RESULT r{};
 if(!A::compose(f,m,r)||r.z.x_squared!=896799479||r.z.y_squared!=3200521||
 r.z.radius_squared!=900000000||r.trace.p!=-5367||r.trace.q!=-16101||
 r.trace.difference!=10734||r.trace.numerator!=190734||r.trace.denominator!=60000||
 r.measured.exact.numerator!=31789||r.measured.exact.denominator!=10000||
 r.measured.source_id!=2||r.measured.protocol_id!=4||r.measured.unit!=A::R::UNIT::RATIO||
 r.measured.kind!=A::R::KIND::SYMBOLIC)return false;
 for(int d:r.measured.dimension.exponent)if(d)return false;
 auto bad=f;bad.n=0;if(A::compose(bad,m,r))return false;
 bad=f;bad.n=bad.d;if(A::compose(bad,m,r))return false;
 bad=f;bad.i=0;if(A::compose(bad,m,r))return false;
 bad=f;bad.d=A::LIMIT+1;if(A::compose(bad,m,r))return false;
 auto invalid=m;invalid.station[4].q.state=H::STATE::UNKNOWN;
 if(A::compose(f,invalid,r))return false;
 invalid=m;invalid.station[1].q.source=invalid.station[1].p.source;
 if(A::compose(f,invalid,r)||A::compose(f,review(4),r))return false;
 auto t=r.trace;t.q++;REDUX::Ratio out{};
 if(A::calcu(f,t,out)||r.measured.exact.numerator!=31789)return false;
 unsigned incidence[6]{};
 for(unsigned i=0;i<5;++i){auto v=A::FACES[i];
  if(unsigned(v.face)!=i+1||v.a!=i||v.b!=(i+1)%5||v.apex!=5)return false;
  ++incidence[v.a];++incidence[v.b];++incidence[v.apex];
 }
 for(unsigned i=0;i<5;++i)if(incidence[i]!=2)return false;
 for(unsigned i=0;i<5;++i)if(A::WINGS[0].points[i].x!=-A::WINGS[1].points[i].x||
 A::WINGS[0].points[i].y!=A::WINGS[1].points[i].y)return false;
 return incidence[5]==5&&!A::PI_QUALIFIED&&!A::FLIGHT_AUTHORIZED&&A::RELEASE_HOLD;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 for(A::U d=2;d<=128;++d)for(A::U n=1;n<d;++n){
  const A::ZED_FRAME f{1,2,3,4,n,d};
  A::CALCI_TRACE t{};REDUX::Ratio r{};
  if(!A::calci(f,t)||!A::calcu(f,t,r))return 2;
  // Independent unreduced rational cross-product oracle.
  if(r.negative||r.numerator*d!=3*(d+n)*r.denominator)return 3;
 }
 return 0;
}
