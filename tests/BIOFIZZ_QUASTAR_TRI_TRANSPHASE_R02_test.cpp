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
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TRI_TRANSPHASE_R02.hpp"
namespace {
namespace T=SWE::BIOFIZZ::QUASTAR_TRI_TRANSPHASE_R02;
using U=T::U;using W=T::W;
constexpr bool geometry() noexcept {
 T::Tri g{};
 return T::original(g)&&g.area==384LL&&g.sin_theta.n==32LL&&g.cos_theta.n==24LL&&
  g.tan_theta.d==24LL&&!g.profiles[0].side_admissible&&g.profiles[1].side_admissible&&
  g.profiles[1].cosine_between_ab.n==2428LL&&g.profiles[1].cosine_between_ab.d==2560LL&&
  g.profiles[2].cosine_between_ab.n==0LL;
}
static_assert(geometry());
constexpr bool energy() noexcept {
 T::R::ObjectInput in{2ULL,10ULL,11ULL,12ULL,{1000LL,21ULL},{800LL,22ULL},
  {50LL,23ULL},{100LL,24ULL},{50LL,25ULL}};
 T::HeatView h{};
 if(!T::heat(in,h)||h.transferred_macro_uj!=800LL||h.transmitted_exhaust_uj!=100LL||
    h.absorbed_or_retained_candidate_uj!=50LL||h.unaccounted_uj)return false;
 in.stored_increase.microjoules=51LL;
 if(!T::heat(in,h)||h.unaccounted_uj!=-1LL||h.absorbed_or_retained_candidate_uj!=50LL)return false;
 in.transmitted.microjoules=1001LL;
 return !T::heat(in,h)&&h.unaccounted_uj==-1LL;
}
static_assert(energy());
constexpr bool parity() noexcept {
 T::P::Window w{};w.source=1ULL;w.cycle=2ULL;w.count=5ULL;
 for(U i=0ULL;i<5ULL;++i){w.samples[i].sequence=i+2ULL;w.samples[i].source=100ULL+i;
  w.samples[i].pole=T::P::Pole::north;}
 T::Micro m{};
 if(!T::micro(w,m)||m.crests!=2ULL||m.steps[0].reset!=T::Delta::east||
    m.steps[1].reset!=T::Delta::south||!m.steps[2].crest_loop)return false;
 w.samples[1].pole=T::P::Pole::unknown;
 if(!T::micro(w,m)||m.crests!=1ULL||m.steps[2].crest_loop)return false;
 for(U i=2ULL;i<5ULL;++i)w.samples[i].sequence+=1ULL;
 if(!T::micro(w,m)||m.crests!=0ULL)return false;
 w.samples[4].sequence=w.samples[3].sequence;
 return !T::micro(w,m)&&m.crests==0ULL;
}
static_assert(parity());
namespace R=T::R;namespace A=R::A;namespace Thermal=A::B;namespace X=A::X;namespace J=R::J;namespace B=R::B;
constexpr X::RECORD stamp(U datum,U sec) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,0ULL},true};
}
constexpr Thermal::Input input(U cycle,W opening,W closing) noexcept {
 Thermal::Input i{};i.cycle=cycle;i.opening_mk=opening;i.closing_mk=closing;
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

 T::Assembly result{};
 if(!T::bind(j,r,w,o,result)||!result.prior.chronology.whipping_latched||
    result.prior.chronology.disposition!=R::P::Disposition::hold||
    !result.thermal.source.balances||result.geometry.area!=384LL||
    result.transphase.crests!=4ULL||result.thermal.transmitted_exhaust_uj!=100LL)return false;
 o.cycle=1ULL;
 return !T::bind(j,r,w,o,result)&&result.prior.chronology.whipping_latched&&result.thermal.source.source.cycle==2ULL;
}
}
int main(){
 if(!T::RELEASE_HOLD||T::TRIANGULATION_DEFINED||T::PHYSICAL_MICRO_PHASE_VERIFIED||
 T::HEAT_CALIBRATED||T::NATIVE_QUALIFIED||T::INDEPENDENT_PENCE)return 30;
 return geometry()&&energy()&&parity()&&combined()?0:1;
}
