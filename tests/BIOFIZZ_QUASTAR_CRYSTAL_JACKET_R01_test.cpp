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
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_CRYSTAL_JACKET_R01.hpp"
namespace {
namespace C=SWE::BIOFIZZ::QUASTAR_CRYSTAL_JACKET_R01;
namespace R=C::J;namespace S=C::S;namespace Q=C::Q;
using W=C::W;using U=C::U;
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

constexpr C::Request request() noexcept {
 C::Request r{};r.link.frame_source=1ULL;r.link.cycle=2ULL;
 r.link.gate_source=600ULL;r.link.bus_source=601ULL;r.link.budget=32ULL;
 if(!S::L::encode_gate({S::fixture_region,0ULL},r.link.expected)||
    !S::L::encode_bus({S::fixture_region,0ULL},r.link.observed))return {};
 r.left.size=2ULL;r.left.bytes[0]='A';r.left.bytes[1]=0U;
 r.right.size=1ULL;r.right.bytes[0]='B';
 for(U i=0ULL;i<R::PORTS;++i)r.addresses[i]={i+1ULL,700ULL+i,{i,2ULL,3ULL}};
 return r;
}
constexpr bool strings() noexcept {
 C::ruby::String a{},b{},c{};a.size=2ULL;a.bytes[0]='A';b.size=1ULL;b.bytes[0]='B';
 if(!C::ruby::concat(a,b,c)||c.size!=3ULL||c.bytes[1]!=0U||c.bytes[2]!='B')return false;
 a.size=64ULL;
 if(C::ruby::concat(a,b,c)||c.size!=3ULL)return false;
 b.bytes[63]=1U;return !C::ruby::concat({},b,c)&&c.size==3ULL;
}
static_assert(strings());
bool controls() noexcept {
 auto f=frame();R::Frame m{};if(!R::mirror(f,m))return false;
 auto r=request();C::Witness w{};
 for(U i=0ULL;i<=32ULL;++i){
  r.link.budget=i;const auto p=C::proof(r.link,1ULL,2ULL);
  if(p.state!=(i==0ULL?S::State::HOLD:i<32ULL?S::State::TOPAZ:S::State::SAPPHIRE))return false;
 }
 if(!C::evaluate(f,m,500ULL,r,w)||w.historical_rgb!=0xFFFF00ULL||
    w.torq_rgb!=0x0F52BAULL||w.label.size!=3ULL||w.label.bytes[2]!='B'||
    w.indices[47]!=3ULL*Q::SQUARE+2ULL*Q::EDGE+47ULL)return false;
 r.link.budget=31ULL;
 if(C::evaluate(f,m,500ULL,r,w)||w.sapphire.checked!=32U)return false;
 r.link.budget=32ULL;r.link.observed[0]^=1U;
 if(C::evaluate(f,m,500ULL,r,w))return false;
 r=request();r.addresses[1].point=r.addresses[0].point;
 if(C::evaluate(f,m,500ULL,r,w))return false;
 r=request();r.addresses[0].point.x=Q::EDGE;
 if(C::evaluate(f,m,500ULL,r,w))return false;
 r=request();r.link.cycle=1ULL;
 return !C::evaluate(f,m,500ULL,r,w)&&w.torq_rgb==0x0F52BAULL;
}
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

bool integrated() noexcept {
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

 C::Assembly w{};auto c=request();
 if(!C::bind(j,r,s,f,m,500ULL,c,w)||w.quastar.physics.wattage_display.whole!=8203LL||
    w.crystal.sapphire.state!=S::State::SAPPHIRE)return false;
 c.link.budget=31ULL;
 return !C::bind(j,r,s,f,m,500ULL,c,w)&&w.crystal.sapphire.checked==32U;
}
}
int main(){
 if(!C::RELEASE_HOLD||C::NATIVE_QUALIFIED||C::PHYSICAL_SEMICONDUCTOR||
 C::COLOR_CALIBRATED||C::INDEPENDENT_PENCE)return 30;
 return controls()&&integrated()?0:1;
}
