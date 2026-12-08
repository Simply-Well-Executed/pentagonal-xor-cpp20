// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_REVERSE_11_10_09.hpp"
namespace DAVINCI::AEREATH::RELENTLESS {
using U=unsigned long long;
using JEWEL=GLONASS::RETURN_07::JEWEL;
constexpr unsigned DAY_MINUTES=1440;
struct PHASE { unsigned numerator,denominator; };
// Exact rational degrees: one game minute = 1/4 degree.
constexpr PHASE ROTATION(U minutes) noexcept {
 return {unsigned(minutes%DAY_MINUTES),4};
}
struct ORB { unsigned mesh_id; bool inward,collision; };
inline constexpr ORB REFERENCE{1,false,false};
inline constexpr ORB HOLLOW{1,true,false};
struct SKYBOX {
 unsigned minute=720;
 PHASE rotation{720,4};
 bool reference_visible=false;
 bool hollow_visible=true;
};
constexpr bool VALID(SKYBOX s) noexcept {
 return s.minute<DAY_MINUTES&&s.rotation.numerator==s.minute&&
 s.rotation.denominator==4&&s.hollow_visible;
}
constexpr SKYBOX TIME(U minutes,bool debug=false) noexcept {
 unsigned m=unsigned(minutes%DAY_MINUTES);
 return {m,ROTATION(m),debug,true};
}
struct LIGHT { unsigned numerator,denominator; };
// Artistic triangular daylight envelope, not physical astronomy.
constexpr LIGHT DAYLIGHT(unsigned m) noexcept {
 if(m<=360||m>=1080)return {0,360};
 return {m<=720?m-360:1080-m,360};
}
struct SKY_FRAME {
 JEWEL camera_center;
 PHASE reference_rotation,hollow_rotation;
 LIGHT light;
 bool reference_visible,hollow_visible,valid;
};
// Camera-relative descriptor; no terrain or actor transform.
constexpr SKY_FRAME FRAME(SKYBOX s,JEWEL camera) noexcept {
 if(!VALID(s)||!GLONASS::RETURN_07::bounded(camera))return {};
 return {camera,{0,1},s.rotation,DAYLIGHT(s.minute),
 s.reference_visible,s.hollow_visible,true};
}
struct WORLD {
 AEREATH::WORLD local;
 SKYBOX sky;
 bool valid=false;
};
constexpr bool VALID_LOCAL(const AEREATH::WORLD& w) noexcept {
 return w.valid&&w.scene.valid&&DAVINCI::VALID(w.scene.metadata)&&
 AEREATH::VALID(w.environment)&&
 GLONASS::RETURN_07::bounded(w.scene.player.POSITION)&&
 GLONASS::RETURN_07::bounded(w.scene.player.PREVIOUS);
}
constexpr WORLD WRAP(AEREATH::WORLD local,U minutes,bool debug=false) noexcept {
 return {local,TIME(minutes,debug),VALID_LOCAL(local)};
}
constexpr bool TICK(WORLD& w,U minutes) noexcept {
 if(!w.valid||!VALID_LOCAL(w.local)||!VALID(w.sky))return false;
 w.sky=TIME(minutes,w.sky.reference_visible);
 return true;
}
constexpr bool REMOLD(WORLD& w,INFINITI route,HANDS hands) noexcept {
 if(!w.valid||!VALID_LOCAL(w.local)||!VALID(w.sky))return false;
 return AEREATH::REMOLD(w.local,route,hands);
}
constexpr bool fixtures() noexcept {
 constexpr INFINITI a{DIRECTION::NEGATIVE,8,123},b{DIRECTION::POSITIVE,9,456};
 constexpr HANDS hands{a,b};
 auto w=WRAP(AEREATH::BIND(SOURCE_SCENE,{},MOLD(a,hands)),570,true);
 if(!w.valid||w.sky.rotation.numerator!=570||w.sky.rotation.denominator!=4)return false;
 if(!w.local.scene.player.MOVE({{{1,2,3}},true}))return false;
 auto f=FRAME(w.sky,{{4,5,6}});
 if(!f.valid||f.reference_rotation.numerator!=0||f.hollow_rotation.numerator!=570||
 f.camera_center.axis[2]!=6||!f.reference_visible)return false;
 if(!TICK(w,1441)||w.sky.minute!=1||w.sky.rotation.numerator!=1||
 w.local.scene.player.POSITION.axis[2]!=3||w.local.scene.player.PREVIOUS.axis[2]!=0)return false;
 if(!REMOLD(w,b,hands)||w.sky.minute!=1||w.local.scene.metadata.airgap!=43||
 w.local.scene.player.POSITION.axis[2]!=3)return false;
 if(DAYLIGHT(720).numerator!=360||DAYLIGHT(0).numerator!=0||
 DAYLIGHT(1080).numerator!=0||REFERENCE.mesh_id!=HOLLOW.mesh_id||
 REFERENCE.collision||HOLLOW.collision||!HOLLOW.inward)return false;
 auto bad=w.sky;bad.rotation.denominator=0;
 return !FRAME(bad,{}).valid&&TIME(1440).minute==0&&
 !TIME(0).reference_visible;
}
static_assert(fixtures());
}
// Shared mesh ID is a descriptor, not an allocated GPU mesh.
// Native inward-facing geometry, textures, camera projection and draw pass pending.
