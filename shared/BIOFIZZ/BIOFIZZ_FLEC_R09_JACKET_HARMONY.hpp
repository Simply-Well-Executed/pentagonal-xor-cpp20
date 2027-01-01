/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_JACKET_COREAO.hpp"
// N/M-HARMONY candidate: integer turns per common cycle, not empirical age productivity.
namespace GLONASS::BIOFIZZ::FLEC_R09::JACKET_HARMONY {
namespace C=FLEC_R09::JACKET_COREAO;namespace H=C::H;
using H::U;
inline constexpr unsigned DEFAULT_ROTATION=271,COUNT=3;
inline constexpr unsigned TURNS[COUNT]={1,2,5};
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class DIRECTION:unsigned {YIN,YANG};
struct N_HARMONY {unsigned origin{};DIRECTION direction{};unsigned phase[COUNT]{},turns[COUNT]{};};
constexpr unsigned mirror(unsigned phase) noexcept {return (360-phase%360)%360;}
constexpr bool make(unsigned origin,DIRECTION direction,N_HARMONY& out) noexcept {
 if(origin>=360||unsigned(direction)>1)return false;
 N_HARMONY n{};n.origin=origin;n.direction=direction;
 for(unsigned i=0;i<COUNT;++i){
  const unsigned phase=(origin+120*i)%360;
  n.phase[i]=direction==DIRECTION::YIN?phase:mirror(phase);
  n.turns[i]=TURNS[i];
 }
 out=n;return true;
}
constexpr bool valid(const N_HARMONY& n) noexcept {
 N_HARMONY e{};if(!make(n.origin,n.direction,e))return false;
 for(unsigned i=0;i<COUNT;++i)if(n.phase[i]!=e.phase[i]||n.turns[i]!=e.turns[i])return false;
 return true;
}
struct M_HARMONY {N_HARMONY yin{},yang{};};
constexpr bool paired(const M_HARMONY& m) noexcept {
 return valid(m.yin)&&valid(m.yang)&&m.yin.direction==DIRECTION::YIN&&
  m.yang.direction==DIRECTION::YANG&&m.yin.origin==m.yang.origin;
}
// Logical quota only. Independent verification required; not physical capacity.
constexpr bool budget(U capacity,const M_HARMONY& m,bool independently_verified,U& out) noexcept {
 if(!capacity||capacity>C::V::LIMIT)return false;
 out=independently_verified&&paired(m)?capacity:capacity/4;return true;
}
constexpr bool fixture() noexcept {
 M_HARMONY m{};U b=0;
 if(!make(DEFAULT_ROTATION,DIRECTION::YIN,m.yin)||!make(DEFAULT_ROTATION,DIRECTION::YANG,m.yang)||
    !paired(m)||m.yin.phase[0]!=271||m.yin.phase[1]!=31||m.yin.phase[2]!=151||
    m.yang.phase[0]!=89||m.yang.phase[1]!=329||m.yang.phase[2]!=209||
    !budget(32768,m,true,b)||b!=32768||!budget(32768,m,false,b)||b!=8192)return false;
 m.yang.turns[2]=4;return !paired(m)&&budget(32768,m,true,b)&&b==8192;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::JACKET_HARMONY
