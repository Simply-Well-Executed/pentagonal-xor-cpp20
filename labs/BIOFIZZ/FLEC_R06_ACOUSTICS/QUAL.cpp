/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R06_ACOUSTICS.hpp"
namespace H=GLONASS::BIOFIZZ::FLEC_R06;
namespace A=H::ACOUSTICS;
constexpr bool boundary() noexcept {
 A::MATERIAL m{1,1,1200,141180,A::MEDIUM::AIR};A::WAVE w{};
 if(!A::analyze(m,1000,{1,1},w)||!H::same(w.density_kg_m3,{6,5})||
 !H::same(w.velocity_m_s,{{343001,1000},{171501,500}}))return false;
 const auto saved=w.velocity_m_s;
 if(A::analyze(m,0,{1,1},w)||!H::same(w.velocity_m_s,saved))return false;
 auto bad=m;bad.density_g_m3=0;
 if(A::analyze(bad,1000,{1,1},w)||!H::same(w.velocity_m_s,saved))return false;
 if(!A::analyze(m,1000,{0,1},w)||!H::same(w.intensity_w_m2,{{0,1},{0,1}}))return false;
 return !A::analyze(m,1000,{100001,1},w);
}
static_assert(boundary());
int main(){
 unsigned count=0;
 constexpr H::U hz[]={20,1000,20000,1000000},pressure[]={0,1,10,100};
 constexpr A::MATERIAL medium[]={{1,1,1000,117649,A::MEDIUM::AIR},{2,1,1000000,2250000000ULL,A::MEDIUM::WATER}};
 for(const auto m:medium)for(const H::U f:hz)for(const H::U p:pressure){
  A::WAVE w{};if(!A::analyze(m,f,{p,1},w)||!H::valid(w.intensity_w_m2))return 1;
  const H::U v=m.medium==A::MEDIUM::AIR?343:1500;
  const H::U z=m.medium==A::MEDIUM::AIR?343:1500000;
  H::Q expected{};if(!H::make(p*p,z,expected)||!H::same(w.velocity_m_s,{{v,1},{v,1}})||
    !H::same(w.intensity_w_m2,{expected,expected}))return 2;
  ++count;
 }
 return count==32&&boundary()&&A::fixture()&&H::RELEASE_HOLD?0:3;
}
