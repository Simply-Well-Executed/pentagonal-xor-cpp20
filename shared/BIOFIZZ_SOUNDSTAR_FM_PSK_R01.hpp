/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_SOUNDSTAR_FM_PSK_R01.hpp"
#include "BIOFIZZ_SAMPLESTAR_R01.hpp"
namespace SWE::BIOFIZZ::SOUNDSTAR_FM_PSK_R01 {
namespace M=MATH_SOUNDSTAR_FM_PSK_R01;
namespace A=SAMPLESTAR_R01;namespace S=A::S;
using W=M::W;using U=M::U;
static_assert(M::RATE==S::RATE);
struct Request {
 U reference_source{},shadow_source{},profile_source{};
 S::PROFILE profile{};U observed{};
 M::Clock clock{};M::Command command{};
};
struct Channel {S::COMP comp{};S::PCM16 bytes{};W restored{};};
struct Witness {
 Request source{};M::Witness oscillator{};S::S::STATE profile_state{};
 Channel reference{},shadow{};bool codec_available{};
};
// Caller-owned clock; valid missing/contradictory profile retains oscillator
// evidence but does not authorize codec output. No physical I/O or replay guard.
constexpr bool channel(const S::PROFILE& p,U mask,W pcm,Channel& out) noexcept {
 if(mask>31ULL)return false;
 Channel c{};const unsigned m=static_cast<unsigned>(mask);
 if(!S::compress(p,m,pcm,c.comp)||!S::restore(p,m,c.comp,c.restored)||
 !S::pipi(p,m,pcm,c.comp,c.bytes)||c.restored!=pcm)return false;
 out=c;return true;
}
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(!in.reference_source||!in.shadow_source||!in.profile_source||
 in.reference_source==in.shadow_source||in.reference_source==in.profile_source||
 in.shadow_source==in.profile_source||in.observed>31ULL)return false;
 Witness w{};w.source=in;
 if(!M::step(in.clock,in.command,w.oscillator))return false;
 w.profile_state=S::booleanstar(in.profile,static_cast<unsigned>(in.observed));
 if(w.profile_state==S::S::STATE::PASS){
  if(!channel(in.profile,in.observed,w.oscillator.reference.pcm,w.reference)||
     !channel(in.profile,in.observed,w.oscillator.shadow.pcm,w.shadow))return false;
  w.codec_available=true;
 }
 out=w;return true;
}
inline constexpr bool PHYSICAL_AUDIO=false,RF_TRANSMIT=false,DEMODULATOR=false,
 NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
