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
#include "../shared/BIOFIZZ/BIOFIZZ_BINOMIALPHASINGQUASTAR_PLANQUE_BRIDGE_R02.hpp"
namespace {
namespace R=SWE::BIOFIZZ::BINOMIALPHASINGQUASTAR_PLANQUE_BRIDGE_R02;
namespace A=R::A;namespace B=A::B;namespace X=A::X;
using W=R::W;using U=R::U;
constexpr X::RECORD stamp(U datum,U sec) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,0ULL},true};
}
constexpr B::Input input(U cycle,W opening,W closing) noexcept {
 B::Input i{};i.cycle=cycle;i.opening_mk=opening;i.closing_mk=closing;
 i.begin=stamp(cycle,cycle-1ULL);i.end=stamp(cycle+1ULL,cycle);
 i.config={10ULL,11ULL,9ULL,3ULL};i.epoch={i.begin.basis,{2026ULL,12U,30U},12ULL,13ULL};
 return i;
}
constexpr A::Trace trace(W p,W q,W dt,U source) noexcept {
 A::Trace t{};t.source=source;t.count=2ULL;
 t.segments[0]={p,dt,source+1ULL};t.segments[1]={q,1000LL-dt,source+2ULL};return t;
}
constexpr bool check(W n,W d) noexcept {
 R::Denomination v{};R::P::Planqs back{};
 return R::denominate({n,d},v)&&v.planque_count.n==n&&v.planque_count.d==48LL*d&&
 R::recover(v,back)&&back.n==n&&back.d==d;
}
constexpr bool controls() noexcept {
 if(!check(48LL,1LL)||!check(0LL,1LL)||!check(R::P::LIMIT,R::P::LIMIT))return false;
 R::Denomination d{};
 if(!R::denominate({48LL,1LL},d)||d.planque_count.n!=d.planque_count.d||
    R::denominate({1LL,0LL},d)||d.planqs.n!=48LL)return false;
 R::P::Planqs back{48LL,1LL};d.planque_count.d=49LL;
 if(R::recover(d,back)||back.n!=48LL||back.d!=1LL)return false;
 A::Journal j{};
 if(!A::append(j,input(1ULL,293150LL,294150LL),trace(500000LL,800000LL,400LL,20ULL))||
    !A::append(j,input(2ULL,294150LL,293150LL),trace(1300000LL,800000LL,600LL,30ULL)))return false;
 R::Request r{};r.route=R::Route::quastar_aligator;r.before_slot=0ULL;r.after_slot=1ULL;
 r.before={1ULL,51ULL,{48LL,1LL},500000LL};r.after={2ULL,52ULL,{96LL,1LL},1300000LL};
 r.fae={60ULL,6ULL,13ULL};r.before_volume={1000LL,61ULL,1ULL};r.after_volume={1000LL,62ULL,2ULL};
 R::Witness w{};
 if(!R::evaluate(j,r,w)||w.projection!=R::Projection::volumetric_decibelles||
    !w.decibelles.available||w.decibelles.n!=1100000000000LL||
    w.decibelles.d!=680000000000LL||w.decibelles.log10_multiplier!=10LL||
    w.historical_planque.nanometres.n!=1000ULL||w.historical_planque.nanometres.d!=3ULL||
    w.after.planque_count.n!=96LL||w.after.planque_count.d!=48LL||
    w.voltage_ratio.d!=0LL)return false;
 auto bad=r;bad.after_volume.cubic_mm=0LL;
 if(R::evaluate(j,bad,w)||w.decibelles.n!=1100000000000LL)return false;
 bad=r;bad.fae.z=0ULL;if(R::evaluate(j,bad,w))return false;
 bad=r;bad.after_volume.cycle=1ULL;if(R::evaluate(j,bad,w))return false;
 bad=r;bad.route=R::Route::faecalculator_aligator;
 if(R::evaluate(j,bad,w))return false;
 r.route=R::Route::faecalculator_aligator;r.volts={true,-135000LL,70ULL,2ULL};
 if(!R::evaluate(j,r,w)||w.projection!=R::Projection::voltohms||
    w.decibelles.available||w.voltage_ratio.n!=-135000LL||w.voltage_ratio.d!=1000LL)return false;
 r.volts.cycle=1ULL;
 if(R::evaluate(j,r,w)||w.voltage_ratio.n!=-135000LL)return false;
 R::Decibelles l{};
 if(R::volumetric(0LL,1LL,{1LL,1ULL,1ULL},{1LL,2ULL,2ULL},1ULL,2ULL,l))return false;
 return R::volumetric(A::MAX_UJ,A::MAX_UJ,
  {R::MAX_VOLUME_MM3,1ULL,1ULL},{R::MAX_VOLUME_MM3,2ULL,2ULL},1ULL,2ULL,l)&&
  l.n==1000000000000000000LL&&l.d==l.n;
}
static_assert(controls());
}
int main(){
 if(!R::RELEASE_HOLD||R::NATIVE_QUALIFIED||R::PHYSICAL_QUALIFIED||
 R::LOG_NUMERIC_QUALIFIED||R::DURABLE_QUALIFIED||R::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 for(W n=0LL;n<=1000LL;++n)for(W d=1LL;d<=48LL;++d)if(!check(n,d))return 2;
 return 0;
}
