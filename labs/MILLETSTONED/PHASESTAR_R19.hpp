#pragma once
// SPDX-License-Identifier: 0BSD
#include "PCMR_LADDERDI_R18.hpp"
namespace milletstoned::lot30 {
using U=lot28::U;using Ratio=lot28::Ratio;
constexpr bool order(unsigned m){return m==2||m==4||m==8||m==16;}
constexpr bool encode(unsigned m,unsigned symbol,Ratio& out){
 return order(m)&&symbol<m&&lot26::reduce({symbol,m},out);
}
// Exact symbolic constellation decoder. Off-grid observations rejected.
constexpr bool decode(unsigned m,Ratio phase,unsigned& out){
 if(!order(m)||!phase.d||phase.n>=phase.d)return false;
 Ratio x{};if(!lot28::multiply(phase,{m,1},x)||x.d!=1||x.n>=m)return false;
 out=static_cast<unsigned>(x.n);return true;
}
constexpr bool differential(unsigned m,unsigned prior,unsigned symbol,unsigned& out){
 if(!order(m)||prior>=m||symbol>=m)return false;out=(prior+symbol)%m;return true;
}
constexpr bool recover(unsigned m,unsigned prior,unsigned current,unsigned& out){
 if(!order(m)||prior>=m||current>=m)return false;out=(current+m-prior)%m;return true;
}
struct Clock {U tick{},period{};bool seen{};};
constexpr bool accept(Clock& c,U tick){
 if(!c.period||(c.seen&&(tick<=c.tick||tick-c.tick!=c.period)))return false;
 c.tick=tick;c.seen=true;return true;
}
// Phase is rational turns, no waveform, noise or hardware qualification.
inline constexpr bool RELEASE_HOLD=true;
}
