/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_QUASTAR_WATTAGE_PROJECTION_R02.hpp"
#include "BIOFIZZ_QUASTAR_PHASE_LOOPBACK_R01.hpp"
namespace SWE::BIOFIZZ::QUASTAR_LYNCH_LAGARD_R01 {
namespace E=QUASTAR_WATTAGE_PROJECTION_R02;
namespace J=E::J;namespace B=E::B;namespace A=B::A;
namespace P=QUASTAR_PHASE_LOOPBACK_R01;
using W=E::W;using U=E::U;
static_assert(sizeof(W)==8&&sizeof(U)==8);
inline constexpr W MAX_PRODUCT=1000000000000000000LL;
enum class Scale:U { decimal_decibelles=1ULL,tri_jig_symbolic=2ULL,natural_optical_depth=3ULL };
enum class Domain:U { finite=1ULL,zero_transmission=2ULL };
// Exact log arguments. Symbolic J is both coefficient and base; no value
// or logarithm algorithm is asserted. No evaluated dB for tri_jig_symbolic.
struct Log {W n{},d{};Scale scale{};Domain domain{};};
struct Pair {B::Decibelles original{};Log lynch{},lagard{};J::Profile jigs[3]{};};
constexpr bool pair(const B::Decibelles& x,Pair& out) noexcept {
 if(!x.available||x.log10_multiplier!=10LL||x.n<1LL||x.n>MAX_PRODUCT||
    x.d<1LL||x.d>MAX_PRODUCT)return false;
 Pair p{};p.original=x;
 p.lynch={x.n,x.d,Scale::decimal_decibelles,Domain::finite};
 p.lagard={x.d,x.n,Scale::tri_jig_symbolic,Domain::finite};
 for(U i=0ULL;i<3ULL;++i)p.jigs[i]=J::profiles[i];
 out=p;return true;
}
// Object-only, common declared interval and radiation band. Measured
// outgoing energy accounts for all transmitted/reflected/scattered energy
// only under the supplied measurement protocol. No atmosphere subtraction.
struct Energy {W microjoules{};U source{};};
struct ObjectInput {
 U cycle{},object{},protocol{},band{};
 Energy incident{},transmitted{},other_outgoing{},heat_export{},stored_increase{};
};
struct ObjectWitness {
 ObjectInput source{};W beam_deficit_uj{},unaccounted_uj{};
 J::Ratio transmission{},heat_fraction{};
 Log optical_depth_argument{},lagard{};
 bool balances{};
};
constexpr bool valid(Energy e) noexcept {
 return e.source&&e.microjoules>=0LL&&e.microjoules<=A::MAX_UJ;
}
constexpr bool object(const ObjectInput& in,ObjectWitness& out) noexcept {
 if(!in.cycle||!in.object||!in.protocol||!in.band||!valid(in.incident)||
    !in.incident.microjoules)return false;
 const Energy terms[5]={in.incident,in.transmitted,in.other_outgoing,in.heat_export,in.stored_increase};
 for(U i=0ULL;i<5ULL;++i){
  if(!valid(terms[i]))return false;
  for(U k=0ULL;k<i;++k)if(terms[i].source==terms[k].source)return false;
 }
 const W ei=in.incident.microjoules,et=in.transmitted.microjoules;
 if(et>ei)return false; // passive single-input beam model only
 ObjectWitness r{};r.source=in;r.beam_deficit_uj=ei-et;
 // All terms <=1e12; signed residual within [-4e12,1e12].
 r.unaccounted_uj=ei-et-in.other_outgoing.microjoules-
  in.heat_export.microjoules-in.stored_increase.microjoules;
 r.balances=r.unaccounted_uj==0LL;
 r.transmission={et,ei};r.heat_fraction={in.heat_export.microjoules,ei};
 // Natural-log optical depth uses the same reciprocal argument but a
 // separate convention; it is not a decimal-decibelles evaluation.
 const auto domain=et?Domain::finite:Domain::zero_transmission;
 r.optical_depth_argument={ei,et,Scale::natural_optical_depth,domain};
 r.lagard={ei,et,Scale::tri_jig_symbolic,domain};
 out=r;return true;
}
struct Integrated {
 E::Witness quastar{};P::Report chronology{};Pair comparison{};ObjectWitness radiation{};
};
constexpr bool bind(const A::Journal& journal,const E::Request& in,const P::Window& phase,
 const ObjectInput& material,Integrated& out) noexcept {
 Integrated r{};
 if(material.cycle!=in.frequency.cycle||
    !E::evaluate(journal,in,r.quastar)||
    !P::evaluate(journal,in.bridge.after_slot,phase,r.chronology)||
    !pair(r.quastar.decibelles.decibelles,r.comparison)||
    !object(material,r.radiation))return false;
 // Diagnostic assembly, never permission to operate. STOP/HOLD and
 // unbalanced energy remain in the witness, not silently discarded.
 out=r;return true;
}
inline constexpr bool TRIANGULATION_DEFINED=false,LOG_NUMERIC_QUALIFIED=false,
 PHYSICAL_ATTENUATION_QUALIFIED=false,HEAT_CALIBRATED=false,NATIVE_QUALIFIED=false,
 INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
