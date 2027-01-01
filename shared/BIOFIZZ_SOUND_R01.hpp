/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_SOUND_R01.hpp"
#include "BIOFIZZ_SOUNDSTAR_FM_PSK_R01.hpp"
namespace SWE::BIOFIZZ::SOUND_R01 {
namespace M=MATH_SOUND_R01;namespace F=SOUNDSTAR_FM_PSK_R01;
using W=M::W;using U=M::U;
struct Control {
 F::Request oscillator{};
 W twang{},register_hz{};U register_phase{},blend{};
 bool reverse{};
};
struct Tone {
 Control source{};M::Modulation modulation{};F::Witness oscillator{};
};
// Preserve the selected polarity; caller carries both phase clocks forward.
constexpr bool generate(const Control& in,Tone& out) noexcept {
 Tone w{};w.source=in;
 if(!M::modulation(in.oscillator.command.carrier_hz,in.twang,in.register_hz,
 in.register_phase,in.oscillator.command.key,in.blend,w.modulation))return false;
 auto r=in.oscillator;
 // The derived deviation is authoritative; reject conflicting duplicate input.
 const W d=in.reverse?w.modulation.opposite:w.modulation.deviation;
 if(r.command.deviation_hz!=d)return false;
 if(!F::evaluate(r,w.oscillator))return false;
 out=w;return true;
}
struct Voice {
 U source{},frame{},rate{};W reference{},shadow{},h{},l{};U blend{};
};
struct Frame {
 U index{},rate{},count{},lanes{},enabled[2]{};
 Voice voices[M::VOICES]{};
};
struct Contribution {U source{},slot{},lane{};M::Vector vector{};W blend_n{},x_n{},y_n{};bool active{};};
struct Output {
 U index{};M::Schedule schedule{};U enabled[2]{};
 Contribution contributions[M::VOICES]{};
 W x_n{},y_n{},denominator{},x_pcm{},y_pcm{},x_residual{},y_residual{};
};
// A generated tone can feed a 48 kHz frame without resampling.
// Other allowed rates require caller-supplied PCM; profile HOLD/FAIL is not playable.
constexpr bool voice(const Tone& tone,U source,W h,W l,Voice& out) noexcept {
 M::Vector v{};
 if(!source||!tone.oscillator.codec_available||!M::spatial(h,l,v))return false;
 // Validate the retained source before exporting its sample.
 Tone check{};if(!generate(tone.source,check)||!check.oscillator.codec_available)return false;
 out={source,check.oscillator.oscillator.before.index,M::F::RATE,check.oscillator.reference.restored,
 check.oscillator.shadow.restored,h,l,check.source.blend};return true;
}
constexpr bool round_pcm(W n,W d,W& q,W& residual) noexcept {
 if(d<1LL||d>256000000000LL||n< -8388608000000000LL||n>8388608000000000LL)return false;
 const W a=n<0LL?-n:n;W v=a/d;const W r=a%d;
 if(2LL*r>d||(2LL*r==d&&v%2LL==0LL))++v;
 if(n<0LL)v=-v;
 if(v< -32768LL||v>32767LL)return false;
 q=v;residual=n-v*d;return true;
}
// EQUALIZER: deterministic logical TDM. All enabled voices contribute once
// to the SAME output frame. No actual threads, deadline guarantee, DAC or EQ filter.
// Normalize by active count and fixed vector scale for headroom, not loudness law.
constexpr bool mix(const Frame& in,Output& out) noexcept {
 if(in.count>M::VOICES)return false;
 U lo=0ULL,hi=0ULL;
 if(!M::low_mask(in.count>64ULL?64ULL:in.count,lo)||
 !M::low_mask(in.count>64ULL?in.count-64ULL:0ULL,hi)||
 (in.enabled[0]&~lo)||(in.enabled[1]&~hi))return false;
 Output w{};w.index=in.index;w.enabled[0]=in.enabled[0];w.enabled[1]=in.enabled[1];
 U active=0ULL;
 for(U i=0ULL;i<in.count;++i){
  const auto& v=in.voices[i];auto& c=w.contributions[i];
  if(!v.source||v.frame!=in.index||v.rate!=in.rate||v.reference< -32768LL||v.reference>32767LL||
  v.shadow< -32768LL||v.shadow>32767LL||v.blend>1000ULL||
  !M::spatial(v.h,v.l,c.vector))return false;
  for(U j=0ULL;j<i;++j)if(v.source==in.voices[j].source)return false;
  c.source=v.source;c.active=(in.enabled[i/64ULL]&(1ULL<<(i%64ULL)))!=0ULL;
  if(!c.active)continue;
  if(!in.lanes||in.lanes>16ULL)return false;
  c.slot=active/in.lanes;c.lane=active%in.lanes;++active;
  c.blend_n=v.reference*(1000LL-W(v.blend))+v.shadow*W(v.blend);
  c.x_n=c.blend_n*c.vector.x;c.y_n=c.blend_n*c.vector.y;
  w.x_n+=c.x_n;w.y_n+=c.y_n;
 }
 if(!M::schedule(active,in.lanes,in.rate,w.schedule))return false;
 w.denominator=active?W(active)*2000000000LL:1LL;
 if(!round_pcm(w.x_n,w.denominator,w.x_pcm,w.x_residual)||
 !round_pcm(w.y_n,w.denominator,w.y_pcm,w.y_residual))return false;
 out=w;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,REALTIME_QUALIFIED=false,
 SPATIAL_RENDERER_QUALIFIED=false,RELEASE_HOLD=true;
}
