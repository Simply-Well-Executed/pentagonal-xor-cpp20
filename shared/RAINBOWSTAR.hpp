// SPDX-License-Identifier: 0BSD
#pragma once
#include "TOOTIFRUITI_ORB9D.hpp"
#include "BOOLEANSTAR.hpp"
#include "QAEASER.hpp"
// RAINBOWSTAR: structural admission only, not empirical qualification.
namespace GLONASS::RAINBOWSTAR {
namespace O=::GLONASS::TOOTIFRUITI_ORB9D;
namespace J=O::J;
namespace B=::swe::geometry::booleanstar;
enum class STATE { HOLD,READY,REJECTED };
struct GATE { bool value=true; bool present=false; };
struct STAR {
 O::PROJECTION orb{};
 J::DIGITS digits{};
 unsigned q{};
 J::RGB color{};
 B::TRACE trace{};
 STATE state=STATE::HOLD;
};
// SAPHIRE, FRUITROLL, ROLLAPONGA, ROLLERPIN, JEWELA in this order.
// Explicit caller gates do not substitute for computed structural checks.
constexpr STAR build(const O::PROJECTION& orb,J::DIGITS digits,
 const GATE (&gates)[5]) noexcept {
 STAR s{};s.orb=orb;s.digits=digits;
 B::STEP steps[5]{};
 for(unsigned i=0;i<5;++i)steps[i]={B::OP::AND,gates[i].value,gates[i].present};
 s.trace=B::chain(true,steps,5);
 if(!O::verify(orb)||!J::roll(digits,s.q)||!J::color(digits.c,s.color)){
  s.state=STATE::REJECTED;return s;
 }
 const auto d=J::unroll(s.q);
 if(!d.valid||d.a!=digits.a||d.b!=digits.b||d.c!=digits.c||d.d!=digits.d||d.e!=digits.e){
  s.state=STATE::REJECTED;return s;
 }
 for(unsigned i=0;i<5;++i)if(gates[i].present&&!gates[i].value){s.state=STATE::REJECTED;return s;}
 if(s.trace.result.status==B::STATUS::READY&&s.trace.result.value)s.state=STATE::READY;
 return s;
}
constexpr bool verify(const STAR& s) noexcept {
 if(s.state!=STATE::READY||!s.trace.initial||s.trace.completed!=5||
 s.trace.result.status!=B::STATUS::READY||!s.trace.result.value||!O::verify(s.orb))return false;
 for(unsigned i=0;i<5;++i)if(!s.trace.before[i]||!s.trace.after[i])return false;
 unsigned q=0;J::RGB c{};
 return J::roll(s.digits,q)&&q==s.q&&J::color(s.digits.c,c)&&
 c.r==s.color.r&&c.g==s.color.g&&c.b==s.color.b;
}
inline constexpr bool RELEASE_HOLD=true;
}
