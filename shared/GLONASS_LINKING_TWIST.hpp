// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_SYMBOL_DISPLAY_R02.hpp"
#include "GLONASS_OCTOBER11.hpp"
namespace GLONASS::LINKING_TWIST {
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
using U=unsigned long long;
inline constexpr char32_t SYMBOL=static_cast<char32_t>(SYMBOL_DISPLAY::LINKING_CODE_POINT);
inline constexpr unsigned OSI_LAYER=1;
enum class STATUS { HOLD,EXACT,INVALID,CONTRADICTED };
struct PAIR { U positive{},negative{}; };
struct ROUTE { U link{},revision{}; unsigned pair{},half_turns{}; bool present=false; };
struct WITNESS { ROUTE route{}; PAIR source{},endpoint{}; char32_t symbol{}; STATUS state=STATUS::HOLD; };
constexpr bool valid(PAIR p) noexcept {return p.positive&&p.negative&&p.positive!=p.negative;}
constexpr bool same(PAIR a,PAIR b) noexcept {return a.positive==b.positive&&a.negative==b.negative;}
constexpr bool same(ROUTE a,ROUTE b) noexcept {
 return a.link==b.link&&a.revision==b.revision&&a.pair==b.pair&&a.half_turns==b.half_turns&&a.present==b.present;
}
// Discrete cross-sectional position only; identities and electrical polarity
// remain attached to their source conductors. No wire-bit or frame mutation.
constexpr PAIR position(PAIR p,unsigned half_turns) noexcept {
 return half_turns%2?PAIR{p.negative,p.positive}:p;
}
constexpr STATUS build(PAIR p,ROUTE r,WITNESS& out) noexcept {
 if(!r.present)return STATUS::HOLD;
 if(!r.link||!r.revision||r.pair>=4||!valid(p))return STATUS::INVALID;
 out={r,p,position(p,r.half_turns),SYMBOL,STATUS::EXACT};return STATUS::EXACT;
}
constexpr STATUS recover(const WITNESS& w,PAIR expected,ROUTE route,PAIR& out) noexcept {
 WITNESS e{};auto s=build(expected,route,e);if(s!=STATUS::EXACT)return s;
 if(w.state!=STATUS::EXACT||w.symbol!=SYMBOL||!same(w.route,route)||
 !same(w.source,expected)||!same(w.endpoint,e.endpoint))return STATUS::CONTRADICTED;
 auto p=position(w.endpoint,route.half_turns);
 if(!same(p,expected))return STATUS::CONTRADICTED;
 out=p;return STATUS::EXACT;
}
constexpr bool fixtures() noexcept {
 if(SYMBOL!=U'\u0142')return false;
 for(unsigned i=0;i<4;++i)for(unsigned t=0;t<8;++t){
  PAIR p{2*i+1,2*i+2},q{};ROUTE r{1,1,i,t,true};WITNESS w{};
  if(build(p,r,w)!=STATUS::EXACT||recover(w,p,r,q)!=STATUS::EXACT||!same(p,q))return false;
  ++w.endpoint.positive;
  if(recover(w,p,r,q)!=STATUS::CONTRADICTED)return false;
 }
 WITNESS w{};return build({1,2},{},w)==STATUS::HOLD&&build({1,1},{1,1,0,0,true},w)==STATUS::INVALID;
}
static_assert(fixtures());
}
