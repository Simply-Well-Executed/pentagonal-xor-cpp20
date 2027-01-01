/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_PHOTOSYNTHESIS_R01.hpp"
#include "BIOFIZZ_SOUND_R01.hpp"
namespace SWE::BIOFIZZ::PHOTOSYNTHESIS_R01 {
namespace M=MATH_PHOTOSYNTHESIS_R01;namespace S=SOUND_R01;namespace F=S::M::F;
using U=M::U;using W=M::W;
enum class Kind:U {sun=0ULL,plant=1ULL,building=2ULL};
struct Entity {U source{};Kind kind{};M::Point position{};};
struct Request {Entity entity{};M::Point sun{},listener{};M::Input photo{};U index{},note{},gain{};};
struct Witness {
 Request source{};M::Perspective solar{},audience{};M::Witness photo{};
 F::Witness oscillator{};S::Voice voice{};W reference_residual{},shadow_residual{},gain_residual{};M::Fraction exact_gain{};U effective_gain{};bool photo_available{};
};
// Sonification is an explicit creative mapping, never an acoustic observation.
// Each entity retains its own source, position, light/listener perspectives.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(!in.entity.source||U(in.entity.kind)>2ULL||in.note>3ULL||in.gain>1000ULL)return false;
 Witness w{};w.source=in;
 if(!M::perspective(in.entity.position,in.sun,w.solar)||
 !M::perspective(in.entity.position,in.listener,w.audience))return false;
 w.exact_gain={in.gain,1000ULL};
 if(in.entity.kind==Kind::plant){
  const auto a=in.entity.position,b=in.photo.plant,c=in.sun,d=in.photo.sun;
  if(a.x!=b.x||a.y!=b.y||a.z!=b.z||c.x!=d.x||c.y!=d.y||c.z!=d.z||
   !M::evaluate(in.photo,w.photo))return false;
  w.photo_available=true;
  w.exact_gain={in.gain*w.photo.available_light.n,1000ULL*w.photo.available_light.d};
 }
 const U gain=M::round_permille(w.exact_gain,w.gain_residual);w.effective_gain=gain;
 constexpr W tones[4]={110LL,220LL,440LL,880LL};
 const W hz=tones[in.note];
 const U phase=((in.index%F::RATE)*8ULL*U(hz))%F::TURN;
 if(!F::step({in.index,phase},{hz,0LL,0ULL},w.oscillator))return false;
 W pcm=0LL,shadow=0LL;
 if(!S::round_pcm(w.oscillator.reference.pcm*W(gain),1000LL,pcm,w.reference_residual)||
 !S::round_pcm(w.oscillator.shadow.pcm*W(gain),1000LL,shadow,w.shadow_residual))return false;
 // Bounded signed projection /16, truncation toward zero. This is not HRTF.
 w.voice={in.entity.source,in.index,F::RATE,pcm,shadow,w.audience.delta.x/16LL,w.audience.delta.y/16LL,0ULL};
 out=w;return true;
}
inline constexpr bool PLANT_HEARING_PROVEN=false,PHYSICAL_AUDIO=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
