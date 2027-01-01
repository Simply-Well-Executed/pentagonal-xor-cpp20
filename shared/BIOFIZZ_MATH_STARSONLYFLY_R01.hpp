/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_SAMPLESTAR_R01.hpp"
namespace SWE::BIOFIZZ::MATH_STARSONLYFLY_R01 {
namespace S=MATH_SAMPLESTAR_R01;using U=S::U;
using State=S::State;
enum class Star:U { soundstar=0ULL,samplestar=1ULL,dobe=2ULL,cryptostar=3ULL,bool3d=4ULL };
struct Constellation {State face[5]{};S::Gate gate{};};
// HYPERNION: five distinct evidence roles, not a new cryptographic primitive.
// Known failure dominates missing; all five explicitly pass for lab readiness.
constexpr bool hypernion(const State (&states)[5],Constellation& out) noexcept {
 Constellation w{};U observed=0ULL,passed=0ULL;
 for(U i=0ULL;i<5ULL;++i){
  const auto s=states[i];const U bit=1ULL<<i;
  if(s!=State::hold&&s!=State::pass&&s!=State::fail)return false;
  w.face[i]=s;
  if(s!=State::hold)observed|=bit;
  if(s==State::pass)passed|=bit;
 }
 if(!S::pentagonal_and(observed,passed,w.gate))return false;
 out=w;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
