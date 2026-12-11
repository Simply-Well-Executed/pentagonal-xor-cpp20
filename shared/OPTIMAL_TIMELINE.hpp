// SPDX-License-Identifier: 0BSD
#pragma once
#include "PENTAGONAL_BRIDGE.hpp"
#include "OPTIMAL.hpp"
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R02.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R03.hpp"
#include "RULER.hpp"
#include "GLONASS_REVERSE_01.hpp"
namespace DAVINCI::OPTIMAL::NATIVE_SAVE { class STORE; }
namespace DAVINCI::OPTIMAL::TIMELINE {
namespace OCTOBER11_LADDERDI = ::GLONASS::OCTOBER11_LADDERDI;
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
namespace R=SWE::physical_sciences::RULER;
namespace S=DAVINCI::REACTOR::STATE_SAVE;
using U=R::U;
inline constexpr U FS_PER_SECOND=1000000000000000ULL;
struct CLOCK { U seconds{},femtoseconds{}; };
constexpr bool VALID(CLOCK c) noexcept {return c.femtoseconds<FS_PER_SECOND;}
constexpr bool LESS(CLOCK a,CLOCK b) noexcept {
 return a.seconds<b.seconds||(a.seconds==b.seconds&&a.femtoseconds<b.femtoseconds);
}
constexpr bool ADD(CLOCK& c,U delta) noexcept {
 if(!VALID(c))return false;
 U seconds=delta/FS_PER_SECOND;
 U remainder=c.femtoseconds+delta%FS_PER_SECOND;
 seconds+=remainder/FS_PER_SECOND;
 if(seconds>~U(0)-c.seconds)return false;
 c={c.seconds+seconds,remainder%FS_PER_SECOND};return true;
}
// RULER CUSTOM unit is explicitly scoped to seconds by this adapter.
// Two exact records avoid overflow when combining seconds and fractional seconds.
struct TIME_RULER {
 R::VALUE seconds{},fraction{};
 bool valid=false;
};
constexpr TIME_RULER MEASURE(CLOCK c,U source,U protocol) noexcept {
 if(!VALID(c)||!source||!protocol)return {};
 constexpr R::DIMENSION time{{0,0,1,0,0,0,0}};
 TIME_RULER t{{REDUX::fraction(c.seconds,1),R::UNIT::CUSTOM,time,R::KIND::CALCULATED,source,protocol,0,0},
 {REDUX::fraction(c.femtoseconds,FS_PER_SECOND),R::UNIT::CUSTOM,time,R::KIND::CALCULATED,source,protocol,0,0},true};
 t.valid=R::VALID(t.seconds)&&R::VALID(t.fraction);return t;
}
struct XY { B::I x{},y{}; };
enum class EVENT { PAUSED, ADVANCED, REJECTED, CLOCK_INVALID };
enum class SAVE_STATUS { DISABLED, CLEAN, REQUESTED, NATIVE_IO_NOT_IMPLEMENTED, NATIVE_ACKNOWLEDGED };
struct SNAPSHOT {
 static constexpr auto october11=OCTOBER11::BOOKMARK;
 static constexpr auto& memorial=V_DAY_D_DAY::CURRENT_NAME;
 B::BACKPLANE world{};
 CLOCK clock{};
 XY player{};
 bool IsPaused=true,AlwaysSave=true;
 U revision{};
};
class GAME {
 friend class DAVINCI::OPTIMAL::NATIVE_SAVE::STORE;
 GAME_LOGIC logic_;
 CLOCK clock_{};
 U revision_{},acknowledged_{};
 bool always_save_=true;
 bool native_acknowledged_=false;
 constexpr bool ROOM() const noexcept {return revision_!=~U(0);}
public:
 constexpr explicit GAME(B::BACKPLANE b) noexcept:logic_(b){}
 constexpr bool IsPaused() const noexcept {return logic_.IsPaused;}
 constexpr bool AlwaysSave() const noexcept {return always_save_;}
 constexpr bool PAUSE(bool value) noexcept {
  if(value==IsPaused())return true;
  if(!ROOM())return false;
  if(value)logic_.PAUSE();else logic_.RESUME();
  ++revision_;return true;
 }
 constexpr bool SET_ALWAYS_SAVE(bool value) noexcept {
  if(value==always_save_)return true;
  if(!ROOM())return false;
  always_save_=value;++revision_;return true;
 }
 constexpr SNAPSHOT READ() const noexcept {
  auto b=logic_.SNAPSHOT();auto p=b.world.local.scene.player.POSITION;
  return {b,clock_,{p.axis[0],p.axis[1]},IsPaused(),AlwaysSave(),revision_};
 }
 constexpr EVENT ADVANCE(U step,U minutes,U elapsed_fs,B::G::JIGGER input) noexcept {
  if(IsPaused())return EVENT::PAUSED;
  auto next=clock_;
  if(!ROOM()||!elapsed_fs||!ADD(next,elapsed_fs))return EVENT::CLOCK_INVALID;
  if(logic_.ADVANCE(step,minutes,input)!=RESULT::ADVANCED)return EVENT::REJECTED;
  clock_=next;++revision_;return EVENT::ADVANCED;
 }
 constexpr SAVE_STATUS SAVE_REQUEST() const noexcept {
  if(!always_save_)return SAVE_STATUS::DISABLED;
  return revision_!=acknowledged_?SAVE_STATUS::REQUESTED:SAVE_STATUS::CLEAN;
 }
 // No acknowledgement of disk durability until a native backend exists.
 constexpr SAVE_STATUS PERSISTENCE() const noexcept {return native_acknowledged_&&revision_==acknowledged_?SAVE_STATUS::NATIVE_ACKNOWLEDGED:SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED;}
 constexpr B::LINKING_GAME::FRAME PRESENT_LINKING(U frame,B::S::CAMERA camera,const ::GLONASS::OCTOBER11_LADDERDI_R03::ROUTE& route,B::S::VISIBILITY v={}) const noexcept {
  B::LINKING_GAME::FRAME f{};
  if(route.subject!=frame||::GLONASS::OCTOBER11_LADDERDI_R03::execute(route,f.ladder)!=::GLONASS::OCTOBER11_LADDERDI_R03::STATUS::EXACT)return f;
  f.presentation=PRESENT(frame,camera,v);f.valid=f.presentation.valid;return f;
 }
 constexpr B::BRIDGED_GAME::FRAME PRESENT_BRIDGED(U frame,B::S::CAMERA camera,const ::GLONASS::PENTAGONAL_BRIDGE::ROUTE& route,B::S::VISIBILITY v={}) const noexcept {
  namespace P=::GLONASS::PENTAGONAL_BRIDGE;
  B::BRIDGED_GAME::FRAME f{};
  if(route.domain!=P::DOMAIN_KIND::GAME||route.subject!=frame||P::build(route,f.bridge)!=P::STATUS::EXACT)return f;
  f.presentation=PRESENT(frame,camera,v);f.valid=f.presentation.valid;return f;
 }
 constexpr B::PRESENTATION PRESENT(U frame,B::S::CAMERA camera,B::S::VISIBILITY v={}) const noexcept {
  auto p=logic_.PRESENT(frame,camera,v);
  if(p.valid){U plant_age=0;
   if(!::GLONASS::ORCHARD_PHASERS::growth_seconds(clock_.seconds,p.step,plant_age)){p.valid=false;return p;}
   p.phasers=::GLONASS::ORCHARD_PHASERS::sample(p.step);
   p.grove=B::BOTANICAL::PLANTEDBIGPANGBANG::ORCHARD_GROVE(plant_age,clock_.femtoseconds);p.planted=B::BOTANICAL::PLANTEDBIGPANGBANG::SAMPLE(plant_age,clock_.femtoseconds);p.moss=B::BOTANICAL::GLONASS_MOSS::SAMPLE(p.planted);p.valid=p.phasers.valid&&p.grove.valid&&p.planted.valid&&p.moss.valid;}
  return p;
 }
};
// Bind the existing partial codec to a logical snapshot step. The codec still
// does not include full world state, clock, XY or flags; do not call it a full save.
constexpr S::FLAT CHANNEL_RECORD(const SNAPSHOT& snap,S::STATE channels) noexcept {
 if(channels.step!=snap.world.step||!B::VALID(snap.world)){S::FLAT f{};f.valid=false;return f;}
 return S::ENCODE(channels);
}
constexpr bool fixtures() noexcept {
 CLOCK c{2,FS_PER_SECOND-1};
 if(!ADD(c,1)||c.seconds!=3||c.femtoseconds!=0)return false;
 CLOCK max{~U(0),FS_PER_SECOND-1};
 if(ADD(max,1)||max.seconds!=~U(0))return false;
 auto t=MEASURE({8,1},1,1);
 if(!t.valid||t.fraction.exact.denominator!=FS_PER_SECOND||t.seconds.dimension.exponent[2]!=1)return false;
 constexpr AEREATH::INFINITI r{AEREATH::DIRECTION::NEGATIVE,6,123};
 constexpr AEREATH::HANDS h{r,r};
 auto w=B::K::WRAP(AEREATH::BIND(SOURCE_SCENE,{},AEREATH::MOLD(r,h)),1410);
 GAME g(B::INIT(w,B::SELECTED_FIXTURE,343,1410));
 if(!g.IsPaused()||!g.AlwaysSave()||g.ADVANCE(1,1411,1,{{{1,2,0}},true})!=EVENT::PAUSED)return false;
 if(!g.PAUSE(false)||g.ADVANCE(1,1411,1,{{{1,2,0}},true})!=EVENT::ADVANCED)return false;
 auto s=g.READ();
 if(s.clock.femtoseconds!=1||s.player.x!=1||s.player.y!=2||g.SAVE_REQUEST()!=SAVE_STATUS::REQUESTED)return false;
 if(!g.PAUSE(true)||g.ADVANCE(2,1412,1,{{{1,2,0}},true})!=EVENT::PAUSED)return false;
 return g.READ().clock.femtoseconds==1&&g.READ().world.step==1&&
 g.PERSISTENCE()==SAVE_STATUS::NATIVE_IO_NOT_IMPLEMENTED&&g.PRESENT(1,{{},11,22}).valid;
}
static_assert(fixtures());
}
// Exact logical timestamps, not a hardware femtosecond clock or disk autosave.
