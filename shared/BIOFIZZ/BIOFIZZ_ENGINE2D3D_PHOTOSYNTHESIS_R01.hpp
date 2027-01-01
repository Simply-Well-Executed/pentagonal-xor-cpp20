/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PHOTOSYNTHESIS_R01.hpp"
#include "BIOFIZZ_ENGINE2D3D_SUNLIGHT_R01.hpp"
namespace GLONASS::BIOFIZZ::ENGINE2D3D_PHOTOSYNTHESIS_R01 {
namespace P=::SWE::BIOFIZZ::PHOTOSYNTHESIS_R01;
namespace E=ENGINE2D3D_SUNLIGHT_R01;namespace M=P::M;namespace S=P::S;
using U=M::U;using W=M::W;
inline constexpr U MAX_ENTITIES=39ULL;
struct Request {
 E::Request garden{};M::Point listener{};
 M::Resources resources[6]{};M::Normal normal[6]{
 M::Normal::pos_z,M::Normal::pos_z,M::Normal::pos_z,
 M::Normal::pos_z,M::Normal::pos_z,M::Normal::pos_z};
 U step_seconds{},sample_index{},lanes{10ULL};bool sonification{};
};
struct Witness {
 Request source{};E::Witness garden{};U count{};
 P::Witness entity[MAX_ENTITIES]{};S::Frame frame{};S::Output mix{};
};
// Sun, six actual LIGAR plants and each supplied building have independent
// geometric perspectives; only plants get the biological resource proxy.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(!M::R::valid(in.listener)||in.step_seconds>30ULL||!in.lanes||in.lanes>16ULL)return false;
 Witness w{};w.source=in;
 if(!E::evaluate(in.garden,w.garden))return false;
 w.count=7ULL+in.garden.building_count;
 w.frame.index=in.sample_index;w.frame.rate=P::F::RATE;
 w.frame.count=w.count;w.frame.lanes=in.lanes;
 if(in.sonification&&!S::M::low_mask(w.count,w.frame.enabled[0]))return false;
 for(U i=0ULL;i<w.count;++i){
  P::Request r{};r.sun=in.garden.sun;r.listener=in.listener;r.index=in.sample_index;
  r.note=i%4ULL;r.gain=1000ULL;
  if(!i){r.entity={in.garden.sun_source,P::Kind::sun,in.garden.sun};r.gain=250ULL;}
  else if(i<=6ULL){
   const U j=i-1ULL;const auto& a=w.garden.light[j];
   r.entity={a.source.plant_source,P::Kind::plant,a.source.target};
   r.photo={a.source.target,in.garden.sun,in.normal[j],a.visible,a.rays_cast,
    in.resources[j],in.step_seconds};
  }else{
   const auto& b=in.garden.buildings[i-7ULL];
   r.entity={b.source,P::Kind::building,{(b.box.low.x+b.box.high.x)/2LL,
    (b.box.low.y+b.box.high.y)/2LL,(b.box.low.z+b.box.high.z)/2LL}};
   r.gain=125ULL;
  }
  if(!P::evaluate(r,w.entity[i]))return false;
  w.frame.voices[i]=w.entity[i].voice;
 }
 if(!S::mix(w.frame,w.mix))return false;
 out=w;return true;
}
inline constexpr bool GROWTH_MUTATED=false,PHYSICAL_AUDIO=false,
 NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
