// SPDX-License-Identifier: 0BSD
#pragma once
#include "TIMELINE.hpp"
// Exploratory laboratory vocabulary; no anatomical or device model.
namespace TRYOUR {
struct PING {double ANGLE;}; // radians
struct PONG {
    double MASS,VELOCITY; // kg, m/s
    constexpr double MOMENTUM() const noexcept{return MASS*VELOCITY;}
};
struct JOINT {PING ANGULAR;PONG LINEAR;};
constexpr JOINT FUSION(PING ping,PONG pong) noexcept{return {ping,pong};}
}
namespace MUSCLE_FIBRIN_SPINS {
using ANGULAR=TRYOUR::PING;
using MOMENTUM=TRYOUR::PONG;
using JOINT=TRYOUR::JOINT;
using TRYOUR::FUSION;
// Bounded numerical receipt; no inference of muscle force or biological motion.
struct RECEIPT {JOINT source;::TIMELINE::TIME event,present;bool valid;};
constexpr RECEIPT OBSERVE(JOINT j,::TIMELINE::TIME event,::TIMELINE::TIME present) noexcept {
    const bool valid=event!=0&&present!=0&&!::TIMELINE::BOOLEANS(event,present)&&
        j.ANGULAR.ANGLE>=-1e6&&j.ANGULAR.ANGLE<=1e6&&
        j.LINEAR.MASS>=0&&j.LINEAR.MASS<=1e6&&
        j.LINEAR.VELOCITY>=-1e6&&j.LINEAR.VELOCITY<=1e6;
    return {j,event,present,valid};
}
}
