// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_RUSHHOUR.hpp"
namespace C=GLONASS::CONCERTO::TRAFFIC;
namespace A=C::A;
namespace F=C::F;
namespace R=C::R;
namespace T=C::T;
using U=T::U;
using Q=T::Q<4>;
bool make(U n,Q& q){return R::make(false,n,1,q)==R::STATE::EXACT;}
bool eq(const Q& q,U n){Q x{};int cmp=0;return make(n,x)&&T::compare(q,x,cmp)&&cmp==0;}
int main(){
 T::SCOPE scope{1,2,3,4};C::ROW<4> rows[4]{};
 const U arrivals[]={90,120,120,180};
 for(unsigned i=0;i<4;++i){
  auto& r=rows[i];r.source=10+i;r.revision=(i==1||i==2)?2:1;r.route=20+i;
  auto& o=r.observation;o.scope=scope;o.start=i==3?F::WEEK:0;
  r.published=o.start+F::BUCKET+((i==1||i==2)?300:0);o.witnessed=31;
  for(unsigned j=0;j<5;++j)o.source[j]=100+j;
  if(!make(arrivals[i],o.arrivals)||!make(40,o.speed_mph)||!make(100,o.capacity))return 1;
 }
 A::ROW manifest[4]{};for(unsigned i=0;i<4;++i)
  if(C::project(rows[i],manifest[i])!=C::STATUS::EXACT)return 2;
 A::H::Digest seal{};if(!A::digest(manifest,4,seal))return 3;
 C::REPORT<4> report{};const U target=2*F::WEEK,as_of=F::WEEK+300;
 if(C::forecast(scope,rows,4,nullptr,target,as_of,2,report)!=C::STATUS::HOLD||report.forecast_present)return 4;
 if(C::forecast(scope,rows,4,&seal,target,as_of,2,report)!=C::STATUS::EXACT||
 !report.forecast_present||report.ranking.current!=2||report.ranking.superseded!=2||
 report.forecast.samples!=2||!eq(report.forecast.arrivals.mean,150)||
 !eq(report.forecast.arrivals.low,120)||!eq(report.forecast.arrivals.high,180))return 5;
 Q prior{};F::QUEUE<4> q{};
 if(F::queue(prior,report.forecast.arrivals.mean,report.forecast.capacity.mean,q)!=F::STATUS::EXACT||
 !eq(q.waiting,50)||!eq(q.departed,100))return 6;
 if(C::forecast(scope,rows,4,&seal,target,as_of-1,2,report)!=C::STATUS::REJECTED)return 7;
 if(!make(121,rows[2].observation.arrivals)||
 C::forecast(scope,rows,4,&seal,target,as_of,2,report)!=C::STATUS::REJECTED)return 8;
 if(C::project(rows[2],manifest[2])!=C::STATUS::EXACT||!A::digest(manifest,4,seal)||
 C::forecast(scope,rows,4,&seal,target,as_of,2,report)!=C::STATUS::REVIEW||
 report.forecast_present||report.ranking.review!=3)return 9;
 return C::RELEASE_HOLD&&!C::LIVE_DATA&&!C::DURABLE?0:10;
}
