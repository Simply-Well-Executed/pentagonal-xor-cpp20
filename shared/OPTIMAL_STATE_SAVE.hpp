// SPDX-License-Identifier: 0BSD
#pragma once
#include "OPTIMAL_ALONZ.hpp"
namespace DAVINCI::OPTIMAL::PERSISTENCE {
namespace T=THAIZARKEEPERS;
namespace S=T::S;
using U=T::U;using I=B::I;
struct RECORD {
 T::SNAPSHOT snapshot{};
 S::STATE channels{};
 ALONZ::CONFIG grid{};
};
constexpr bool VALID(const RECORD& r) noexcept {
 auto p=r.snapshot.world.world.local.scene.player.POSITION;
 auto a=S::VERIFY(r.channels);
 return B::VALID(r.snapshot.world)&&T::VALID(r.snapshot.clock)&&
 r.snapshot.player.x==p.axis[0]&&r.snapshot.player.y==p.axis[1]&&
 r.channels.step==r.snapshot.world.step&&a.complete&&a.conjunction&&ALONZ::VALID(r.grid);
}
constexpr void INFINITI(S::FLAT& f,AEREATH::INFINITI p) noexcept {
 S::NUMBER(f,static_cast<U>(p.direction));S::NUMBER(f,p.magnitude);S::NUMBER(f,p.seed);
}
constexpr S::FLAT ENCODE(const RECORD& r) noexcept {
 S::FLAT f{};
 if(!VALID(r)){f.valid=false;return f;}
 auto s=r.snapshot;auto b=s.world;auto w=b.world;
 S::NUMBER(f,2);
 auto base=S::ENCODE(r.channels);
 S::NUMBER(f,base.size);
 for(unsigned i=0;i<base.size;++i)S::PUT(f,base.bytes[i]);
 S::NUMBER(f,s.revision);S::NUMBER(f,s.clock.seconds);S::NUMBER(f,s.clock.femtoseconds);
 S::NUMBER(f,s.IsPaused);S::NUMBER(f,s.AlwaysSave);
 S::NUMBER(f,b.game_minutes);S::NUMBER(f,w.sky.reference_visible);
 auto p=w.local.scene.player;
 for(auto x:p.POSITION.axis)S::SIGNED(f,x);
 for(auto x:p.PREVIOUS.axis)S::SIGNED(f,x);
 S::NUMBER(f,p.ACTIVE);S::NUMBER(f,p.INDEPENDENT);
 auto e=w.local.environment;
 INFINITI(f,e.route);INFINITI(f,e.hands.first);INFINITI(f,e.hands.second);
 auto a=b.acoustic;
 S::NUMBER(f,a.id);S::SIGNED(f,a.fundamental);S::SIGNED(f,a.harmonic);
 S::SIGNED(f,a.phase_degrees);S::SIGNED(f,a.distance_tenths);S::SIGNED(f,a.mixture_percent);
 S::SIGNED(f,b.velocity);
 S::SIGNED(f,r.grid.origin_x);S::SIGNED(f,r.grid.origin_y);
 S::NUMBER(f,r.grid.width);S::NUMBER(f,r.grid.height);S::NUMBER(f,r.grid.radius);
 S::NUMBER(f,static_cast<U>(r.grid.heading));S::NUMBER(f,r.grid.reserve);
 S::NUMBER(f,S::CHECKSUM(f,f.size));return f;
}
constexpr bool BOOL(S::READER& r) noexcept {
 U n=S::READ(r);if(n>1)r.ok=false;return n==1;
}
constexpr AEREATH::INFINITI READ_INFINITI(S::READER& r) noexcept {
 U d=S::READ(r),m=S::READ(r),s=S::READ(r);if(d>1)r.ok=false;
 return {static_cast<AEREATH::DIRECTION>(d),m,s};
}
struct RESULT { RECORD record{}; S::REASON reason=S::REASON::FORMAT; bool valid=false; };
constexpr RESULT DECODE(const S::FLAT& f) noexcept {
 if(!f.valid||!f.size||f.size>2048)return {};
 S::READER r{f};if(S::READ(r)!=2)return {};
 U size=S::READ(r);if(!r.ok||size>2048||size>f.size-r.pos)return {};
 S::FLAT base{};for(U i=0;i<size;++i)S::PUT(base,f.bytes[r.pos++]);
 auto decoded=S::DECODE(base);if(!decoded.valid)return {{},decoded.reason,false};
 RECORD out{};out.channels=decoded.state;auto& s=out.snapshot;
 s.revision=S::READ(r);s.clock.seconds=S::READ(r);s.clock.femtoseconds=S::READ(r);
 s.IsPaused=BOOL(r);s.AlwaysSave=BOOL(r);
 U minutes=S::READ(r);bool debug=BOOL(r);
 B::G::ACTOR p{};
 for(auto& x:p.POSITION.axis)x=S::READ_SIGNED(r);
 for(auto& x:p.PREVIOUS.axis)x=S::READ_SIGNED(r);
 p.ACTIVE=BOOL(r);p.INDEPENDENT=BOOL(r);
 auto route=READ_INFINITI(r),first=READ_INFINITI(r),second=READ_INFINITI(r);
 B::ACOUSTIC_INPUT a{};a.id=S::READ(r);a.fundamental=S::READ_SIGNED(r);a.harmonic=S::READ_SIGNED(r);
 a.phase_degrees=S::READ_SIGNED(r);a.distance_tenths=S::READ_SIGNED(r);a.mixture_percent=S::READ_SIGNED(r);
 I velocity=S::READ_SIGNED(r);
 out.grid.origin_x=S::READ_SIGNED(r);out.grid.origin_y=S::READ_SIGNED(r);
 U width=S::READ(r),height=S::READ(r),radius=S::READ(r),heading=S::READ(r);
 if(width>32||height>32||radius>32||heading>3)return {};
 out.grid.width=unsigned(width);out.grid.height=unsigned(height);out.grid.radius=unsigned(radius);
 out.grid.heading=static_cast<ALONZ::HEADING>(heading);out.grid.reserve=BOOL(r);
 unsigned end=r.pos;U checksum=S::READ(r);
 if(!r.ok||r.pos!=f.size)return {};
 if(checksum!=S::CHECKSUM(f,end))return {{},S::REASON::INTEGRITY,false};
 auto world=B::K::WRAP(AEREATH::BIND(SOURCE_SCENE,p,AEREATH::MOLD(route,{first,second})),minutes,debug);
 s.world=B::INIT(world,a,velocity,minutes);s.world.step=out.channels.step;
 s.player={p.POSITION.axis[0],p.POSITION.axis[1]};
 if(!VALID(out))return {{},S::REASON::DOMAIN,false};
 return {out,S::REASON::NONE,true};
}
enum class SAVE_STATUS { DISABLED, CLEAN, READY_TO_WRITE, REJECTED, NATIVE_IO_NOT_IMPLEMENTED };
struct REQUEST { S::FLAT bytes{}; SAVE_STATUS status=SAVE_STATUS::REJECTED; U revision{}; S::REASON reason=S::REASON::DOMAIN; };
constexpr REQUEST PREPARE(const T::GAME& game,const S::STATE& current,S::STATE next,S::LOCK lock,ALONZ::CONFIG grid) noexcept {
 auto s=game.READ();
 if(!s.AlwaysSave)return {{},SAVE_STATUS::DISABLED,s.revision,S::REASON::NONE};
 if(game.SAVE_REQUEST()==T::SAVE_STATUS::CLEAN)return {{},SAVE_STATUS::CLEAN,s.revision,S::REASON::NONE};
 auto reason=S::ADMIT(current,next,lock);
 if(reason!=S::REASON::NONE)return {{},SAVE_STATUS::REJECTED,s.revision,reason};
 auto f=ENCODE({s,next,grid});
 if(!f.valid)return {f,SAVE_STATUS::REJECTED,s.revision,S::REASON::DOMAIN};
 return {f,SAVE_STATUS::READY_TO_WRITE,s.revision,S::REASON::NONE};
}
constexpr bool fixtures() noexcept {
 constexpr AEREATH::INFINITI route{AEREATH::DIRECTION::NEGATIVE,6,123};
 auto w=B::K::WRAP(AEREATH::BIND(SOURCE_SCENE,{},AEREATH::MOLD(route,{route,route})),1410);
 T::GAME game(B::INIT(w,B::SELECTED_FIXTURE,343,1410));
 S::STATE current{};current.lineage=7;current.serial=1;
 for(unsigned i=0;i<9;++i)current.channels.channel[i]={i+1,I(i+1),{5,2}};
 auto next=current;next.serial=2;next.step=1;
 if(!game.PAUSE(false)||game.ADVANCE(1,1411,1,{{{1,2,3}},true})!=T::EVENT::ADVANCED)return false;
 auto req=PREPARE(game,current,next,{7,1,1,true},{});
 if(req.status!=SAVE_STATUS::READY_TO_WRITE)return false;
 auto decoded=DECODE(req.bytes);
 if(!decoded.valid||decoded.record.snapshot.clock.femtoseconds!=1||
 decoded.record.snapshot.IsPaused||!decoded.record.snapshot.AlwaysSave||
 decoded.record.snapshot.player.y!=2||decoded.record.snapshot.world.step!=1)return false;
 auto again=ENCODE(decoded.record);if(again.size!=req.bytes.size)return false;
 for(unsigned i=0;i<again.size;++i)if(again.bytes[i]!=req.bytes.bytes[i])return false;
 auto bad=req.bytes;bad.bytes[0]='3';if(DECODE(bad).valid)return false;
 return PREPARE(game,current,next,{},{}).status==SAVE_STATUS::REJECTED;
}
static_assert(fixtures());
}
// Version 2 envelope reconstructs current modeled backplane descriptors.
// No native disk writer, durable acknowledgement or live GAME hydration yet.
