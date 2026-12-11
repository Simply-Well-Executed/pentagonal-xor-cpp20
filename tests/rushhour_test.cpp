// SPDX-License-Identifier: 0BSD
#include "../shared/RUSHHOUR.hpp"
namespace {
namespace H=GLONASS::RUSHHOUR;
namespace T=H::T;
using H::STATUS;
using Q=H::Q<4>;
constexpr Q q(H::U n,H::U d=1)noexcept{Q x{};H::R::make(false,n,d,x);return x;}
constexpr bool eq(const Q&a,const Q&b)noexcept{int c=0;return T::compare(a,b,c)&&c==0;}
constexpr T::OBSERVATION<4> obs(H::U start,H::U arrivals,H::U speed,H::U capacity,bool incident=false)noexcept{
 T::OBSERVATION<4> o{};o.scope={1,2,3,4};o.start=start;o.witnessed=31;
 for(unsigned i=0;i<5;++i)o.source[i]=i+1;
 o.arrivals=q(arrivals);o.speed_mph=q(speed);o.capacity=q(capacity);o.occupancy=q(1,4);o.incident=incident;return o;
}
constexpr bool fixtures()noexcept{
 constexpr H::U w=H::WEEK;
 T::OBSERVATION<4> data[]{obs(0,100,50,120),obs(w,140,40,100),obs(2*w,500,10,30,true),obs(w+300,900,5,10)};
 H::FORECAST<4> f{};
 if(H::forecast(data,4,data[0].scope,3*w,3*w,2,f)!=STATUS::EXACT||f.samples!=2||
 !eq(f.arrivals.low,q(100))||!eq(f.arrivals.mean,q(120))||!eq(f.arrivals.high,q(140))||
 !eq(f.speed.mean,q(45))||!eq(f.capacity.mean,q(110)))return false;
 if(H::forecast(data,4,data[0].scope,3*w,3*w,3,f)!=STATUS::HOLD)return false;
 auto duplicate=data[1];data[1]=data[0];
 if(H::forecast(data,4,data[0].scope,3*w,3*w,2,f)!=STATUS::REJECTED)return false;data[1]=duplicate;
 if(H::forecast(data,4,data[0].scope,3*w,w,2,f)!=STATUS::REJECTED)return false;
 H::QUEUE<4> queue{};
 if(H::queue(q(20),q(140),q(100),queue)!=STATUS::EXACT||!eq(queue.waiting,q(60))||!eq(queue.departed,q(100)))return false;
 if(H::queue(q(60),q(10),q(100),queue)!=STATUS::EXACT||!eq(queue.waiting,q(0))||!eq(queue.departed,q(70)))return false;
 H::QUEUE_BAND<4> band{};
 if(H::queue_band(H::QUEUE_BAND<4>{q(0),q(20)},f.arrivals,f.capacity,band)!=STATUS::EXACT||
 !eq(band.low,q(0))||!eq(band.high,q(60)))return false;
 auto o=obs(3*w,120,45,110);
 auto a=H::alert(f,o,3*w+300,60,q(115));
 if(a.primary!=H::ALERT::RUSH_HOUR||a.overcapacity||!a.possible_overcapacity)return false;
 o.speed_mph=q(20);a=H::alert(f,o,3*w+300,60,q(115));
 if(a.primary!=H::ALERT::ANOMALY||a.incident)return false;
 o.incident=true;if(H::alert(f,o,3*w+300,60,q(115)).primary!=H::ALERT::INCIDENT)return false;
 if(H::alert(f,o,3*w+361,60,q(115)).primary!=H::ALERT::UNKNOWN)return false;
 o.witnessed=15;if(H::alert(f,o,3*w+300,60,q(115)).primary!=H::ALERT::UNKNOWN)return false;
 H::C::MODEL_COORD c{};return H::coordinates(H::MODEL_QUARTERPHASE,2,c)&&c.phase.period==1&&c.phase.day==0;
}
static_assert(fixtures());
}
int main(){return fixtures()?0:1;}
