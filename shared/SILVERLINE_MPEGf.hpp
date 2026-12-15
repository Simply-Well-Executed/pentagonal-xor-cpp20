// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_BLOCKCHAIN.hpp"
namespace GLONASS::SILVERLINE::MPEG {
namespace MPEGi=::GLONASS::SILVERLINE::ROSE::HIERARCHY;
namespace MPEGb=::GLONASS::SILVERLINE::ROSE;
namespace MPEGp=::GLONASS::SILVERLINE::ONE_LOT;
namespace MPEGf=::GLONASS::SILVERLINE::BLOCKCHAIN;
// Project-specific designations, not standardized MPEG picture types.
// MPEGd and the existing frame object retain their original semantics.
enum class STATION:unsigned {D07=7,D08=8,D09=9};
enum class COMPONENT:unsigned {MPEGi=1,MPEGb=2,MPEGp=3};
constexpr bool identify(STATION s,COMPONENT& out) noexcept {
 switch(s){
 case STATION::D07:out=COMPONENT::MPEGi;return true;
 case STATION::D08:out=COMPONENT::MPEGb;return true;
 case STATION::D09:out=COMPONENT::MPEGp;return true;
 }
 return false;
}
constexpr bool station(COMPONENT c,STATION& out) noexcept {
 switch(c){
 case COMPONENT::MPEGi:out=STATION::D07;return true;
 case COMPONENT::MPEGb:out=STATION::D08;return true;
 case COMPONENT::MPEGp:out=STATION::D09;return true;
 }
 return false;
}
inline constexpr bool RELEASE_HOLD=MPEGf::RELEASE_HOLD;
}
