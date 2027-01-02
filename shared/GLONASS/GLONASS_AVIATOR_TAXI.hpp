// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_AVIATOR.hpp"
#include "../RULER.hpp"
// Fictional moving-platform ground game; not operational aviation guidance.
namespace GLONASS::AVIATOR::TAXI {
namespace A=::GLONASS::AVIATOR;
namespace R=::SWE::physical_sciences::RULER;
using A::I;using A::U;using A::VECTOR464;
enum class PHASE:unsigned { PARKED=1,TAXI_OUT,READY,HOLD,TAXI_IN,COMPLETE };
enum class EVENT:unsigned { HOLD=1,PAUSED,ADVANCED,REJECTED };
struct FRAME {
 U identity{},revision{},tick{};
 VECTOR464 origin{},velocity{};
};
struct CONTRACT {
 U source{},protocol{},grid_reference{};
 I half_x{},half_y{};
};
struct STATE {
 FRAME platform{};
 CONTRACT ruler{};
 VECTOR464 local{},relative_velocity{};
 PHASE phase=PHASE::PARKED;
 bool IsPaused=true,AlwaysSave=true;
 bool preserve_provenance=true;
};
constexpr bool VALID(const STATE& s) noexcept {
 if(!s.platform.identity||!s.platform.revision||!s.ruler.source||
 !s.ruler.protocol||!s.ruler.grid_reference||!s.preserve_provenance||
 s.ruler.half_x<1||s.ruler.half_x>A::LIMIT||
 s.ruler.half_y<1||s.ruler.half_y>A::LIMIT||
 !A::VALID(s.platform.origin)||!A::VALID(s.platform.velocity)||
 !A::VALID(s.local)||!A::VALID(s.relative_velocity))return false;
 return s.local.axis[0]>=-s.ruler.half_x&&s.local.axis[0]<=s.ruler.half_x&&
 s.local.axis[1]>=-s.ruler.half_y&&s.local.axis[1]<=s.ruler.half_y&&
 s.local.axis[2]==0&&s.local.axis[3]==0&&
 s.relative_velocity.axis[2]==0&&s.relative_velocity.axis[3]==0;
}
constexpr bool STOPPED(const STATE& s) noexcept {
 return s.relative_velocity.axis[0]==0&&s.relative_velocity.axis[1]==0&&
 s.relative_velocity.axis[2]==0&&s.relative_velocity.axis[3]==0;
}
struct VIEW {
 VECTOR464 world{},velocity{};
 R::VALUE local_x{},local_y{};
 U frame{},revision{},tick{};
 bool valid{};
};
constexpr R::VALUE GRID(I x,const CONTRACT& c) noexcept {
 // Dimensionless game grid coordinate, not a physical distance.
 if(x<-A::LIMIT||x>A::LIMIT)return {};
 return {REDUX::fraction(static_cast<U>(x<0?-x:x),c.grid_reference,x<0),
 R::UNIT::RATIO,{},R::KIND::CALCULATED,c.source,c.protocol,0,0};
}
constexpr VIEW READ(const STATE& s) noexcept {
 VIEW v{};
 if(!VALID(s)||!A::ADD(s.platform.origin,s.local,v.world)||
 !A::ADD(s.platform.velocity,s.relative_velocity,v.velocity))return {};
 v.local_x=GRID(s.local.axis[0],s.ruler);
 v.local_y=GRID(s.local.axis[1],s.ruler);
 v.frame=s.platform.identity;v.revision=s.platform.revision;v.tick=s.platform.tick;
 v.valid=R::VALID(v.local_x)&&R::VALID(v.local_y);return v;
}
constexpr EVENT STEP(STATE& s,FRAME next,VECTOR464 acceleration) noexcept {
 if(s.IsPaused)return EVENT::PAUSED;
 if(!VALID(s)||s.platform.tick==~U{0}||
 next.identity!=s.platform.identity||next.revision!=s.platform.revision||
 next.tick!=s.platform.tick+1||
 (s.phase!=PHASE::TAXI_OUT&&s.phase!=PHASE::TAXI_IN)||
 acceleration.axis[2]!=0||acceleration.axis[3]!=0)return EVENT::REJECTED;
 STATE n=s;n.platform=next;
 if(!A::ADD(s.relative_velocity,acceleration,n.relative_velocity)||
 !A::ADD(s.local,n.relative_velocity,n.local)||!READ(n).valid)return EVENT::REJECTED;
 s=n;return EVENT::ADVANCED;
}
constexpr bool TRANSITION(STATE& s,PHASE to) noexcept {
 if(s.IsPaused||!READ(s).valid||!STOPPED(s))return false;
 if(!((s.phase==PHASE::PARKED&&to==PHASE::TAXI_OUT)||
 (s.phase==PHASE::TAXI_OUT&&to==PHASE::READY)||
 (s.phase==PHASE::TAXI_IN&&to==PHASE::COMPLETE)))return false;
 s.phase=to;return true;
}
// Arrival is an external game scenario initialization, not an airborne transition.
// READY does not authorize takeoff. No automatic recovery or flight control.
constexpr bool FIXTURES() noexcept {
 STATE s{};s.platform={1,1,0,{{10,0,0,0}},{{2,0,0,0}}};
 s.ruler={1,1,1,20,20};
 if(!READ(s).valid||TRANSITION(s,PHASE::TAXI_OUT))return false;
 s.IsPaused=false;
 if(!TRANSITION(s,PHASE::TAXI_OUT)||TRANSITION(s,PHASE::COMPLETE))return false;
 FRAME n={1,1,1,{{12,0,0,0}},{{2,0,0,0}}};
 if(STEP(s,n,{{1,0,0,0}})!=EVENT::ADVANCED||READ(s).world.axis[0]!=13||
 READ(s).velocity.axis[0]!=3||TRANSITION(s,PHASE::READY))return false;
 n.tick=2;n.origin.axis[0]=14;
 if(STEP(s,n,{{-1,0,0,0}})!=EVENT::ADVANCED||!STOPPED(s)||
 READ(s).velocity.axis[0]!=2||READ(s).world.axis[0]!=15||
 !TRANSITION(s,PHASE::READY))return false;
 if(STEP(s,n,{})!=EVENT::REJECTED)return false;
 s.phase=PHASE::TAXI_IN;
 if(!TRANSITION(s,PHASE::COMPLETE))return false;
 s.phase=PHASE::TAXI_OUT;s.local.axis[0]=20;n.tick=3;
 if(STEP(s,n,{{1,0,0,0}})!=EVENT::REJECTED||
 s.local.axis[0]!=20||s.platform.tick!=2)return false;
 n.identity=2;
 return STEP(s,n,{})==EVENT::REJECTED;
}
static_assert(FIXTURES());
}
