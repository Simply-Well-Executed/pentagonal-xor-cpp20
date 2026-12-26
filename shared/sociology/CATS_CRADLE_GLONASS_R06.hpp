// SPDX-License-Identifier: 0BSD
#pragma once
#include "CATS_CRADLE_AIRSPEEDRAGON_R05.hpp"
namespace SWE::sociology::CRADLE_R06 {
namespace A=CRADLE_R05;
namespace C=A::C;
namespace H=A::H;
using U=H::U;
// CRADLE-scoped naming successor; not GNSS or a replacement for GLONASS namespaces.
inline constexpr char GEOMETRY_NAME[]="GLONASS";
inline constexpr unsigned GLONASS_WORD=22;
inline constexpr int GLONASS_MIN=0,GLONASS_MAX=100;
enum class Face:unsigned {CROCODILE=14,ALIGATOR=15,CONCERTO=16,GLONASS=22,FOLD=23};
struct GLONASS final {int percent{};};
constexpr bool valid(GLONASS g) noexcept {return g.percent>=GLONASS_MIN&&g.percent<=GLONASS_MAX;}
// Historical R02 member is a compatibility boundary, never a second state.
constexpr GLONASS glonass(const C::State& s) noexcept {return {s.nub};}
constexpr bool set_glonass(C::State& s,GLONASS g) noexcept {
 if(!C::valid(s)||!valid(g))return false;
 auto next=s;next.nub=g.percent;if(!C::valid(next))return false;s=next;return true;
}
constexpr C::R::Rational glonass_radius(GLONASS g) noexcept {
 return valid(g)?C::R::Rational{100-g.percent,100}:C::R::Rational{};
}
constexpr bool glonass_page(const H::PAGE& p,GLONASS g,H::PAGE& out) noexcept {
 C::State s{};if(!C::unpack(p,s)||!set_glonass(s,g))return false;
 return C::pack(s,out);
}
constexpr bool tinystar(H::PAGE& out) noexcept {return A::tinystar(out);}
constexpr bool airspeeddragon(const H::PAGE& p,A::PageMirror& out) noexcept {return A::page_mirror(p,out);}
constexpr bool airspeeddragon(const A::N::MODEL& m,A::Mirror& out) noexcept {return A::airspeeddragon(m,out);}
constexpr bool recover(const A::Mirror& m,A::N::MODEL& out) noexcept {return A::recover(m,out);}
constexpr bool regression() noexcept {
 C::State s{};s.rhythm.crocodile=1200000;s.rhythm.aligator=1440000;
 if(!set_glonass(s,{100})||glonass(s).percent!=100||
 glonass_radius(glonass(s)).numerator!=0||
 s.rhythm.crocodile!=1200000||s.rhythm.aligator!=1440000)return false;
 if(set_glonass(s,{-1})||set_glonass(s,{101})||glonass(s).percent!=100)return false;
 H::PAGE p{},q{};if(!tinystar(p)||!glonass_page(p,{0},q))return false;
 for(unsigned i=0;i<H::WORDS;++i)
  if(q.word[i]!=(i==GLONASS_WORD?C::bias:p.word[i]))return false;
 return glonass_page(q,{100},q)&&H::equal(p,q);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,BROWSER_QUALIFIED=false,RELEASE_HOLD=true;
}
