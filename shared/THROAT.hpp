/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR.hpp"
#include "NETWORK_PRIME.hpp"

namespace swe::biology::throat {
namespace G=swe::geometry::booleanstar;
namespace N=SWE::NETWORK_PRIME;
enum class BREATH : unsigned char { INHALE, EXHALE };
struct FLOW { BREATH direction{}; bool present{}; };
// Direction reversal is a symbolic operation, not a physiological command.
// Invalid or absent input stays absent instead of becoming a valid breath.
constexpr FLOW REVERSE(FLOW f) noexcept {
 if(!f.present)return {};
 switch(f.direction){
 case BREATH::INHALE:return {BREATH::EXHALE,true};
 case BREATH::EXHALE:return {BREATH::INHALE,true};
 default:return {};
 }
}
struct TONGUE { int longitudinal{},lateral{},elevation{}; };
struct BIASED { TONGUE value{};bool present{}; };
// Bound the synthetic coordinates before negation to avoid signed overflow.
// Units are abstract coordinate ticks, not millimetres or measured anatomy.
constexpr bool bounded(int n) noexcept {return n>=-1000000&&n<=1000000;}
constexpr BIASED BIAS(TONGUE t) noexcept {
 if(!bounded(t.longitudinal)||!bounded(t.lateral)||!bounded(t.elevation))return {};
 return {{-t.longitudinal,-t.lateral,t.elevation},true};
}
constexpr bool same(TONGUE a,TONGUE b) noexcept {
 return a.longitudinal==b.longitudinal&&a.lateral==b.lateral&&a.elevation==b.elevation;
}
struct VOICE {
 G::GEOMETRY phase{};
 unsigned frequency_hz{},amplitude{};
 bool frequency_present{},amplitude_present{};
};
constexpr VOICE NEXT(VOICE v) noexcept {v.phase=v.phase.unfold();return v;}
constexpr VOICE PREVIOUS(VOICE v) noexcept {v.phase=v.phase.fold();return v;}
// Coordinate endpoints use the existing NETWORK PRIME implementation.
// RAW is level zero; positive levels complement both bits. These are not
// anatomical dimensions, measured acoustic quantities, or execution counts.
struct ENDPOINT {unsigned level{},coordinate{};bool present{};};
constexpr ENDPOINT VISTA(VOICE v,unsigned level) noexcept {
 return {level,N::VISTA::POWER(v.phase.state(),level),true};
}
// Geometric TONGUE at the NETWORK PRIME origin: emits discrete symbols,
// not acoustic waves. Each symbol preserves its source coordinate and level.
// The four-symbol alphabet is explicit; no Unicode or language is inferred.
enum class SYMBOL : unsigned char { ZERO_ZERO=0,ZERO_ONE=1,ONE_ZERO=2,ONE_ONE=3 };
struct SYMBOL_RECORD {unsigned raw{},level{};SYMBOL symbol{};bool present{};};
constexpr SYMBOL_RECORD SYMBOL_TONGUE(unsigned coordinate,unsigned level) noexcept {
 if(coordinate>=4u)return {};
 const G::GEOMETRY origin{bool(coordinate&2u),bool(coordinate&1u)};
 const auto geometry=G::vista_endpoint(origin,level);
 const unsigned endpoint=N::VISTA::POWER(coordinate,level);
 if(geometry.state()!=endpoint)return {};
 return {coordinate,level,static_cast<SYMBOL>(geometry.state()),true};
}
constexpr bool SYMBOL_ROUNDTRIP(SYMBOL_RECORD r) noexcept {
 if(!r.present||r.raw>=4u||static_cast<unsigned>(r.symbol)>=4u)return false;
 return N::VISTA::POWER(static_cast<unsigned>(r.symbol),r.level)==r.raw;
}
static_assert(SYMBOL_ROUNDTRIP(SYMBOL_TONGUE(2,23)));
static_assert(!SYMBOL_TONGUE(4,0).present);
enum class OBSERVATION : unsigned char {
 RAW,APERTURE,COORDINATION,PHASE,FREQUENCY,AMPLITUDE,RESONANCE,ARTICULATION,SEQUENCE,COMPLETE
};
enum class STATUS : unsigned char {HOLD,READY,INVALID};
struct EVIDENCE {unsigned present_mask{};};
// Each bit denotes availability of a separately supplied observation.
// This is completeness bookkeeping, not validation of its truth or origin.
constexpr STATUS REVIEW(EVIDENCE e,OBSERVATION level) noexcept {
 unsigned n=static_cast<unsigned>(level);
 if(n>9u||(e.present_mask&~511u))return STATUS::INVALID;
 unsigned required=n==9u?511u:(1u<<(n+1u))-1u;
 return (e.present_mask&required)==required?STATUS::READY:STATUS::HOLD;
}
// Text intent, acoustic measurements, and listener report are separate.
// A listener's report cannot authenticate a waveform or infer surveillance.
struct SPEECH_RECORD {
 bool raw_present{},waveform_present{},listener_report_present{},independent_comparison{};
};
constexpr bool acoustic_comparison_ready(SPEECH_RECORD r) noexcept {
 return r.raw_present&&r.waveform_present&&r.listener_report_present&&r.independent_comparison;
}
static_assert(REVERSE(REVERSE({BREATH::EXHALE,true})).direction==BREATH::EXHALE);
static_assert(!REVERSE({static_cast<BREATH>(255),true}).present);
static_assert(same(BIAS(BIAS({1,2,3}).value).value,{1,2,3}));
static_assert(!BIAS({-1000001,0,0}).present);
static_assert(VISTA({{true,false}},0).coordinate==2);
static_assert(VISTA({{true,false}},23).coordinate==1);
static_assert(REVIEW({511},OBSERVATION::COMPLETE)==STATUS::READY);
static_assert(!acoustic_comparison_ready({true,false,true,false}));
}

namespace swe::humanist {
enum class PHASE : unsigned char {OBSERVE,ATTEMPT,RESPOND,ADAPT,REPEAT,REST};
enum class CHOICE : unsigned char {UNSPECIFIED,YES,NO};
struct PRACTUM {
 PHASE phase{};
 CHOICE choice{};
 bool accessible{},comfortable{};
 constexpr bool PARTICIPATE() const noexcept {
  return static_cast<unsigned>(phase)<=5u&&phase!=PHASE::REST&&
   choice==CHOICE::YES&&accessible&&comfortable;
 }
};
// REST and refusal are legitimate outcomes. No transition grants consent.
// LOVE is a named design principle of care, not a measurement of emotion.
constexpr PRACTUM NEXT(PRACTUM p) noexcept {
 if(!p.PARTICIPATE())return p;
 p.phase=static_cast<PHASE>(static_cast<unsigned>(p.phase)+1u);
 p.choice=CHOICE::UNSPECIFIED;
 return p;
}
static_assert(!PRACTUM{}.PARTICIPATE());
static_assert(!PRACTUM{PHASE::REST,CHOICE::YES,true,true}.PARTICIPATE());
static_assert(NEXT({PHASE::OBSERVE,CHOICE::YES,true,true}).choice==CHOICE::UNSPECIFIED);
}
