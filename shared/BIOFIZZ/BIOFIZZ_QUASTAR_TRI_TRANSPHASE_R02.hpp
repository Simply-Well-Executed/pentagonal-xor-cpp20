/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_QUASTAR_LYNCH_LAGARD_R01.hpp"
#include "../somewhatjiggywithitlonga.hpp"
namespace SWE::BIOFIZZ::QUASTAR_TRI_TRANSPHASE_R02 {
namespace R=QUASTAR_LYNCH_LAGARD_R01;
namespace P=R::P;namespace JIG=R::J;namespace A=R::A;
using W=R::W;using U=R::U;
namespace O=::somewhatjiggywithitlonga;
static_assert(O::ORIGIN.X==24ULL&&O::ORIGIN.Y==32ULL&&O::ORIGIN.H==40ULL);
struct Triangle {
 JIG::Profile profile{};bool side_admissible{};
 JIG::Ratio cosine_between_ab{}; // exact argument of arccos, opposite c
};
constexpr bool inspect(JIG::Profile p,Triangle& out) noexcept {
 if(p.a<1LL||p.b<1LL||p.c<1LL||p.a>1000000LL||p.b>1000000LL||p.c>1000000LL)return false;
 Triangle r{};r.profile=p;
 r.side_admissible=p.a+p.b>p.c&&p.a+p.c>p.b&&p.b+p.c>p.a;
 if(r.side_admissible)r.cosine_between_ab={p.a*p.a+p.b*p.b-p.c*p.c,2LL*p.a*p.b};
 out=r;return true;
}
struct Tri {
 W x{},y{},hypotenuse{},area{};
 JIG::Ratio sin_theta{},cos_theta{},tan_theta{};
 Triangle profiles[3]{};
};
constexpr bool original(Tri& out) noexcept {
 Tri t{};
 t.x=static_cast<W>(O::ORIGIN.X);t.y=static_cast<W>(O::ORIGIN.Y);t.hypotenuse=static_cast<W>(O::ORIGIN.H);
 if(t.x*t.x+t.y*t.y!=t.hypotenuse*t.hypotenuse)return false;
 t.area=t.x*t.y/2LL;t.sin_theta={t.y,t.hypotenuse};t.cos_theta={t.x,t.hypotenuse};t.tan_theta={t.y,t.x};
 for(U i=0ULL;i<3ULL;++i)if(!inspect(JIG::profiles[i],t.profiles[i]))return false;
 out=t;return true;
}
// e_tri remains symbolic. Geometry does not define the logarithm base.
struct HeatView {
 R::ObjectWitness source{};
 W incident_uj{},transferred_macro_uj{},transmitted_exhaust_uj{};
 W other_outgoing_uj{},absorbed_or_retained_candidate_uj{},stored_increase_uj{},unaccounted_uj{};
};
constexpr bool heat(const R::ObjectInput& in,HeatView& out) noexcept {
 HeatView h{};
 if(!R::object(in,h.source))return false;
 h.incident_uj=in.incident.microjoules;
 h.transferred_macro_uj=in.transmitted.microjoules;
 h.transmitted_exhaust_uj=in.heat_export.microjoules;
 h.other_outgoing_uj=in.other_outgoing.microjoules;
 h.absorbed_or_retained_candidate_uj=h.incident_uj-h.transferred_macro_uj-
  h.transmitted_exhaust_uj-h.other_outgoing_uj;
 h.stored_increase_uj=in.stored_increase.microjoules;
 h.unaccounted_uj=h.source.unaccounted_uj;
 out=h;return true;
}
// Project-local micro phase tags derived from explicit sequence parity.
// Not physical electron phase, not a replacement for macro NORTH/EAST/SOUTH/WEST.
enum class Delta:U { unresolved=0ULL,east=1ULL,south=2ULL };
struct MicroStep {U sequence{},source{};Delta reset{};bool crest_loop{};};
struct Micro {P::Window original{};MicroStep steps[P::CAPACITY]{};U crests{};};
constexpr bool micro(const P::Window& w,Micro& out) noexcept {
 if(!w.source||!w.cycle||!w.count||w.count>P::CAPACITY)return false;
 Micro m{};m.original=w;
 U run=0ULL;
 for(U i=0ULL;i<w.count;++i){
  const auto& o=w.samples[i];
  if(!o.sequence||!o.source||U(o.pole)>4ULL)return false;
  if(i&&o.sequence<=w.samples[i-1ULL].sequence)return false;
  const bool contiguous=i&&o.sequence-w.samples[i-1ULL].sequence==1ULL;
  if(!P::known(o.pole))run=0ULL;
  else run=contiguous?run+1ULL:1ULL;
  const auto d=!P::known(o.pole)?Delta::unresolved:o.sequence%2ULL?Delta::south:Delta::east;
  const bool crest=d==Delta::east&&run>=3ULL;
  m.steps[i]={o.sequence,o.source,d,crest};if(crest)++m.crests;
 }
 out=m;return true;
}
struct Assembly {R::Integrated prior{};Tri geometry{};HeatView thermal{};Micro transphase{};};
constexpr bool bind(const A::Journal& journal,const R::E::Request& request,
 const P::Window& w,const R::ObjectInput& material,Assembly& out) noexcept {
 Assembly r{};
 if(!R::bind(journal,request,w,material,r.prior)||!original(r.geometry)||
    !heat(material,r.thermal)||!micro(w,r.transphase))return false;
 out=r;return true;
}
inline constexpr bool TRIANGULATION_DEFINED=false,PHYSICAL_MICRO_PHASE_VERIFIED=false,
 HEAT_CALIBRATED=false,NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
