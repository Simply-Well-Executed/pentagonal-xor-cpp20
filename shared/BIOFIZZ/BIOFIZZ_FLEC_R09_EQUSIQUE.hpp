/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_TASTE.hpp"
// Additive EQUSIQUE timing target and three independent SOUNDSTAR bonds.
// No P/Q, no analog acquisition, interpolation, pitch shift or acoustic certification.
namespace GLONASS::BIOFIZZ::FLEC_R09::EQUSIQUE {
namespace T=FLEC_R09::TASTE;namespace S=T::S;namespace B=T::B;
using B::U;using B::L;using T::STYLE;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,ACOUSTIC_QUALIFIED=false;
inline constexpr unsigned COUNT=3,KILLOHM=S::APEX_OHM;
inline constexpr U BILLION=1000000000ULL,TURN=360*BILLION;
inline constexpr U DELAY_NS[COUNT]={12692000,19240900,52333700};
inline constexpr unsigned LEGACY_SAMPLES[COUNT]={1090,999,4092};
// Literal decimal precision is preserved, not normalized or inferred from audio.
enum class MARK:unsigned {M357_45,M56_745,M183_645};
struct DECIMAL {U digits{};unsigned places{};};
constexpr bool marker(MARK id,DECIMAL& out) noexcept {
 switch(id){
 case MARK::M357_45:out={35745,2};return true;
 case MARK::M56_745:out={56745,3};return true;
 case MARK::M183_645:out={183645,3};return true;
 default:return false;
 }
}
constexpr bool decimal_phase(DECIMAL d,U& out) noexcept {
 if(d.places!=2&&d.places!=3)return false;
 const U scale=d.places==2?100:1000;
 // Interpret user's examples as final two printed digits 45; nonzero integer part.
 if(d.digits<scale||d.digits>=360*scale||d.digits%100!=45)return false;
 out=d.digits*(BILLION/scale);return true;
}
struct HEAD {STYLE style{};U identity{};MARK mark{};S::PROFILE soundstar{};unsigned observed{};};
struct FUSION {U kilohm_identity{};unsigned resistance_ohm=KILLOHM;HEAD head[COUNT]{};};
constexpr bool ready(const FUSION& f) noexcept {
 if(!f.kilohm_identity||f.resistance_ohm!=KILLOHM)return false;
 unsigned marks=0;
 for(unsigned i=0;i<COUNT;++i){
  const auto& h=f.head[i];DECIMAL d{};U v=0;
  if(unsigned(h.style)!=i||!h.identity||h.identity==f.kilohm_identity||
     h.soundstar.resistance_ohm!=f.resistance_ohm||!S::ready(h.soundstar,h.observed)||
     !marker(h.mark,d)||!decimal_phase(d,v))return false;
  const unsigned bit=1u<<unsigned(h.mark);if(marks&bit)return false;marks|=bit;
  for(unsigned j=0;j<i;++j)if(h.identity==f.head[j].identity)return false;
 }
 return marks==7;
}
// Exact rational sample delay, denominator 1e9. Nearest integer ties to odd;
// fractional remainder is NOT silently discarded or represented as rendered audio.
struct CLOCK {U target_ns{},floor_samples{},fraction{},nearest_samples{},original{},scheduled_floor{},scheduled_nearest{};unsigned rate{};};
constexpr bool clock(STYLE style,unsigned rate,U original,CLOCK& out) noexcept {
 if(unsigned(style)>=COUNT||(rate!=44100&&rate!=48000&&rate!=96000))return false;
 const U ns=DELAY_NS[unsigned(style)],product=ns*rate;
 const U whole=product/BILLION,rem=product%BILLION;
 const U nearest=whole+U(rem>BILLION/2||(rem==BILLION/2&&!(whole&1)));
 if(original>~U(0)-nearest)return false;
 out={ns,whole,rem,nearest,original,original+whole,original+nearest,rate};return true;
}
// Positive phase lag in nanodegrees, exact for the admitted integer Hz domain.
// Separate target and necessary modular phase difference; neither is applied to PCM.
struct PHASE {U natural{},target{},additional{};};
constexpr bool phase(STYLE style,MARK mark,unsigned hz,PHASE& out) noexcept {
 DECIMAL d{};U target=0;
 if(unsigned(style)>=COUNT||!hz||hz>20000||!marker(mark,d)||!decimal_phase(d,target))return false;
 const U natural=(U(hz)*DELAY_NS[unsigned(style)]*360)%TURN;
 out={natural,target,(target+TURN-natural)%TURN};return true;
}
struct WITNESS {U head_identity{},kilohm_identity{};STYLE style{};MARK mark{};CLOCK timing{};PHASE lag{};T::WITNESS pcm{};};
constexpr bool bond(const FUSION& f,STYLE style,unsigned rate,unsigned hz,U original,L sample,WITNESS& out) noexcept {
 if(!ready(f)||unsigned(style)>=COUNT||!hz||U(hz)*2>=rate)return false;
 const auto& h=f.head[unsigned(style)];
 WITNESS w{};
 if(!clock(style,rate,original,w.timing)||!phase(style,h.mark,hz,w.lag)||
    !T::compare_sample(h.soundstar,h.observed,sample,w.pcm))return false;
 w.head_identity=h.identity;w.kilohm_identity=f.kilohm_identity;w.style=style;w.mark=h.mark;
 out=w;return true;
}
// Provisional example binding follows user's first listed head order:
// JUICE999, EPIC4092, FRANCHESICA. Caller must explicitly supply a permutation.
constexpr FUSION fixture_fusion() noexcept {
 FUSION f{};f.kilohm_identity=100;
 f.head[0]={STYLE::FRANCHESICA,101,MARK::M183_645,{},S::ALL};
 f.head[1]={STYLE::JUICE999,102,MARK::M357_45,{},S::ALL};
 f.head[2]={STYLE::EPIC4092,103,MARK::M56_745,{},S::ALL};
 return f;
}
constexpr bool fixture() noexcept {
 const auto f=fixture_fusion();WITNESS w{};
 if(!bond(f,STYLE::FRANCHESICA,96000,880,48000,19616,w)||
 w.timing.floor_samples!=1218||w.timing.fraction!=432000000||w.timing.nearest_samples!=1218||
 w.lag.natural!=60825600000ULL||w.lag.target!=183645000000ULL||w.lag.additional!=122819400000ULL||
 w.pcm.code!=617||w.pcm.residual!=32||w.pcm.reconstructed!=19616)return false;
 if(!bond(f,STYLE::JUICE999,96000,880,0,-19616,w)||w.timing.floor_samples!=1847||
 w.timing.fraction!=126400000||w.lag.natural!=335517120000ULL||w.lag.additional!=21932880000ULL)return false;
 if(!bond(f,STYLE::EPIC4092,96000,880,0,19616,w)||w.timing.floor_samples!=5024||
 w.timing.fraction!=35200000||w.lag.natural!=19316160000ULL||w.lag.additional!=37428840000ULL)return false;
 auto bad=f;bad.head[1].observed=15;return !ready(bad)&&!bond(f,STYLE::EPIC4092,96000,880,~U(0),0,w);
}
static_assert(20000ULL*52333700ULL*360ULL<(U(1)<<63));
static_assert(sizeof(FUSION)<4096&&sizeof(WITNESS)<4096&&fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::EQUSIQUE
