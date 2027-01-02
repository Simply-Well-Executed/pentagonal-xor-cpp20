/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R08_PHYSICS.hpp"
namespace P=GLONASS::BIOFIZZ::FLEC_R08::PHYSICS;
namespace H=P::H;namespace I=P::I;
constexpr bool exact_loss() noexcept {
 P::EM e{};
 // Independent rational construction: b=5/4, a=3/4, b^2-a^2=1, 2ab=15/8.
 return P::conductive({15,8},e)&&H::same(e.alpha_over_k0,{{3,4},{3,4}})&&
 H::same(e.beta_over_k0,{{5,4},{5,4}})&&H::same(e.phase_v_over_v0,{{4,5},{4,5}})&&
 H::same(e.eta_real_over_eta0,{{10,17},{10,17}})&&H::same(e.eta_imag_over_eta0,{{6,17},{6,17}})&&
 !P::conductive({5,1},e)&&H::same(e.beta_over_k0,{{5,4},{5,4}});
}
constexpr bool registry_cases() noexcept {
 I::PATH paths[2]{};
 paths[0].id=1;paths[1].id=2;paths[0].count=paths[1].count=1;
 paths[0].segment[0]={1,1000,I::KIND::ACOUSTIC,{}, {5,1,1000,117649,H::ACOUSTICS::MEDIUM::AIR}};
 paths[1].segment[0]=paths[0].segment[0];
 if(!P::registry(paths,2))return false;
 paths[1].segment[0].acoustic.bulk_pa++;
 if(P::registry(paths,2))return false;
 paths[1].segment[0].acoustic.revision++;
 return P::registry(paths,2);
}
static_assert(exact_loss()&&registry_cases());
int main(){
 unsigned n=0;
 for(P::U k=0;k<=64;++k){
  P::Q t{};P::EM e{};
  if(!H::make(k,16,t)||!P::conductive(t,e)||!H::valid(e.alpha_over_k0)||!H::valid(e.beta_over_k0)||
 !H::valid(e.phase_v_over_v0)||!H::valid(e.eta_real_over_eta0)||!H::valid(e.eta_imag_over_eta0))return 1;
  // Independent enclosure check of 2 alpha beta = tangent.
  P::Q lo{},hi{};
  if(!H::mul(e.alpha_over_k0.lo,e.beta_over_k0.lo,lo)||!H::mul(lo,{2,1},lo)||
 !H::mul(e.alpha_over_k0.hi,e.beta_over_k0.hi,hi)||!H::mul(hi,{2,1},hi)||
 H::cmp(lo,t)>0||H::cmp(hi,t)<0)return 2;
  ++n;
 }
 return n==65&&P::fixture()&&exact_loss()&&registry_cases()?0:3;
}
