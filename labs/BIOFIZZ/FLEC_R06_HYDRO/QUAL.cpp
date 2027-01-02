/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R06_HYDRO.hpp"
namespace H=GLONASS::BIOFIZZ::FLEC_R06;
namespace D=H::HYDRO;
constexpr bool boundary() noexcept {
 D::TANK t{};D::RATE r{};H::Q m{};
 if(!D::tank({60,1},t)||!H::same(t.volume_l,{1000,1})||
 !H::same(t.solute_kg,{1128,25})||!H::same(t.solute_out_kg,{1872,25}))return false;
 if(D::rate({{1000,1},{1128,25},{1000,1}},{{30,1},{20,1},{1,25}},r))return false;
 if(D::rate({{0,1},{0,1},{1000,1}},{{30,1},{20,1},{1,25}},r))return false;
 if(!D::rate({{800,1},{40,1},{1000,1}},{{30,1},{20,1},{1,25}},r)||
 r.solute_kg_min.negative||!H::same(r.solute_kg_min.magnitude,{1,5})||
 !H::same(r.volume_l_min.magnitude,{10,1}))return false;
 return D::tank({1,2},t)&&D::mass_oracle({1,2},m)&&H::same(t.solute_kg,m)&&
 H::same(t.volume_l,{405,1})&&!D::tank({121,2},t)&&H::same(t.minute,{1,2});
}
static_assert(boundary());
int main(){
 unsigned count=0;
 H::Q previous{3,25};
 for(H::U i=0;i<=120;++i){
  H::Q minute{},m{},total{},conserved{};
  D::TANK t{};
  if(!H::make(i,2,minute)||!D::tank(minute,t)||!D::mass_oracle(minute,m)||
 !H::same(m,t.solute_kg)||!H::add({48,1},t.solute_in_kg,total)||
 !H::add(t.solute_kg,t.solute_out_kg,conserved)||!H::same(total,conserved)||
 (i&&H::cmp(t.concentration_kg_l,previous)>=0))return 1;
  if((H::cmp(t.concentration_kg_l,{1,20})==0)!=(i==80))return 2;
  previous=t.concentration_kg_l;++count;
 }
 return count==121&&boundary()&&D::fixture()&&H::RELEASE_HOLD?0:3;
}
