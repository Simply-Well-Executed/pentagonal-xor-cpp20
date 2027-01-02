// SPDX-License-Identifier: 0BSD
#pragma once
// Educational game kinematics; not aircraft performance or flight instruction.
namespace GLONASS::AVIATOR {
using I=long long;using U=unsigned long long;
static_assert(sizeof(I)==8 && sizeof(U)==8);
inline constexpr I LIMIT=1000000;
struct VECTOR464 { I axis[4]{}; };
constexpr bool VALID(VECTOR464 v) noexcept {
 for(unsigned i=0;i<4;++i)if(v.axis[i]<-LIMIT||v.axis[i]>LIMIT)return false;
 return true;
}
enum class MANEUVER:unsigned {YAW,PITCHING,SPINNING_LONG,BARRELLING,FLIPPING,MATRIXING};
inline constexpr unsigned PLANE[6][2]={{0,1},{2,0},{0,3},{1,2},{1,3},{2,3}};
constexpr bool TURN(VECTOR464& v,MANEUVER m) noexcept {
 unsigned i=static_cast<unsigned>(m);
 if(i>=6||!VALID(v))return false;
 unsigned a=PLANE[i][0],b=PLANE[i][1];I x=v.axis[a];
 v.axis[a]=-v.axis[b];v.axis[b]=x;return true;
}
struct NORM {U squared{};bool valid{};};
constexpr NORM MEASURE(VECTOR464 v) noexcept {
 if(!VALID(v))return {};
 U n=0;for(unsigned i=0;i<4;++i)n+=static_cast<U>(v.axis[i]*v.axis[i]);
 return {n,true};
}
constexpr bool ADD(VECTOR464 a,VECTOR464 b,VECTOR464& out) noexcept {
 if(!VALID(a)||!VALID(b))return false;
 VECTOR464 next{};
 for(unsigned i=0;i<4;++i)next.axis[i]=a.axis[i]+b.axis[i];
 if(!VALID(next))return false;out=next;return true;
}
// Fixed game units: position in grid units, velocity in grid units/tick,
// acceleration in grid units/tick^2. Caller defines physical mapping.
// 3D wind never supplies a fictional W wind. No implicit mph conversion.
struct STATE {
 VECTOR464 position{},velocity{},heading{{1,0,0,0}};
 U tick{};
 bool IsPaused=true,AlwaysSave=true;
 bool preserve_provenance=true;
};
enum class EVENT:unsigned {HOLD,PAUSED,ADVANCED,REJECTED};
struct INPUT {
 VECTOR464 acceleration{};
 MANEUVER maneuver=MANEUVER::YAW;
 bool turn_requested=false;
};
constexpr EVENT STEP(STATE& s,INPUT in) noexcept {
 if(s.IsPaused)return EVENT::PAUSED;
 if(!s.preserve_provenance||s.tick==~U{0}||!VALID(s.position)||
 !VALID(s.velocity)||!VALID(s.heading)||MEASURE(s.heading).squared!=1)
 return EVENT::REJECTED;
 STATE n=s;
 if(in.turn_requested&&!TURN(n.heading,in.maneuver))return EVENT::REJECTED;
 if(!ADD(s.velocity,in.acceleration,n.velocity)||
 !ADD(s.position,n.velocity,n.position))return EVENT::REJECTED;
 ++n.tick;s=n;return EVENT::ADVANCED;
}
// Hundredths of mph, horizontal wind vector addition only.
struct WIND { I east{},north{}; };
struct WIND_RESULT { WIND ground{};U squared{};bool valid{}; };
constexpr WIND_RESULT GROUND(WIND air,WIND wind) noexcept {
 VECTOR464 sum{};
 if(!ADD({{air.east,air.north,0,0}},{{wind.east,wind.north,0,0}},sum))return {};
 return {{sum.axis[0],sum.axis[1]},MEASURE(sum).squared,true};
}
constexpr bool FIXTURES() noexcept {
 for(unsigned i=0;i<6;++i){
  VECTOR464 v{{1,2,3,4}};
  for(unsigned k=0;k<4;++k)
   if(!TURN(v,static_cast<MANEUVER>(i))||MEASURE(v).squared!=30)return false;
  for(unsigned j=0;j<4;++j)if(v.axis[j]!=static_cast<I>(j+1))return false;
 }
 auto w=GROUND({15500,0},{1827,0});
 if(!w.valid||w.ground.east!=17327||w.ground.north!=0)return false;
 STATE s{};s.velocity={{2,0,0,0}};
 INPUT in{{{0,0,0,0}},MANEUVER::PITCHING,true};
 if(STEP(s,in)!=EVENT::PAUSED||s.tick!=0)return false;
 s.IsPaused=false;
 if(STEP(s,in)!=EVENT::ADVANCED||s.velocity.axis[0]!=2||
 s.position.axis[0]!=2||s.heading.axis[2]!=-1)return false;
 s.position.axis[0]=LIMIT;
 if(STEP(s,in)!=EVENT::REJECTED||s.tick!=1||s.position.axis[0]!=LIMIT)return false;
 return !MEASURE({{LIMIT+1,0,0,0}}).valid;
}
static_assert(FIXTURES());
}
