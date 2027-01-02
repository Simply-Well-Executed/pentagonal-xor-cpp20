/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_RHYME.hpp"
// BIOFIZZ annulus: typed display/custody placement only; not DSP execution or release admission.
namespace GLONASS::BIOFIZZ::FLEC_R09::RHYME_BIOFIZZ {
namespace R=FLEC_R09::RHYME;
using R::U;
inline constexpr unsigned COUNT=12;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
enum class MODULE:unsigned {SOUNDWAVE,LAMBDA,Z_CLINE,MOSFETTING,ORGANISMS,CROCODILE,ALIGATOR,TINASTAR,ARCARC,PiPi,GOLDEN,VAMPIRE};
enum class EVIDENCE:unsigned {UNOBSERVED,REPORTED,CONTRADICTED};
struct SECTOR {MODULE module{};unsigned ordinal{},start_degrees{},end_degrees{};};
// Half-open sectors clockwise from display top; independent of PING, vertex parity and execution order.
constexpr bool sector(unsigned index,SECTOR& out) noexcept {
 if(index>=COUNT)return false;
 out={static_cast<MODULE>(index),index+1,30*index,30*(index+1)};return true;
}
struct ANNULUS {R::B::CUSTODY key{};U frame_identity{};EVIDENCE evidence[COUNT]{};};
constexpr bool valid(const ANNULUS& a) noexcept {
 if(!R::B::valid(a.key)||!a.frame_identity)return false;
 for(unsigned i=0;i<COUNT;++i)if(unsigned(a.evidence[i])>unsigned(EVIDENCE::CONTRADICTED))return false;
 return true;
}
struct SUMMARY {unsigned unobserved{},reported{},contradicted{};};
constexpr bool summarize(const ANNULUS& a,SUMMARY& out) noexcept {
 if(!valid(a))return false;SUMMARY s{};
 for(unsigned i=0;i<COUNT;++i){
  const auto e=a.evidence[i];
  if(e==EVIDENCE::UNOBSERVED)s.unobserved|=1u<<i;
  else if(e==EVIDENCE::REPORTED)s.reported|=1u<<i;
  else s.contradicted|=1u<<i;
 }
 out=s;return true;
}
constexpr bool fixture() noexcept {
 ANNULUS a{{1,2,3,4,5},6,{}};SUMMARY s{};
 if(!summarize(a,s)||s.unobserved!=4095||s.reported||s.contradicted)return false;
 for(unsigned i=0;i<COUNT;++i){
  SECTOR v{};if(!sector(i,v)||unsigned(v.module)!=i||v.ordinal!=i+1||v.start_degrees!=30*i||v.end_degrees!=30*(i+1))return false;
  a.evidence[i]=EVIDENCE::REPORTED;
 }
 if(!summarize(a,s)||s.reported!=4095||s.unobserved||s.contradicted)return false;
 a.evidence[5]=EVIDENCE::CONTRADICTED;
 SECTOR v{};return summarize(a,s)&&s.contradicted==32&&s.reported==4063&&!sector(COUNT,v)&&RELEASE_HOLD;
}
static_assert(fixture()&&sizeof(ANNULUS)<4096);
} // GLONASS::BIOFIZZ::FLEC_R09::RHYME_BIOFIZZ
