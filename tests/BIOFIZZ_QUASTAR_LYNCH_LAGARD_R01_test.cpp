/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_LYNCH_LAGARD_R01.hpp"
namespace {
namespace R=SWE::BIOFIZZ::QUASTAR_LYNCH_LAGARD_R01;
using W=R::W;using U=R::U;
constexpr bool controls() noexcept {
 R::Pair p{};R::B::Decibelles d{};
 if(!R::B::volumetric(1000LL,800LL,{1LL,1ULL,1ULL},{1LL,2ULL,2ULL},1ULL,2ULL,d)||
    !R::pair(d,p)||p.lynch.n!=800LL||p.lynch.d!=1000LL||
    p.lagard.n!=1000LL||p.lagard.d!=800LL||
    p.jigs[0].c!=7LL||p.jigs[1].c!=14LL||p.jigs[2].a!=24LL)return false;
 if(R::pair({0LL,1LL,10LL,true},p)||p.lagard.n!=1000LL)return false;
 R::ObjectInput in{2ULL,10ULL,11ULL,12ULL,
  {1000LL,21ULL},{800LL,22ULL},{50LL,23ULL},{100LL,24ULL},{50LL,25ULL}};
 R::ObjectWitness w{};
 if(!R::object(in,w)||!w.balances||w.beam_deficit_uj!=200LL||
    w.heat_fraction.n!=100LL||w.lagard.n!=1000LL||w.lagard.d!=800LL||
    w.optical_depth_argument.scale!=R::Scale::natural_optical_depth)return false;
 in.heat_export.microjoules=101LL;
 if(!R::object(in,w)||w.balances||w.unaccounted_uj!=-1LL)return false;
 in.transmitted.microjoules=0LL;
 if(!R::object(in,w)||w.lagard.domain!=R::Domain::zero_transmission||
    w.lagard.d!=0LL||w.unaccounted_uj!=799LL)return false;
 in.transmitted.microjoules=1001LL;
 if(R::object(in,w)||w.unaccounted_uj!=799LL)return false;
 in.transmitted.microjoules=800LL;in.heat_export.source=in.incident.source;
 return !R::object(in,w)&&w.unaccounted_uj==799LL;
}
static_assert(controls());
namespace A=R::A;namespace T=A::B;namespace X=A::X;namespace J=R::J;namespace B=R::B;
constexpr X::RECORD stamp(U datum,U sec) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,0ULL},true};
}
constexpr T::Input input(U cycle,W opening,W closing) noexcept {
 T::Input i{};i.cycle=cycle;i.opening_mk=opening;i.closing_mk=closing;
 i.begin=stamp(cycle,cycle-1ULL);i.end=stamp(cycle+1ULL,cycle);
 i.config={10ULL,11ULL,9ULL,3ULL};i.epoch={i.begin.basis,{2026ULL,12U,30U},12ULL,13ULL};
 return i;
}
constexpr A::Trace trace(W p,W q,W dt,U source) noexcept {
 A::Trace t{};t.source=source;t.count=2ULL;
 t.segments[0]={p,dt,source+1ULL};t.segments[1]={q,1000LL-dt,source+2ULL};return t;
}

bool combined() noexcept {
 A::Journal j{};
 if(!A::append(j,input(1ULL,293150LL,294150LL),trace(500000LL,800000LL,400LL,20ULL))||
    !A::append(j,input(2ULL,294150LL,293150LL),trace(1300000LL,800000LL,600LL,30ULL)))return false;
 R::E::Request r{};
 r.bridge.route=B::Route::quastar_aligator;r.bridge.before_slot=0ULL;r.bridge.after_slot=1ULL;
 r.bridge.before={1ULL,51ULL,{48LL,1LL},500000LL};r.bridge.after={2ULL,52ULL,{96LL,1LL},1300000LL};
 r.bridge.fae={60ULL,6ULL,13ULL};r.bridge.before_volume={1000LL,61ULL,1ULL};
 r.bridge.after_volume={1000LL,62ULL,2ULL};r.bridge.volts={true,135000LL,70ULL,2ULL};
 r.frequency={{600054LL,10000LL},80ULL,2ULL};
 r.candidates[0]={J::Jig::fast,81ULL,90ULL,{{600054LL,10000LL},84ULL,2ULL}};
 r.candidates[1]={J::Jig::slow,82ULL,90ULL,{{300027LL,5000LL},85ULL,2ULL}};
 r.candidates[2]={J::Jig::standard,83ULL,90ULL,{{600054LL,10000LL},86ULL,2ULL}};

 R::P::Window w{};w.source=900ULL;w.cycle=2ULL;w.count=10ULL;
 for(U i=0ULL;i<w.count;++i){
  auto at=stamp(1000ULL+i,1ULL);
  at.elapsed.femtoseconds=i*1000000000000ULL;
  w.samples[i]={i+1ULL,1100ULL+i,at,
    static_cast<R::P::Pole>((4ULL-i%4ULL)%4ULL+1ULL),R::P::Fault::none_reported,1200ULL+i};
 }
 R::ObjectInput o{2ULL,10ULL,11ULL,12ULL,
   {1000LL,21ULL},{800LL,22ULL},{50LL,23ULL},{100LL,24ULL},{50LL,25ULL}};
 R::Integrated result{};
 if(!R::bind(j,r,w,o,result)||!result.chronology.whipping_latched||
    result.chronology.disposition!=R::P::Disposition::hold||
    !result.radiation.balances||result.quastar.wattage_display.whole!=8203LL||
    result.comparison.lynch.n!=result.comparison.lagard.d)return false;
 o.cycle=1ULL;
 return !R::bind(j,r,w,o,result)&&result.chronology.whipping_latched&&result.radiation.source.cycle==2ULL;
}
}
int main(){
 if(!R::RELEASE_HOLD||R::TRIANGULATION_DEFINED||R::LOG_NUMERIC_QUALIFIED||
    R::PHYSICAL_ATTENUATION_QUALIFIED||R::HEAT_CALIBRATED||
    R::NATIVE_QUALIFIED||R::INDEPENDENT_PENCE)return 30;
 if(!controls()||!combined())return 1;
 for(W n=1LL;n<=64LL;++n)for(W d=1LL;d<=64LL;++d){
  R::Pair p{};
  if(!R::pair({n,d,10LL,true},p)||p.lynch.n!=p.lagard.d||
     p.lynch.d!=p.lagard.n)return 2;
 }
 for(W e=1LL;e<=16LL;++e)for(W t=0LL;t<=e;++t)
 for(W q=0LL;q<=e-t;++q){
  R::ObjectInput in{1ULL,2ULL,3ULL,4ULL,{e,5ULL},{t,6ULL},
    {0LL,7ULL},{q,8ULL},{e-t-q,9ULL}};
  R::ObjectWitness w{};
  if(!R::object(in,w)||!w.balances||w.beam_deficit_uj!=e-t||
     w.heat_fraction.n!=q||w.transmission.n!=t)return 3;
 }
 return 0;
}
