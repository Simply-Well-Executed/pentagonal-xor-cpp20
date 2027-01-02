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
#include "../shared/BIOFIZZ/BIOFIZZ_BINOMIALPHASINGQUASTAR_R01.hpp"
namespace {
namespace Q=SWE::BIOFIZZ::BINOMIALPHASINGQUASTAR_R01;
namespace A=Q::A;namespace B=A::B;namespace X=A::X;
using W=Q::W;using U=Q::U;
constexpr A::Trace trace(W p,W q,W dt,U id) noexcept {
 A::Trace t{};t.source=id;t.count=2ULL;
 t.segments[0]={p,dt,id+1ULL};t.segments[1]={q,1000LL-dt,id+2ULL};return t;
}
constexpr X::RECORD stamp(U id,U sec) noexcept {
 return {{{1ULL,2ULL,3ULL,id},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,0ULL},true};
}
constexpr B::Input input(U cycle,W opening,W closing) noexcept {
 B::Input i{};i.cycle=cycle;i.opening_mk=opening;i.closing_mk=closing;
 i.begin=stamp(cycle,cycle-1ULL);i.end=stamp(cycle+1ULL,cycle);
 i.config={10ULL,11ULL,9ULL,3ULL};i.epoch={i.begin.basis,{2026ULL,12U,30U},12ULL,13ULL};
 return i;
}
constexpr bool controls() noexcept {
 using L=Q::Lip;using P=Q::Phase;
 Q::Event e{};
 auto a=trace(500000LL,800000LL,400LL,20ULL),b=trace(1300000LL,800000LL,600LL,30ULL);
 if(!Q::emulate(a,b,e)||!e.cursing||e.phase!=P::tarnishing||e.lip!=L::strict_flip||
  e.opening.microjoules!=680000000LL||e.closing.microjoules!=1100000000LL||
  e.delta_energy_uj!=420000000LL)return false;
 if(!Q::emulate(b,trace(1300000LL,1500000LL,600LL,40ULL),e)||e.cursing||
  e.phase!=P::farting||e.lip!=L::strict_flip)return false;
 if(!Q::emulate(a,trace(800000LL,800000LL,400LL,40ULL),e)||
  e.lip!=L::arrive_tie||e.phase!=P::none)return false;
 if(!Q::emulate(trace(800000LL,800000LL,400LL,40ULL),a,e)||
  e.lip!=L::depart_tie||e.phase!=P::tarnishing)return false;
 if(!Q::emulate(a,trace(900000LL,700000LL,400LL,40ULL),e)||e.phase!=P::unresolved)return false;
 auto bad=b;bad.count=3ULL;
 if(Q::emulate(a,bad,e)||e.phase!=P::unresolved)return false;
 A::Journal j{};
 if(!A::append(j,input(1ULL,293150LL,294150LL),a)||
    !A::append(j,input(2ULL,294150LL,293150LL),b))return false;
 Q::Assembly w{};
 if(!Q::hypernova(j,0ULL,1ULL,{1ULL,51ULL,{1LL,1LL},500000LL},
  {2ULL,52ULL,{2LL,1LL},1300000LL},w)||w.event.phase!=P::tarnishing||
  w.before_distance.tersile_distance.source.n!=1LL||w.after_distance.tersile_distance.source.n!=2LL)return false;
 if(Q::hypernova(j,1ULL,0ULL,{2ULL,52ULL,{2LL,1LL},1300000LL},
  {1ULL,51ULL,{1LL,1LL},500000LL},w)||w.after_slot!=1ULL)return false;
 return Q::founders[0]==Q::Face::planqs&&Q::founders[3]==Q::Face::characteristic&&Q::apex==Q::Face::physics;
}
static_assert(controls());
}
int main(){
 if(!Q::RELEASE_HOLD||Q::NATIVE_QUALIFIED||Q::PHYSICAL_QUALIFIED||
 Q::HISTORICAL_FART_EQUIVALENCE||Q::TRIGONOMETRIC_MAPPING_QUALIFIED||Q::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 for(W a=-2LL;a<=2LL;++a)for(W b=-2LL;b<=2LL;++b)
 for(W c=-2LL;c<=2LL;++c)for(W d=-2LL;d<=2LL;++d){
  Q::Event e{};
  if(!Q::emulate(trace(a,b,400LL,20ULL),trace(c,d,600LL,30ULL),e)||!e.cursing)return 2;
  const W x=a-b,y=c-d;
  const bool flip=(x<0LL&&y>0LL)||(x>0LL&&y<0LL)||(x==0LL&&y!=0LL);
  const auto expected=!flip?Q::Phase::none:a!=c&&b==d?Q::Phase::tarnishing:
   a==c&&b!=d?Q::Phase::farting:Q::Phase::unresolved;
  if(e.phase!=expected||e.delta_energy_uj!=600LL*c+400LL*d-400LL*a-600LL*b)return 3;
 }
 return 0;
}
