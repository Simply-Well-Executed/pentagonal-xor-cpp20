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
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_WATTAGE_PROJECTION_R02.hpp"
namespace {
namespace R=SWE::BIOFIZZ::QUASTAR_WATTAGE_PROJECTION_R02;
namespace J=R::J;namespace B=R::B;namespace A=B::A;namespace T=A::B;namespace X=A::X;
using W=R::W;using U=R::U;
constexpr bool check(W n,W d,W whole,W tn,W td) noexcept {
 R::Projection p{};J::Frequency back{};
 return R::project({{n,d},1ULL,1ULL},p)&&R::verify(p)&&
 p.whole==whole&&p.tail*td==tn*p.denominator&&
 R::recover(p,back)&&back.hz.n==n&&back.hz.d==d;
}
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
constexpr bool controls() noexcept {
 if(!check(600054LL,10000LL,8203LL,1LL,8LL)||
    !check(600074LL,10000LL,10156LL,1LL,4LL)||
    !check(60LL,1LL,2929LL,11LL,16LL)||
    !check(59997LL,1000LL,0LL,0LL,1LL)||
    !check(599969LL,10000LL,-97LL,-21LL,32LL))return false;
 R::Projection p{};
 if(!R::project({{J::LIMIT,1LL},1ULL,1ULL},p)||!R::verify(p)||
    !R::project({{0LL,J::LIMIT},1ULL,1ULL},p)||!R::verify(p))return false;
 if(R::project({{1LL,0LL},1ULL,1ULL},p)||p.frequency.original.hz.d!=J::LIMIT)return false;
 p.tail+=1LL;J::Frequency hold{{60LL,1LL},1ULL,1ULL};
 if(R::recover(p,hold)||hold.hz.n!=60LL)return false;
 A::Journal j{};
 if(!A::append(j,input(1ULL,293150LL,294150LL),trace(500000LL,800000LL,400LL,20ULL))||
    !A::append(j,input(2ULL,294150LL,293150LL),trace(1300000LL,800000LL,600LL,30ULL)))return false;
 R::Request r{};
 r.bridge.route=B::Route::quastar_aligator;r.bridge.before_slot=0ULL;r.bridge.after_slot=1ULL;
 r.bridge.before={1ULL,51ULL,{48LL,1LL},500000LL};r.bridge.after={2ULL,52ULL,{96LL,1LL},1300000LL};
 r.bridge.fae={60ULL,6ULL,13ULL};r.bridge.before_volume={1000LL,61ULL,1ULL};
 r.bridge.after_volume={1000LL,62ULL,2ULL};r.bridge.volts={true,135000LL,70ULL,2ULL};
 r.frequency={{600054LL,10000LL},80ULL,2ULL};
 r.candidates[0]={J::Jig::fast,81ULL,90ULL,{{600054LL,10000LL},84ULL,2ULL}};
 r.candidates[1]={J::Jig::slow,82ULL,90ULL,{{300027LL,5000LL},85ULL,2ULL}};
 r.candidates[2]={J::Jig::standard,83ULL,90ULL,{{600054LL,10000LL},86ULL,2ULL}};
 R::Witness w{};
 if(!R::evaluate(j,r,w)||w.wattage_display.whole!=8203LL||!w.jigs.exact_agreement||
   !w.decibelles.decibelles.available||w.voltohms.voltage_ratio.n!=135000LL||
   w.decibelles.after.planque_count.n!=96LL)return false;
 r.candidates[1].recovered.hz.n=300026LL;
 if(R::evaluate(j,r,w)||w.wattage_display.whole!=8203LL)return false;
 r.candidates[1].recovered.hz.n=300027LL;r.bridge.volts={};
 return !R::evaluate(j,r,w)&&w.voltohms.voltage_ratio.n==135000LL;
}
static_assert(controls());
}
int main(){
 if(!R::RELEASE_HOLD||R::SI_POWER_CALIBRATED||R::JIG_INVERSE_IMPLEMENTED||
 R::PIPI_BIDI_EXECUTED||R::NATIVE_QUALIFIED||R::DURABLE_QUALIFIED||R::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 for(W n=599900LL;n<=600100LL;++n){
  R::Projection p{};
  if(!R::project({{n,10000LL},1ULL,1ULL},p)||!R::verify(p))return 2;
  if((p.whole*p.denominator+p.tail)*32LL!=(n-599970LL)*3125LL*p.denominator)return 3;
 }
 return 0;
}
