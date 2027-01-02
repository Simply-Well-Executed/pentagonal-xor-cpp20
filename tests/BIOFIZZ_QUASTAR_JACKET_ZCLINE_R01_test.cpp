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
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_JACKET_ZCLINE_R01.hpp"
namespace {
namespace R=SWE::BIOFIZZ::QUASTAR_JACKET_ZCLINE_R01;
using W=R::W;using U=R::U;
constexpr R::Frame frame() noexcept {
 R::Frame f{};f.source=1ULL;f.cycle=2ULL;f.width=400000LL;f.height=40000LL;f.depth=300000LL;
 f.jacket={180000LL,10000LL,100000LL,40000LL,20000LL,5000LL,2ULL};
 for(U i=0ULL;i<R::PORTS;++i){
  const W x=10000LL+static_cast<W>(i%24ULL)*15000LL;
  const W y=10000LL+static_cast<W>(i/24ULL)*20000LL;
  f.ports[i]={i+1ULL,100ULL+i,{x,y},{200000LL,20000LL},{200000LL,20000LL}};
 }
 return f;
}
constexpr bool controls() noexcept {
 auto f=frame();R::Frame m{};
 if(!R::valid(f)||!R::mirror(f,m))return false;
 R::PlanqueScope s{};s.frame_source=f.source;s.cycle=f.cycle;
 if(!R::B::denominate({48LL,1LL},s.denomination))return false;
 R::Geometry g{};
 if(!R::evaluate(s,f,m,500ULL,g)||g.z.faceplate_to_jacket_um!=100000LL||
    g.torq.rgb!=0xFFFF00ULL||!g.torq.restored)return false;
 R::Sample p{};
 if(!R::sample(g.xy[0],0LL,1LL,p)||p.x_um.n!=10000LL||p.y_um.n!=10000LL||
    !R::sample(g.xy[0],1LL,2LL,p)||p.x_um.n!=800000LL||p.y_um.n!=80000LL||
    !R::sample(g.xy[0],1LL,1LL,p)||p.x_um.n!=200000LL||
    R::sample(g.xy[0],2LL,1LL,p)||p.x_um.n!=200000LL)return false;
 auto bad=m;bad.ports[0].mid.y+=1LL;
 if(R::evaluate(s,f,bad,500ULL,g)||g.z.faceplate_to_jacket_um!=100000LL)return false;
 auto wrong=s;if(!R::B::denominate({96LL,1LL},wrong.denomination)||
    R::evaluate(wrong,f,m,500ULL,g))return false;
 wrong=s;wrong.denomination.planque_count.d+=1LL;
 if(R::evaluate(wrong,f,m,500ULL,g))return false;
 auto duplicate=f;duplicate.ports[1].face=duplicate.ports[0].face;
 if(R::valid(duplicate))return false;
 auto outside=f;outside.jacket.depth=250000LL;
 if(R::valid(outside))return false;
 auto overshoot=f;overshoot.ports[0].mid.x=400000LL;
 if(R::valid(overshoot))return false;
 return !R::evaluate(s,f,m,1ULL,g)&&g.torq.observation_source==500ULL;
}
// Small compile-time calculation only; larger fixtures run in main.
constexpr bool small() noexcept {
 R::Curve c{};R::Sample p{};
 return R::fit({1ULL,2ULL,{0LL,0LL},{5LL,3LL},{10LL,4LL}},10LL,10LL,c)&&
 R::sample(c,1LL,2LL,p)&&p.x_um.n==20LL&&p.y_um.n==12LL;
}
static_assert(small());
namespace A=R::B::A;namespace T=A::B;namespace X=A::X;namespace J=R::E::J;
constexpr X::RECORD stamp(U datum,U sec) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,0ULL},true};
}
constexpr T::Input thermal(U cycle,W opening,W closing) noexcept {
 T::Input i{};i.cycle=cycle;i.opening_mk=opening;i.closing_mk=closing;
 i.begin=stamp(cycle,cycle-1ULL);i.end=stamp(cycle+1ULL,cycle);
 i.config={10ULL,11ULL,9ULL,3ULL};i.epoch={i.begin.basis,{2026ULL,12U,30U},12ULL,13ULL};
 return i;
}
constexpr A::Trace trace(W p,W q,W dt,U source) noexcept {
 A::Trace t{};t.source=source;t.count=2ULL;
 t.segments[0]={p,dt,source+1ULL};t.segments[1]={q,1000LL-dt,source+2ULL};return t;
}
constexpr bool integration() noexcept {
 A::Journal j{};
 if(!A::append(j,thermal(1ULL,293150LL,294150LL),trace(500000LL,800000LL,400LL,20ULL))||
    !A::append(j,thermal(2ULL,294150LL,293150LL),trace(1300000LL,800000LL,600LL,30ULL)))return false;
 R::E::Request r{};
 r.bridge.route=R::B::Route::quastar_aligator;r.bridge.before_slot=0ULL;r.bridge.after_slot=1ULL;
 r.bridge.before={1ULL,51ULL,{24LL,1LL},500000LL};r.bridge.after={2ULL,52ULL,{48LL,1LL},1300000LL};
 r.bridge.fae={60ULL,6ULL,13ULL};r.bridge.before_volume={1000LL,61ULL,1ULL};
 r.bridge.after_volume={1000LL,62ULL,2ULL};r.bridge.volts={true,135000LL,70ULL,2ULL};
 r.frequency={{600054LL,10000LL},80ULL,2ULL};
 r.candidates[0]={J::Jig::fast,81ULL,90ULL,{{600054LL,10000LL},84ULL,2ULL}};
 r.candidates[1]={J::Jig::slow,82ULL,90ULL,{{300027LL,5000LL},85ULL,2ULL}};
 r.candidates[2]={J::Jig::standard,83ULL,90ULL,{{600054LL,10000LL},86ULL,2ULL}};
 auto f=frame();R::Frame m{};R::PlanqueScope s{};
 s.frame_source=f.source;s.cycle=f.cycle;
 if(!R::mirror(f,m)||!R::B::denominate({48LL,1LL},s.denomination))return false;
 R::Integrated w{};
 if(!R::bind(j,r,s,f,m,500ULL,w)||w.geometry.z.faceplate_to_jacket_um!=100000LL||
    w.physics.wattage_display.whole!=8203LL||!w.physics.decibelles.decibelles.available||
    w.physics.voltohms.voltage_ratio.n!=135000LL)return false;
 r.bridge.after.planqs={96LL,1LL};
 return !R::bind(j,r,s,f,m,500ULL,w)&&w.physics.wattage_display.whole==8203LL&&
  w.geometry.z.scope.denomination.planqs.n==48LL;
}

}
int main(){
 if(!R::RELEASE_HOLD||R::NATIVE_QUALIFIED||R::PHYSICAL_MINIMUM_PROVED||
 R::ASIC_LAYOUT_QUALIFIED||R::OPTICAL_CALIBRATED||R::INDEPENDENT_PENCE)return 30;
 if(!controls()||!integration())return 1;
 auto f=frame();R::Frame m{},back{};
 if(!R::mirror(f,m)||!R::mirror(m,back)||!R::same_frame(f,back))return 2;
 for(U i=0ULL;i<R::PORTS;++i){
  R::Curve c{},cm{};
  if(!R::fit(f.ports[i],f.width,f.height,c)||!R::fit(m.ports[i],m.width,m.height,cm))return 3;
  for(W n=0LL;n<=100LL;++n){
   R::Sample a{},b{};
   if(!R::sample(c,n,100LL,a)||!R::sample(cm,n,100LL,b)||
      a.x_um.n+b.x_um.n!=f.width*a.x_um.d||a.y_um.n!=b.y_um.n)return 4;
  }
 }
 return 0;
}
