/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_STARSONLYFLY_R01.hpp"
#include "BIOFIZZ_SOUND_R01.hpp"
#include "BIOFIZZ_CRYPTOSTAR_R01.hpp"
namespace SWE::BIOFIZZ::STARSONLYFLY_R01 {
namespace M=MATH_STARSONLYFLY_R01;
namespace A=SAMPLESTAR_R01;namespace S=SOUND_R01;namespace C=CRYPTOSTAR_R01;
using U=M::U;using State=M::State;
struct Request {
 U cycle{},linked_voice{};
 S::Control sound{};A::Request sample{};S::Frame frame{};C::Request crypto{};
};
struct Witness {
 U cycle{},linked_voice{};
 S::Tone tone{};A::Witness sample{};S::Frame frame_source{};S::Output frame{};C::Witness crypto{};
 M::Constellation stars{};
 bool sample_link{},voice_link{},candidate_ready{},authorized{},physical_audio{};
};
// All submodels execute independently; a known failure is not hidden by a
// missing unrelated observation. Structurally invalid inputs reject unchanged.
// Cross-domain bridge is a local consistency check, not a signed audio frame.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(!in.cycle||!in.linked_voice)return false;
 Witness w{};w.cycle=in.cycle;w.linked_voice=in.linked_voice;w.frame_source=in.frame;
 if(!S::generate(in.sound,w.tone)||!A::evaluate(in.sample,w.sample)||
 !S::mix(in.frame,w.frame)||!C::evaluate(in.crypto,w.crypto))return false;
 const auto& o=w.tone.oscillator.oscillator;
 using Profile=A::S::S::STATE;
 const auto profile=w.tone.oscillator.profile_state;
 const State sound=profile==Profile::FAIL?State::fail:
 profile==Profile::PASS&&w.tone.oscillator.codec_available?State::pass:State::hold;
 w.sample_link=w.sample.sample.index==o.before.index&&
 w.sample.sample.rate==S::M::F::RATE&&w.sample.sample.pcm==o.reference.pcm;
 const State sample=!w.sample_link||w.sample.profile_state==Profile::FAIL||
 w.sample.five_faces.state==State::fail?State::fail:
 w.sample.candidate_ready&&w.sample.codec_available?State::pass:State::hold;
 for(U i=0ULL;i<in.frame.count;++i){
  const auto& v=in.frame.voices[i];
  if(v.source==in.linked_voice){
   w.voice_link=w.frame.contributions[i].active&&v.frame==o.before.index&&
   v.rate==S::M::F::RATE&&v.reference==o.reference.pcm&&
   v.shadow==o.shadow.pcm&&v.blend==in.sound.blend;
  }
 }
 const State crypto=w.crypto.arithmetic_available?State::pass:State::hold;
 const State selector=w.crypto.state==C::State::pass?State::pass:
 w.crypto.state==C::State::fail?State::fail:State::hold;
 const State states[5]={sound,sample,w.voice_link?State::pass:State::fail,crypto,selector};
 if(!M::hypernion(states,w.stars))return false;
 w.candidate_ready=w.stars.gate.state==State::pass;
 out=w;return true;
}
inline constexpr bool AUTHENTICATION=false,PRIVATE_KEY_RECOVERY=false,
 NATIVE_QUALIFIED=false,REALTIME_QUALIFIED=false,RELEASE_HOLD=true;
}
