#pragma once
// SPDX-License-Identifier: 0BSD
#include "MULIGARI_R25.hpp"
namespace milletstoned::lot37 {
namespace A=lot36;namespace G=A::muligari;namespace K=lot28;namespace O=lot26;namespace T=lot35;
using Ratio=A::Ratio;using U=A::U;
inline constexpr unsigned NODES=9,LINKS=8,ZED=0;
inline constexpr U LEFT=0,RIGHT=9;
using ExecutionRole=A::ExecutionRole;
inline constexpr auto CALCI_ROLE=ExecutionRole::shader,CALCU_ROLE=ExecutionRole::processor;
struct Point {long long x,y;};
inline constexpr Point TRAPEZOID[4]={{-1,0},{1,0},{2,1},{-2,1}};
enum class Face {ANTLION,CAT,DOG,WORK};
inline constexpr Face EDGES[4]={Face::ANTLION,Face::DOG,Face::WORK,Face::CAT};
// Logical projection only: no claim of a unique 4D geometric projection.
constexpr bool geometry(){
 return NODES==LINKS+1&&RIGHT-LEFT==NODES&&TRAPEZOID[0].y==TRAPEZOID[1].y&&
 TRAPEZOID[2].y==TRAPEZOID[3].y&&TRAPEZOID[0].y!=TRAPEZOID[2].y&&
 TRAPEZOID[1].x-TRAPEZOID[0].x<TRAPEZOID[2].x-TRAPEZOID[3].x;
}
static_assert(geometry());
struct Queue {Ratio backlog{},capacity{};};
struct State {Queue q[NODES]{};U tick{};};
struct Request {Ratio offered{},service[NODES]{};G::Cascade links{};G::Classification grades[LINKS]{};Ratio airgap[LINKS]{};U tick{};};
struct Result {State next{};Ratio admitted{},backpressure{},sent[NODES]{},blue[LINKS]{},black[LINKS]{},gold{},rejected{};G::FraudFACTORY ff[LINKS]{};};
constexpr bool le(Ratio a,Ratio b){int c=0;return O::compare(a,b,c)&&c<=0;}
constexpr bool minimum(Ratio a,Ratio b,Ratio& out){int c=0;if(!O::compare(a,b,c))return false;out=c<=0?a:b;return true;}
constexpr bool valid(const State& a,const Request& r){
 if(a.tick==~0ULL||r.tick!=a.tick+1||!r.offered.d||r.links.count!=LINKS||!G::qualify(r.links))return false;
 for(unsigned i=0;i<NODES;++i)if(!K::positive(a.q[i].capacity)||!le(a.q[i].backlog,a.q[i].capacity)||!r.service[i].d)return false;
 for(unsigned i=0;i<LINKS;++i){G::FraudFACTORY f{};if(!G::airgap(r.airgap[i])||!G::assess(r.grades[i],f)||f.allocation_review||f.performance_review||!O::equal(r.grades[i].observed,r.links.efficiency[i]))return false;}
 return true;
}
// Synchronous one-hop per tick: downstream room is from the preceding snapshot.
// Work units are normalized, divisible budget tokens, not job counts or joules.
constexpr bool calci(const State& a,const Request& r,Result& out){
 if(!valid(a,r))return false;
 Result z{};z.next=a;z.next.tick=r.tick;
 Ratio room{};
 if(!T::subtract(a.q[0].capacity,a.q[0].backlog,room)||!minimum(room,r.offered,z.admitted)||!T::subtract(r.offered,z.admitted,z.backpressure))return false;
 for(unsigned i=0;i<NODES;++i){
 Ratio s{};if(!minimum(a.q[i].backlog,r.service[i],s))return false;
 if(i<LINKS){
 Ratio limit{};
 if(!T::subtract(a.q[i+1].capacity,a.q[i+1].backlog,room)||!K::divide(room,r.links.efficiency[i],limit)||!minimum(s,limit,s)||
 !K::multiply(s,r.links.efficiency[i],z.blue[i])||!T::subtract(s,z.blue[i],z.black[i])||!G::assess(r.grades[i],z.ff[i]))return false;
 }
 z.sent[i]=s;
 }
 z.gold=z.sent[LINKS];z.rejected={0,1};
 for(unsigned i=0;i<NODES;++i){
 Ratio remain{},incoming=i?z.blue[i-1]:z.admitted;
 if(!T::subtract(a.q[i].backlog,z.sent[i],remain)||!K::add(remain,incoming,z.next.q[i].backlog))return false;
 if(i<LINKS&&!K::add(z.rejected,z.black[i],z.rejected))return false;
 }
 out=z;return true;
}
constexpr bool calcu(const State& a,const Request& r,const Result& z){
 if(!valid(a,r)||z.next.tick!=r.tick)return false;
 Ratio sum{},room{},initial{0,1},final{0,1},loss{0,1};
 if(!K::add(z.admitted,z.backpressure,sum)||!O::equal(sum,r.offered)||!T::subtract(a.q[0].capacity,a.q[0].backlog,room)||!le(z.admitted,room)||
 !(O::equal(z.admitted,room)||O::equal(z.admitted,r.offered)))return false;
 for(unsigned i=0;i<NODES;++i){
 Ratio incoming=i?z.blue[i-1]:z.admitted,left{},right{};
 if(!O::equal(a.q[i].capacity,z.next.q[i].capacity)||!le(z.next.q[i].backlog,a.q[i].capacity)||!le(z.sent[i],a.q[i].backlog)||!le(z.sent[i],r.service[i])||
 !K::add(a.q[i].backlog,incoming,left)||!K::add(z.next.q[i].backlog,z.sent[i],right)||!O::equal(left,right)||
 !K::add(initial,a.q[i].backlog,initial)||!K::add(final,z.next.q[i].backlog,final))return false;
 if(i<LINKS){
 Ratio ineff{},expected{};G::FraudFACTORY f{};
 if(!T::subtract(a.q[i+1].capacity,a.q[i+1].backlog,room)||!le(z.blue[i],room)||
 !(O::equal(z.sent[i],a.q[i].backlog)||O::equal(z.sent[i],r.service[i])||O::equal(z.blue[i],room))||
 !T::subtract({1,1},r.links.efficiency[i],ineff)||!K::multiply(z.sent[i],ineff,expected)||!O::equal(expected,z.black[i])||
 !K::add(z.blue[i],z.black[i],sum)||!O::equal(sum,z.sent[i])||!K::add(loss,z.black[i],loss)||!G::assess(r.grades[i],f)||
 !O::equal(f.native_market_bips,z.ff[i].native_market_bips)||!O::equal(f.market_observed_bips,z.ff[i].market_observed_bips)||f.allocation_review!=z.ff[i].allocation_review||f.performance_review!=z.ff[i].performance_review)return false;
 }else if(!(O::equal(z.sent[i],a.q[i].backlog)||O::equal(z.sent[i],r.service[i])))return false;
 }
 return O::equal(z.gold,z.sent[LINKS])&&O::equal(loss,z.rejected)&&K::add(initial,z.admitted,initial)&&K::add(final,z.gold,final)&&K::add(final,loss,final)&&O::equal(initial,final);
}
constexpr bool gruvernor(const State& a,const Request& r,Result& out){
 Result z{};if(!calci(a,r,z)||!calcu(a,r,z))return false;out=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
