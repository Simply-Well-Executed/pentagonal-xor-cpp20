/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_EQUSIQUE.hpp"
// User-confirmed assignment V02; historical V01 fixture remains unchanged.
// Confirmation establishes project mapping only, not rendered phase or pitch.
namespace GLONASS::BIOFIZZ::FLEC_R09::EQUSIQUE_V02 {
namespace E=FLEC_R09::EQUSIQUE;
using E::MARK;using E::STYLE;
inline constexpr unsigned REVISION=2;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr MARK ASSIGNMENT[E::COUNT]={MARK::M56_745,MARK::M357_45,MARK::M183_645};
constexpr bool confirmed(const E::FUSION& f) noexcept {
 if(!E::ready(f))return false;
 for(unsigned i=0;i<E::COUNT;++i)if(f.head[i].mark!=ASSIGNMENT[i])return false;
 return true;
}
// Explicit selection only; preserve identities and other fields. No implicit mutation.
constexpr bool select_confirmed(const E::FUSION& input,E::FUSION& output) noexcept {
 if(!E::ready(input))return false;
 E::FUSION f=input;
 for(unsigned i=0;i<E::COUNT;++i)f.head[i].mark=ASSIGNMENT[i];
 if(!confirmed(f))return false;
 output=f;return true;
}
constexpr bool fixture() noexcept {
 const auto old=E::fixture_fusion();E::FUSION f{};
 if(confirmed(old)||!select_confirmed(old,f)||!confirmed(f))return false;
 if(old.head[0].mark!=MARK::M183_645||old.head[2].mark!=MARK::M56_745)return false;
 constexpr E::U natural[]={60825600000ULL,335517120000ULL,19316160000ULL};
 constexpr E::U target[]={56745000000ULL,357450000000ULL,183645000000ULL};
 constexpr E::U additional[]={355919400000ULL,21932880000ULL,164328840000ULL};
 for(unsigned i=0;i<E::COUNT;++i){
  E::PHASE w{};
  if(f.head[i].identity!=old.head[i].identity||
     !E::phase(static_cast<STYLE>(i),f.head[i].mark,880,w)||
     w.natural!=natural[i]||w.target!=target[i]||w.additional!=additional[i])return false;
 }
 return f.kilohm_identity==old.kilohm_identity&&f.resistance_ohm==old.resistance_ohm;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::EQUSIQUE_V02
