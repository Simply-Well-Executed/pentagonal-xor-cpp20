// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_REVERSE_08.hpp"
namespace DAVINCI::AEREATH::SOUNDBOX {
namespace R=GLONASS::RETURN_07;
namespace S=RELENTLESS;
using U=R::U;
using I=R::I;
enum class LAYER { HOLLOW, REFERENCE, MOLD, ACTOR, WITNESSES };
struct CAMERA { R::JEWEL center{}; I yaw{},pitch{}; };
constexpr bool VALID(CAMERA c) noexcept {
 return R::bounded(c.center)&&c.yaw>=-180&&c.yaw<=180&&
 c.pitch>=-80&&c.pitch<=80;
}
struct VISIBILITY {
 bool hollow=true,reference=false,mold=true,actor=true,witnesses=false;
};
struct FRAME_PLAN {
 U frame_id{};
 CAMERA camera{};
 S::SKY_FRAME sky{};
 S::WORLD source{};
 VISIBILITY visibility{};
 R::BOOLEANSTAR preflight{};
 LAYER order[5]{};
 unsigned count{};
 bool ready=false;
};
// Separate frame witness: it does not replace NORTHSTAR covariance evidence.
// Only descriptors are qualified here, not actual geometry or GPU output.
constexpr FRAME_PLAN COMPOSE(U id,const S::WORLD& world,CAMERA camera,
 VISIBILITY v={}) noexcept {
 FRAME_PLAN f{};
 f.frame_id=id;f.camera=camera;f.source=world;f.visibility=v;
 f.sky=S::FRAME(world.sky,camera.center);
 f.preflight.point[0]=R::CHECK(f.sky.valid);
 f.preflight.point[1]=R::CHECK(S::VALID_LOCAL(world.local)&&
 AEREATH::VALID(world.local.environment));
 // No native MOLD geometry yet: structural scene descriptor only.
 f.preflight.point[2]=R::CHECK(DAVINCI::VALID(world.local.scene.metadata));
 f.preflight.point[3]=R::CHECK(VALID(camera)&&
 R::bounded(world.local.scene.player.POSITION)&&
 R::bounded(world.local.scene.player.PREVIOUS));
 // A frame plan may omit optional layers, but RELENTLESS must retain its sky.
 f.preflight.point[4]=R::CHECK(id!=0&&world.valid&&v.hollow);
 f.preflight.bond=true;
 for(unsigned j=0;j<5;++j)
  f.preflight.bond=f.preflight.bond&&f.preflight.point[j]==R::STATE::PASS;
 if(!f.preflight.bond)return f;
 f.order[f.count++]=LAYER::HOLLOW;
 if(v.mold)f.order[f.count++]=LAYER::MOLD;
 if(v.actor)f.order[f.count++]=LAYER::ACTOR;
 if(v.reference&&f.sky.reference_visible)f.order[f.count++]=LAYER::REFERENCE;
 if(v.witnesses)f.order[f.count++]=LAYER::WITNESSES;
 f.ready=true;return f;
}
constexpr bool fixtures() noexcept {
 constexpr INFINITI a{DIRECTION::NEGATIVE,7,123},b{DIRECTION::POSITIVE,8,456};
 constexpr HANDS h{a,b};
 auto w=S::WRAP(AEREATH::BIND(SOURCE_SCENE,{},MOLD(a,h)),1410,true);
 if(!w.valid||!w.local.scene.player.MOVE({{{1,2,3}},true}))return false;
 constexpr CAMERA c{{{0,0,0}},11,22};
 auto all=COMPOSE(1,w,c,{true,true,true,true,true});
 if(!all.ready||all.count!=5||all.order[0]!=LAYER::HOLLOW||
 all.order[1]!=LAYER::MOLD||all.order[2]!=LAYER::ACTOR||
 all.order[3]!=LAYER::REFERENCE||all.order[4]!=LAYER::WITNESSES||
 all.sky.hollow_rotation.numerator!=1410||all.sky.hollow_rotation.denominator!=4)return false;
 auto normal=COMPOSE(2,w,c);
 if(!normal.ready||normal.count!=3||
 normal.source.local.scene.player.POSITION.axis[2]!=3)return false;
 auto hidden=COMPOSE(3,w,c,{true,false,false,false,false});
 if(!hidden.ready||hidden.count!=1||
 hidden.source.local.scene.player.POSITION.axis[2]!=3||
 !AEREATH::VALID(hidden.source.local.environment))return false;
 if(COMPOSE(0,w,c).ready||COMPOSE(4,w,{{},181,0}).ready||
 COMPOSE(5,w,c,{false,false,true,true,false}).ready)return false;
 auto bad=w;bad.sky.rotation.denominator=0;
 return !COMPOSE(6,bad,c).ready&&w.sky.minute==1410&&
 w.local.scene.player.POSITION.axis[2]==3;
}
static_assert(fixtures());
}
// SOUNDBOX is a project-specific camera/frame composition name.
// No audio recording, actual camera projection, rasterization or GPU delivery.
