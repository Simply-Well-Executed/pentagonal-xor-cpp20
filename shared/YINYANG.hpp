// SPDX-License-Identifier: 0BSD
#pragma once
#include "TIMECULTURA.hpp"
#include "RUSHHOUR.hpp"
namespace GLONASS::YINYANG {
namespace H=RUSHHOUR;namespace T=TRAFFICSTAR;namespace R=T::R;
using U=R::U;template<unsigned N>using Q=R::RATIONAL<N>;
inline constexpr bool RELEASE_HOLD=true;
inline constexpr unsigned SLOTS=288;
enum class STATUS { HOLD,REJECTED,EXACT };
// An explicitly supplied travel profile. No inference from personal activities.
// Authorization covers this specific profile, revision and phase only.
// No mutation, scheduling actuator or optimization of an individual's phase.
template<unsigned N>struct PROFILE {
 T::SCOPE scope{};U subject{},source{},revision{},authorization{};
 unsigned phase{};Q<N> arrivals[SLOTS]{};
};
template<unsigned N>struct DEMAND {
 T::SCOPE scope{};U origin_day{},profiles{};Q<N> slots[SLOTS]{},total{},peak{};
};
template<unsigned N,class V>constexpr STATUS aggregate(const PROFILE<N>*p,U count,T::SCOPE scope,U day,const V&verify,DEMAND<N>&out)noexcept{
 if(!T::valid(scope)||day%86400||(!p&&count))return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 DEMAND<N>d{};d.scope=scope;d.origin_day=day;d.profiles=count;
 for(U i=0;i<count;++i){
 const auto&x=p[i];
 if(!T::same(x.scope,scope)||!x.subject||!x.source||!x.revision||x.phase>=SLOTS)return STATUS::REJECTED;
 if(!x.authorization||!verify.verify(x))return STATUS::HOLD;
 for(U j=0;j<i;++j)if(p[j].subject==x.subject)return STATUS::REJECTED;
 for(unsigned k=0;k<SLOTS;++k){
 if(!T::nonnegative(x.arrivals[k]))return STATUS::REJECTED;
 unsigned dst=(k+x.phase)%SLOTS;
 if(R::sum(d.slots[dst],x.arrivals[k],d.slots[dst])!=R::STATE::EXACT||
 R::sum(d.total,x.arrivals[k],d.total)!=R::STATE::EXACT)return STATUS::HOLD;
 }
 }
 Q<N>check{};
 for(const auto&v:d.slots){
 int cmp=0;if(!T::compare(v,d.peak,cmp)||R::sum(check,v,check)!=R::STATE::EXACT)return STATUS::HOLD;
 if(cmp>0)d.peak=v;
 }
 int cmp=0;if(!T::compare(check,d.total,cmp)||cmp)return STATUS::HOLD;
 out=d;return STATUS::EXACT;
}
template<unsigned N>struct CAPACITY {
 T::SCOPE scope{};U day{};H::BAND<N> slots[SLOTS]{};U source[SLOTS]{};
};
// Import existing RUSHHOUR forecast capacity without substituting traffic demand.
template<unsigned N>constexpr STATUS capacity(const H::FORECAST<N>*f,U count,T::SCOPE scope,U day,U source,CAPACITY<N>&out)noexcept{
 if(!T::valid(scope)||day%86400||day>~U(0)-86100||!source||(!f&&count)||count>SLOTS)return STATUS::REJECTED;
 if(count!=SLOTS)return STATUS::HOLD;
 CAPACITY<N>r{};r.scope=scope;r.day=day;
 for(unsigned i=0;i<SLOTS;++i){
 const auto&x=f[i];if(!T::same(x.scope,scope)||x.target!=day+U(i)*300||x.as_of>day||!H::valid(x.capacity))return STATUS::REJECTED;
 if(!x.samples)return STATUS::HOLD;
 r.slots[i]=x.capacity;r.source[i]=source;
 }
 out=r;return STATUS::EXACT;
}
template<unsigned N>struct REPORT {
 H::QUEUE_BAND<N> ending{};Q<N> mean_departures{},mean_ending{},peak_queue{};
 unsigned possible_overload{},certain_overload{};
};
// Forecast only: no route instruction, schedule command or observed departures.
// Daily profiles are periodic, so offsets wrap inside the synthetic day.
template<unsigned N>constexpr STATUS project(const DEMAND<N>&d,const CAPACITY<N>&c,const Q<N>&initial,REPORT<N>&out)noexcept{
 if(!d.profiles||!T::same(d.scope,c.scope)||d.origin_day!=c.day||!T::nonnegative(initial))return STATUS::REJECTED;
 REPORT<N>r{};r.ending={initial,initial};r.mean_ending=initial;r.peak_queue=initial;
 Q<N>arrivals{};
 for(unsigned i=0;i<SLOTS;++i){
 if(!c.source[i])return STATUS::HOLD;
 if(!T::nonnegative(d.slots[i])||!H::valid(c.slots[i]))return STATUS::REJECTED;
 H::BAND<N>b{d.slots[i],d.slots[i],d.slots[i]};
 H::QUEUE<N>q{};H::QUEUE_BAND<N>next{};
 if(H::queue(r.mean_ending,b.mean,c.slots[i].mean,q)!=H::STATUS::EXACT||
 H::queue_band(r.ending,b,c.slots[i],next)!=H::STATUS::EXACT)return STATUS::HOLD;
 int lo=0,hi=0,peak=0;
 if(!T::compare(b.mean,c.slots[i].high,hi)||!T::compare(b.mean,c.slots[i].low,lo)||
 !T::compare(next.high,r.peak_queue,peak)||
 R::sum(r.mean_departures,q.departed,r.mean_departures)!=R::STATE::EXACT||
 R::sum(arrivals,b.mean,arrivals)!=R::STATE::EXACT)return STATUS::HOLD;
 r.certain_overload+=hi>0;r.possible_overload+=lo>0;
 if(peak>0)r.peak_queue=next.high;
 r.mean_ending=q.waiting;r.ending=next;
 }
 Q<N>a{},b{};int cmp=0;
 if(!T::compare(arrivals,d.total,cmp)||cmp)return STATUS::REJECTED;
 if(R::sum(initial,arrivals,a)!=R::STATE::EXACT||
 R::sum(r.mean_departures,r.mean_ending,b)!=R::STATE::EXACT||
 !T::compare(a,b,cmp)||cmp)return STATUS::HOLD;
 out=r;return STATUS::EXACT;
}
}
