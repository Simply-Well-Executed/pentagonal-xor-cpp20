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
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_PHASE_LOOPBACK_R01.hpp"
namespace {
namespace R=SWE::BIOFIZZ::QUASTAR_PHASE_LOOPBACK_R01;
namespace Q=R::Q;namespace A=R::A;namespace B=R::B;namespace X=R::X;
using U=R::U;using W=R::W;using P=R::Pole;using T=R::Transition;using D=R::Disposition;
constexpr X::RECORD stamp(U datum,U sec,U fs=0ULL) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,fs},true};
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
constexpr R::Window window(U count,bool reverse) noexcept {
 R::Window w{};w.source=40ULL;w.cycle=2ULL;w.count=count;
 for(U i=0ULL;i<count&&i<R::CAPACITY;++i){
  const U phase=(reverse?(4ULL-i%4ULL)%4ULL:i%4ULL)+1ULL;
  w.samples[i]={i+1ULL,100ULL+i,stamp(200ULL+i,1ULL,i*1000000000000ULL),
    static_cast<P>(phase),R::Fault::none_reported,300ULL+i};
 }
 return w;
}
constexpr bool table() noexcept {
 const T oracle[5][5]={
 {T::unresolved,T::unresolved,T::unresolved,T::unresolved,T::unresolved},
 {T::unresolved,T::unresolved,T::tarnishing_order,T::unresolved,T::loopbacking},
 {T::unresolved,T::loopbacking,T::unresolved,T::half_boundary,T::unresolved},
 {T::unresolved,T::unresolved,T::loopbacking,T::unresolved,T::farting_order},
 {T::unresolved,T::revorie_order,T::unresolved,T::loopbacking,T::unresolved}};
 for(U i=0ULL;i<5ULL;++i)for(U j=0ULL;j<5ULL;++j)
  if(R::classify(static_cast<P>(i),static_cast<P>(j))!=oracle[i][j])return false;
 return R::direction(P::north)==R::Direction::up&&R::direction(P::south)==R::Direction::up&&
 R::direction(P::east)==R::Direction::down&&R::direction(P::west)==R::Direction::down;
}
static_assert(table());
bool controls() noexcept {
 A::Journal j{};
 if(!A::append(j,input(1ULL,293150LL,294150LL),trace(500000LL,800000LL,400LL,20ULL))||
    !A::append(j,input(2ULL,294150LL,293150LL),trace(1300000LL,800000LL,600LL,30ULL)))return false;
 R::Report r{};
 auto w=window(5ULL,false);
 if(!R::evaluate(j,1ULL,w,r)||r.tarnishing!=1ULL||r.farting!=1ULL||
    r.revorie!=1ULL||r.loopbacks||r.disposition!=D::model_ordered)return false;
 w=window(9ULL,true);
 if(!R::evaluate(j,1ULL,w,r)||r.loopbacks!=8ULL||r.whipping_latched||r.disposition!=D::review)return false;
 w=window(11ULL,true);w.samples[10].pole=P::north;
 if(!R::evaluate(j,1ULL,w,r)||r.loopbacks!=9ULL||!r.whipping_latched||
    r.steps[10].consecutive_reverse||r.disposition!=D::hold)return false;
 w.samples[10].fault=R::Fault::electrical;
 if(!R::evaluate(j,1ULL,w,r)||!r.fault_stop||r.disposition!=D::stop)return false;
 w=window(5ULL,false);w.samples[1].pole=P::unknown;
 if(!R::evaluate(j,1ULL,w,r)||r.loopbacks||!r.incomplete||r.disposition!=D::hold)return false;
 w=window(5ULL,false);for(U i=2ULL;i<5ULL;++i)++w.samples[i].sequence;
 if(!R::evaluate(j,1ULL,w,r)||r.unresolved!=1ULL||r.disposition!=D::hold)return false;
 w=window(5ULL,false);w.samples[2].stamp=w.samples[1].stamp;
 if(R::evaluate(j,1ULL,w,r)||r.unresolved!=1ULL)return false;
 w=window(5ULL,false);w.samples[1].source=w.samples[0].source;
 if(R::evaluate(j,1ULL,w,r))return false;
 w=window(5ULL,false);w.samples[0].fault=R::Fault::thermal;
 if(!R::evaluate(j,1ULL,w,r)||r.disposition!=D::stop||!r.steps[4].stop_latched)return false;
 w=window(1ULL,false);
 if(!R::evaluate(j,1ULL,w,r)||!r.incomplete||r.disposition!=D::hold)return false;
 w=window(5ULL,false);w.samples[4].fault=R::Fault::not_reported;w.samples[4].fault_source=0ULL;
 if(!R::evaluate(j,1ULL,w,r)||r.disposition!=D::review)return false;
 w=window(10ULL,true);R::Integrated both{};
 if(!R::bind(j,0ULL,1ULL,{1ULL,51ULL,{24LL,1LL},500000LL},
  {2ULL,52ULL,{48LL,1LL},1300000LL},w,both)||
  both.power_crossing.event.phase!=Q::Phase::tarnishing||
  !both.chronology.whipping_latched)return false;
 w.cycle=1ULL;
 return !R::bind(j,0ULL,1ULL,{1ULL,51ULL,{24LL,1LL},500000LL},
  {2ULL,52ULL,{48LL,1LL},1300000LL},w,both)&&both.chronology.whipping_latched;
}
}
int main(){
 if(!R::RELEASE_HOLD||R::NATIVE_QUALIFIED||R::PHYSICAL_FAULT_DETECTOR||
 R::HARDWARE_PROTECTION||R::DURABLE_QUALIFIED||R::INDEPENDENT_PENCE)return 30;
 return table()&&controls()?0:1;
}
