/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SOLDAT_EGYPTIAN_HAIRCUT_R06.hpp"
namespace GLONASS::BIOFIZZ::SOLDAT_CROWN_USAFACTS_R07 {
namespace H=SOLDAT_EGYPTIAN_HAIRCUT_R06;
namespace X=H::X;
// Nine distinct strictly positive dollar observations, not geometric lengths.
// Rank dictionary is required for exact inversion. Reject ties, do not invent ranks.
struct Values {int usd[9]{};};
struct Encoded {Values key{};X::Frame frame{};};
constexpr bool encode(const Values& v,Encoded& out) noexcept {
 Encoded e{};
 for(unsigned i=0;i<9;++i){
  if(v.usd[i]<=0)return false;
  unsigned rank=1;
  for(unsigned j=0;j<9;++j){
   if(i!=j&&v.usd[i]==v.usd[j])return false;
   if(v.usd[j]<v.usd[i])++rank;
  }
  e.frame.lane[i]=static_cast<int>(rank);e.key.usd[rank-1]=v.usd[i];
 }
 if(!X::valid(e.frame))return false;
 out=e;return true;
}
constexpr bool decode(const Values& key,const X::Frame& frame,Values& out) noexcept {
 if(!X::valid(frame)||key.usd[0]<=0)return false;
 for(unsigned i=1;i<9;++i)if(key.usd[i]<=key.usd[i-1])return false;
 Values v{};
 for(unsigned i=0;i<9;++i){
  const int r=frame.lane[i];v.usd[i]=r<0?-key.usd[-r-1]:key.usd[r-1];
 }
 out=v;return true;
}
constexpr bool same(const Values& a,const Values& b) noexcept {
 for(unsigned i=0;i<9;++i)if(a.usd[i]!=b.usd[i])return false;
 return true;
}
// Signs in rotated frames are symbolic transport signs, never source spending.
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
