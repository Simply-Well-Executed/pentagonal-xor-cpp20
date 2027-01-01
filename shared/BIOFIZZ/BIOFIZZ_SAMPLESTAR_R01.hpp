/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_SAMPLESTAR_R01.hpp"
#include "BIOFIZZ_GGNORE_R01.hpp"
#include "BIOFIZZ_FLEC_R09_SOUNDSTAR.hpp"
namespace SWE::BIOFIZZ::SAMPLESTAR_R01 {
namespace M=MATH_SAMPLESTAR_R01;
namespace G=GGNORE_R01;
namespace S=GLONASS::BIOFIZZ::FLEC_R09::SOUNDSTAR;
using W=M::W;using U=M::U;
static_assert(M::RATE==S::RATE&&M::FULL==S::FULL);
struct Request {
 G::Request pyramid{};
 U sample_source{},reference_source{},profile_source{};
 S::PROFILE profile{};
 U sound_observed{},face_observed{};
 W amplitude{},expected_pcm{};
 U sample_index{},delay{},rate{};
};
struct Witness {
 Request source{};G::Witness pyramid{};M::Sample sample{};
 S::S::STATE profile_state{};S::COMP comp{};
 W codec_base{},codec_restored{},codec_residual{};
 S::PCM16 bytes{};bool codec_available{},reference_matches{};
 M::Gate five_faces{};
 bool candidate_ready{},physical_capture{},payload_authorized{};
};
// HYPERNION in the local FLEC sense: model sample coordinates and data.
// SOUNDSTAR profile faces and pyramid faces are independent five-way gates.
// The radio coordination is a hypothetical witness, not a prerequisite of
// conventional digital audio. No hardware, MIDI synthesis or WAV transport.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(in.sound_observed>M::ALL||in.face_observed>M::ALL||
    in.expected_pcm< -32768LL||in.expected_pcm>32767LL)return false;
 const U sources[3]={in.sample_source,in.reference_source,in.profile_source};
 for(U i=0ULL;i<3ULL;++i){
  if(!sources[i])return false;
  for(U j=0ULL;j<i;++j)if(sources[i]==sources[j])return false;
  for(U j=0ULL;j<3ULL;++j)if(sources[i]==in.pyramid.exchange.actor_sources[j])return false;
  for(U j=0ULL;j<4ULL;++j)if(sources[i]==in.pyramid.exchange.coordination.sources[j])return false;
  if(sources[i]==in.pyramid.biofizz_source||sources[i]==in.pyramid.ggnore_source)return false;
 }
 Witness w{};w.source=in;
 if(!G::evaluate(in.pyramid,w.pyramid)||
    !M::sample(in.amplitude,in.sample_index,in.delay,in.rate,w.sample))return false;
 W old_pcm=0LL;S::TIMING timing{};
 if(!S::quantize(in.amplitude,old_pcm)||old_pcm!=w.sample.pcm||
    !S::organize(in.sample_index,in.delay,timing)||
    timing.original!=w.sample.index||timing.scheduled!=w.sample.scheduled)return false;
 w.reference_matches=w.sample.pcm==in.expected_pcm;
 w.profile_state=S::booleanstar(in.profile,static_cast<unsigned>(in.sound_observed));
 if(w.profile_state==S::S::STATE::PASS){
  if(!S::compress(in.profile,static_cast<unsigned>(in.sound_observed),w.sample.pcm,w.comp)||
     !S::expand_base(in.profile,static_cast<unsigned>(in.sound_observed),w.comp,w.codec_base)||
     !S::restore(in.profile,static_cast<unsigned>(in.sound_observed),w.comp,w.codec_restored)||
     !S::B::recover(w.comp.remainder,w.codec_residual)||
     !S::pipi(in.profile,static_cast<unsigned>(in.sound_observed),w.sample.pcm,w.comp,w.bytes)||
     w.codec_restored!=w.sample.pcm||w.codec_base+w.codec_residual!=w.sample.pcm)return false;
  w.codec_available=true;
 }
 const auto& a=w.pyramid.actors;
 const W p=a.duplex.magnitude;
 // Compute all present predicates; do not short-circuit away evidence.
 U observed=in.face_observed,passed=0ULL;
 if(w.profile_state==S::S::STATE::HOLD)observed&=~1ULL;
 if(!w.codec_available)observed&=~4ULL;
 const bool checks[5]={
  w.pyramid.geometric_closed&&w.profile_state==S::S::STATE::PASS,
  a.route.intentional_tx_model&&a.buf33.tx.n==3LL*p&&a.buf33.tx.d==1LL&&
   a.buf33.inverse.n==3LL*p&&a.buf33.inverse.d==3LL,
  w.codec_available&&w.reference_matches&&a.coordination.modeled_catch&&
   a.vec9a.rx.n==-p&&a.vec9a.rx.d==3LL&&a.vec9a.return_geometry.inside,
  a.sixndy.ground==G::A::T::Pole::west&&a.sixndy.crosshair_aligned&&
   a.sixndy.jig_x==24LL&&a.sixndy.jig_y==32LL&&a.sixndy.jig_h==40LL,
  w.pyramid.cycle_closed&&!w.pyramid.automatic_rematch
 };
 for(U i=0ULL;i<5ULL;++i)if((observed&(1ULL<<i))&&checks[i])passed|=1ULL<<i;
 if(!M::pentagonal_and(observed,passed,w.five_faces))return false;
 w.candidate_ready=w.five_faces.state==M::State::pass;
 out=w;return true;
}
inline constexpr bool ANALOG_CAPTURE=false,ACOUSTIC_QUALIFIED=false,
 NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
