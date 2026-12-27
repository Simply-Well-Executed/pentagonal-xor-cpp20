/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_CROWN_USAFACTS_R07.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_TRENDING_R08 {
namespace R=SOLDAT_CROWN_USAFACTS_R07;namespace H=R::H;namespace X=R::X;
inline constexpr unsigned hot_D=1,hot_J=2,no_match=145;
// HOT means excluded from the active candidate view, not erased from custody.
// Zero is an allowed boundary. Every negative owned witness is disqualifying.
struct Sift {
 H::Receipt evidence{};
 unsigned hot{},active{};
};
constexpr bool sift(const H::Receipt& r,Sift& out) noexcept {
 if(!H::audit(r))return false;
 Sift s{};s.evidence=r;s.active=H::crown_mask;
 if(r.source.lane[H::D_slot]<0||r.slot[11]<0||r.slot[12]<0){
  s.hot|=hot_D;s.active&=~((1u<<3)|(1u<<11)|(1u<<12));
 }
 if(r.source.lane[H::J_slot]<0||r.slot[9]<0||r.slot[10]<0){
  s.hot|=hot_J;s.active&=~((1u<<8)|(1u<<9)|(1u<<10));
 }
 // J-D depends on both lanes: suppress it if either source is excluded.
 if(s.hot&hot_D)s.active&=~(1u<<9);
 out=s;return true;
}
constexpr bool audit(const Sift& s) noexcept {
 Sift q{};return sift(s.evidence,q)&&s.hot==q.hot&&s.active==q.active;
}
struct Scan {
 Sift frame[145]{};
 unsigned count[4]{},first{no_match};
};
constexpr bool scan(const X::Frame& input,Scan& out) noexcept {
 if(!X::valid(input))return false;
 Scan s{};auto f=input;
 for(unsigned k=0;k<=144;++k){
  H::Receipt r{};if(!H::press(f,r)||!sift(r,s.frame[k]))return false;
  const unsigned m=s.frame[k].hot;
  ++s.count[m];if(m==0&&s.first==no_match)s.first=k;
  if(k<144&&!X::turn(f,k%9))return false;
 }
 if(!X::same(input,f))return false;
 out=s;return true;
}
// Independent of rotations: actual ordered observations, not signed rank transport.
// Strict increase/decrease and ties are preserved; no temporal inference here.
enum class Direction { rising,falling,flat,mixed };
constexpr Direction direction(int a,int b,int c) noexcept {
 if(a<b&&b<c)return Direction::rising;
 if(a>b&&b>c)return Direction::falling;
 if(a==b&&b==c)return Direction::flat;
 return Direction::mixed;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
