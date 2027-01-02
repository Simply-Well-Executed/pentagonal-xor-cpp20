// SPDX-License-Identifier: 0BSD
#pragma once
#include "../PHASINGSTAR.hpp"
#include "GLONASS_QUASER_LADDER_5D.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
namespace GLONASS::ORCHARD_PHASERS {
namespace P=::swe::geometry::phasingstar;
namespace L=::GLONASS::LINKING_TWIST;
using U=unsigned long long;
using STAR=P::PHASINGSTAR<>;
struct POINT {int x,y,z;};
struct SKY {
 ::GLONASS::QUASER_LADDER::HEXA memorial{};
 U tick{};STAR::VIEW star[2]{};POINT position[2]{};
 L::WITNESS linking{};unsigned uv_bonus{};bool valid=false;
};
// Discrete closed figure-eight, crossing twice per eight logical samples.
// Coordinates are illustrative sky units, not measured astronomy.
inline constexpr POINT PATH[8]={{0,0,12},{-3,2,12},{-6,0,12},{-3,-2,12},
 {0,0,12},{3,2,12},{6,0,12},{3,-2,12}};
constexpr SKY sample(U tick) noexcept {
 SKY s{};s.tick=tick;s.memorial=::GLONASS::QUASER_LADDER::unpack_byte(::GLONASS::V_DAY_D_DAY::BOOKMARK,1);unsigned q=unsigned(tick%8);
 s.star[0]=STAR::PROJECT({true,true},q%4);
 s.star[1]=STAR::PROJECT({false,true},q%4);
 s.position[0]=PATH[q];s.position[1]=PATH[(q+4)%8];
 s.valid=::GLONASS::QUASER_LADDER::pack(s.memorial)==::GLONASS::V_DAY_D_DAY::BOOKMARK&&s.star[0].valid&&s.star[1].valid&&
 L::build({1,2},{1,1,0,q,true},s.linking)==L::STATUS::EXACT;
 s.uv_bonus=s.valid&&tick?1u:0u;return s;
}
// One bonus plant-second per accepted logical game step, not per render.
// Derivable from persisted step; no additional clock field or save schema.
constexpr bool growth_seconds(U seconds,U accepted_steps,U& out) noexcept {
 if(accepted_steps>~U(0)-seconds)return false;
 out=seconds+accepted_steps;return true;
}
constexpr bool fixtures() noexcept {
 U age=0;auto s=sample(1);
 return sample(0).valid&&sample(0).uv_bonus==0&&s.valid&&s.uv_bonus==1&&
 s.linking.symbol==U'\u0142'&&s.position[0].x!=s.position[1].x&&
 growth_seconds(15,15,age)&&age==30&&!growth_seconds(~U(0),1,age);
}
static_assert(fixtures());
}
