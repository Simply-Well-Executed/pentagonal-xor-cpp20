// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAILONZA.hpp"

namespace SWE::ALONZ_ROOM {
namespace LAB=SWE::RESPIRATION_LAB;
enum class GROUP : unsigned char { NONE, PLAY, EAT };
enum class ACTIVITY : unsigned char { REST, YO_YO, BOOK, TABLET, WATER, RANDOM_FOOD, MANGO, SLEEP };
enum class FOOD : unsigned char { RICE_CRACKER, RICE_BALL, SANDWICH, APPLE, PRETZEL, STRAWBERRY, COUNT };
enum class ITEM : unsigned char { NONE, YO_YO, BOOK, TABLET, WATER, FOOD, MANGO };
enum class HAIR : unsigned char { LAVENDER };
inline constexpr HAIR JUNGIAN_ROOF_DISPLAY=HAIR::LAVENDER;
inline constexpr LAB::VIEW_SIDE PROP_SIDE=LAB::VIEW_SIDE::LEFT;
struct NIGHTSTAND final {
    bool lamp_on=true;
    bool yo_yo=true, book=true, tablet=true, water=true, food=true, mango=true;
};
struct STRATIFIAR final {
    GROUP group=GROUP::PLAY;
    ACTIVITY activity=ACTIVITY::REST;
    NIGHTSTAND nightstand{};
    LAB::YO_YO yo_yo{};
    FOOD food=FOOD::RICE_CRACKER;
};
[[nodiscard]] constexpr GROUP PARENT(ACTIVITY a) noexcept {
    switch(a) {
        case ACTIVITY::YO_YO: case ACTIVITY::BOOK: case ACTIVITY::TABLET: return GROUP::PLAY;
        case ACTIVITY::WATER: case ACTIVITY::RANDOM_FOOD: case ACTIVITY::MANGO: return GROUP::EAT;
        default: return GROUP::NONE;
    }
}
[[nodiscard]] constexpr ITEM HELD(const STRATIFIAR& s) noexcept {
    switch(s.activity) {
        case ACTIVITY::YO_YO: return ITEM::YO_YO;
        case ACTIVITY::BOOK: return ITEM::BOOK;
        case ACTIVITY::TABLET: return ITEM::TABLET;
        case ACTIVITY::WATER: return ITEM::WATER;
        case ACTIVITY::RANDOM_FOOD: return ITEM::FOOD;
        case ACTIVITY::MANGO: return ITEM::MANGO;
        default: return ITEM::NONE;
    }
}
// Availability is inventory, not current location. Location is derived once.
[[nodiscard]] constexpr bool STORED(const STRATIFIAR& s,ITEM item) noexcept {
    if(item==HELD(s)) return false;
    switch(item) {
        case ITEM::YO_YO:return s.nightstand.yo_yo;
        case ITEM::BOOK:return s.nightstand.book;
        case ITEM::TABLET:return s.nightstand.tablet;
        case ITEM::WATER:return s.nightstand.water;
        case ITEM::FOOD:return s.nightstand.food;
        case ITEM::MANGO:return s.nightstand.mango;
        default:return false;
    }
}
[[nodiscard]] constexpr STRATIFIAR OPEN(STRATIFIAR s,GROUP g) noexcept {
    if(s.activity==ACTIVITY::SLEEP) return s;
    if(g==GROUP::PLAY || g==GROUP::EAT) s.group=s.group==g?GROUP::NONE:g;
    return s;
}
[[nodiscard]] constexpr STRATIFIAR CHOOSE(STRATIFIAR s,ACTIVITY a,FOOD food=FOOD::COUNT) noexcept {
    if(s.activity==ACTIVITY::SLEEP) return s;
    if(a==ACTIVITY::SLEEP || a==ACTIVITY::REST) {
        s.activity=a; s.group=GROUP::NONE; s.yo_yo.pose=LAB::POSE::REST;
        if(a==ACTIVITY::SLEEP) s.nightstand.lamp_on=false;
        return s;
    }
    const auto parent=PARENT(a);
    if(parent==GROUP::NONE || parent!=s.group) return s;
    switch(a) {
        case ACTIVITY::YO_YO: if(!s.nightstand.yo_yo) return s; break;
        case ACTIVITY::BOOK: if(!s.nightstand.book) return s; break;
        case ACTIVITY::TABLET: if(!s.nightstand.tablet) return s; break;
        case ACTIVITY::WATER: if(!s.nightstand.water) return s; break;
        case ACTIVITY::MANGO: if(!s.nightstand.mango) return s; break;
        case ACTIVITY::RANDOM_FOOD:
            if(!s.nightstand.food || static_cast<unsigned>(food)>=static_cast<unsigned>(FOOD::COUNT)) return s;
            s.food=food; break;
        default: return s;
    }
    if(a==ACTIVITY::YO_YO) s.yo_yo=LAB::PLAY(s.yo_yo,true,false);
    else s.yo_yo.pose=LAB::POSE::REST;
    s.activity=a;
    if(a==ACTIVITY::BOOK) s.nightstand.lamp_on=true;
    return s;
}
[[nodiscard]] constexpr STRATIFIAR WAKE(STRATIFIAR s) noexcept {
    if(s.activity==ACTIVITY::SLEEP) s.activity=ACTIVITY::REST;
    return s;
}
[[nodiscard]] constexpr STRATIFIAR LAMP(STRATIFIAR s,bool on) noexcept {
    if(s.activity!=ACTIVITY::SLEEP) s.nightstand.lamp_on=on;
    return s;
}
// Explicit source-preserving presentation adapter; no change to canonical
// SELF, ALONZ rig, JUNGIAN_ROOF or laboratory evidence.
template<class SELF,class ROOF,class ALONZ>
struct PROJECTION final {
    SELF self; ROOF roof; ALONZ alonz; STRATIFIAR room;
};
template<class SELF,class ROOF,class ALONZ>
[[nodiscard]] constexpr PROJECTION<SELF,ROOF,ALONZ> PROJECT(
    const SELF& self,const ROOF& roof,const ALONZ& alonz) {
    return {self,roof,alonz,{}};
}
}
