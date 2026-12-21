// SPDX-License-Identifier: 0BSD
#pragma once
#include "TRAFFICSTAR.hpp"
#include "ANNUM.hpp"
namespace GLONASS::RUSHHOUR {
namespace T=TRAFFICSTAR;namespace R=T::R;namespace C=T::C;
using U=T::U;template<unsigned N>using Q=T::Q<N>;
inline constexpr U BUCKET=300,WEEK=604800,MODEL_QUARTERPHASE=691200;
inline constexpr bool RELEASE_HOLD=true;
enum class STATUS { HOLD,REJECTED,EXACT };
enum class ALERT { UNKNOWN,NORMAL,RUSH_HOUR,OVERCAPACITY,INCIDENT,ANOMALY };
template<unsigned N>struct BAND {Q<N> low{},mean{},high{};};
template<unsigned N>constexpr bool valid(const BAND<N>&b)noexcept{
 int x=0,y=0;return T::compare(b.low,b.mean,x)&&T::compare(b.mean,b.high,y)&&x<=0&&y<=0;
}
template<unsigned N>struct FORECAST {T::SCOPE scope{};U target{},as_of{},samples{};BAND<N> arrivals{},speed{},capacity{};};
// Historical same-week-slot empirical mean and min/max envelope; no
// probability coverage claim. Caller supplies complete comparable samples.
// Epoch slots are uniform seconds, not local civil/DST weekly alignment.
template<unsigned N>constexpr STATUS accumulate(BAND<N>&b,const Q<N>&q,U count)noexcept{
 if(!T::nonnegative(q))return STATUS::REJECTED;
 if(!count){b={q,q,q};return STATUS::EXACT;}
 int x=0,y=0;Q<N>sum{};
 if(!T::compare(q,b.low,x)||!T::compare(q,b.high,y)||R::sum(b.mean,q,sum)!=R::STATE::EXACT)return STATUS::HOLD;
 if(x<0)b.low=q;if(y>0)b.high=q;b.mean=sum;return STATUS::EXACT;
}
template<unsigned N>constexpr STATUS forecast(const T::OBSERVATION<N>* data,U count,T::SCOPE scope,U target,U as_of,U minimum,FORECAST<N>&out)noexcept{
 if(!T::valid(scope)||!minimum||target%BUCKET||as_of>target||(!data&&count))return STATUS::REJECTED;
 const auto horizon=::GLONASS::CONCERTO::ANNUM::admit_epoch(as_of,as_of,target);
 if(horizon==::GLONASS::CONCERTO::ANNUM::CONFIDENCE::NULL_STATE)return STATUS::HOLD;
 if(horizon!=::GLONASS::CONCERTO::ANNUM::CONFIDENCE::TRUE_STATE)return STATUS::REJECTED;
 FORECAST<N>f{};f.scope=scope;f.target=target;f.as_of=as_of;
 for(U i=0;i<count;++i){
 const auto&o=data[i];
 if(!T::valid(o)||!T::same(o.scope,scope)||o.start>as_of||as_of-o.start<BUCKET)return STATUS::REJECTED;
 for(U j=0;j<i;++j)if(data[j].start==o.start)return STATUS::REJECTED;
 if(o.start%WEEK!=target%WEEK||o.incident)continue;
 if(accumulate(f.arrivals,o.arrivals,f.samples)!=STATUS::EXACT||
 accumulate(f.speed,o.speed_mph,f.samples)!=STATUS::EXACT||
 accumulate(f.capacity,o.capacity,f.samples)!=STATUS::EXACT)return STATUS::HOLD;
 ++f.samples;
 }
 if(f.samples<minimum)return STATUS::HOLD;
 Q<N>n{};if(R::make(false,f.samples,1,n)!=R::STATE::EXACT)return STATUS::HOLD;
 if(R::quotient(f.arrivals.mean,n,f.arrivals.mean)!=R::STATE::EXACT||
 R::quotient(f.speed.mean,n,f.speed.mean)!=R::STATE::EXACT||
 R::quotient(f.capacity.mean,n,f.capacity.mean)!=R::STATE::EXACT)return STATUS::HOLD;
 out=f;return STATUS::EXACT;
}
// Capacity-limited queue projection assumes work-conserving discharge.
// Departures here are modeled, not observed detector measurements.
template<unsigned N>struct QUEUE {Q<N> waiting{},departed{};};
template<unsigned N>constexpr STATUS queue(const Q<N>&prior,const Q<N>&arrivals,const Q<N>&capacity,QUEUE<N>&out)noexcept{
 if(!T::nonnegative(prior)||!T::nonnegative(arrivals)||!T::nonnegative(capacity))return STATUS::REJECTED;
 Q<N>available{};int cmp=0;
 if(R::sum(prior,arrivals,available)!=R::STATE::EXACT||!T::compare(available,capacity,cmp))return STATUS::HOLD;
 QUEUE<N>r{};r.departed=cmp<=0?available:capacity;
 if(R::difference(available,r.departed,r.waiting)!=R::STATE::EXACT)return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
template<unsigned N>struct QUEUE_BAND {Q<N>low{},high{};};
template<unsigned N>constexpr STATUS queue_band(const QUEUE_BAND<N>&prior,const BAND<N>&arrivals,const BAND<N>&capacity,QUEUE_BAND<N>&out)noexcept{
 int cmp=0;if(!valid(arrivals)||!valid(capacity)||!T::compare(prior.low,prior.high,cmp)||cmp>0)return STATUS::REJECTED;
 QUEUE<N>lo{},hi{};
 if(queue(prior.low,arrivals.low,capacity.high,lo)!=STATUS::EXACT||queue(prior.high,arrivals.high,capacity.low,hi)!=STATUS::EXACT)return STATUS::HOLD;
 out={lo.waiting,hi.waiting};return STATUS::EXACT;
}
template<unsigned N>struct ALERTS {ALERT primary{ALERT::UNKNOWN};bool incident{},anomaly{},overcapacity{},possible_overcapacity{},rush_hour{};};
template<unsigned N>constexpr ALERTS<N> alert(const FORECAST<N>&f,const T::OBSERVATION<N>&o,U now,U max_age,const Q<N>&rush_threshold)noexcept{
 ALERTS<N>r{};
 if(!f.samples||f.as_of>f.target||!T::valid(o)||!T::same(f.scope,o.scope)||o.start!=f.target||now<o.start||now-o.start<BUCKET||now-o.start-BUCKET>max_age||!valid(f.arrivals)||!valid(f.speed)||!valid(f.capacity))return r;
 int al=0,ah=0,sl=0,sh=0,cl=0,ch=0,over=0,possible=0,rush=0;
 if(!T::compare(o.arrivals,f.arrivals.low,al)||!T::compare(o.arrivals,f.arrivals.high,ah)||
 !T::compare(o.speed_mph,f.speed.low,sl)||!T::compare(o.speed_mph,f.speed.high,sh)||
 !T::compare(o.capacity,f.capacity.low,cl)||!T::compare(o.capacity,f.capacity.high,ch)||
 !T::compare(f.arrivals.low,f.capacity.high,over)||!T::compare(f.arrivals.high,f.capacity.low,possible)||
 !T::compare(f.arrivals.mean,rush_threshold,rush))return r;
 r.incident=o.incident;r.anomaly=al<0||ah>0||sl<0||sh>0||cl<0||ch>0;
 r.overcapacity=over>0;r.possible_overcapacity=possible>0;r.rush_hour=rush>=0;
 r.primary=r.incident?ALERT::INCIDENT:r.anomaly?ALERT::ANOMALY:r.overcapacity?ALERT::OVERCAPACITY:r.rush_hour?ALERT::RUSH_HOUR:ALERT::NORMAL;
 return r;
}
// Independent model-calendar coordinates; weekly recurrence stays weekly.
constexpr bool coordinates(U elapsed_seconds,U yurgul_span,C::MODEL_COORD&out)noexcept{return C::model({elapsed_seconds,0},yurgul_span,out);}
}
