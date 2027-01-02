/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R06_EM.hpp"
namespace H=GLONASS::BIOFIZZ::FLEC_R06;
namespace E=H::EM;
constexpr bool boundary() noexcept {
 E::LOSSLESS z{};E::LOSS a{};H::INTERVAL v{},w{};
 const E::MATERIAL m{1,1,1000,100,0};
 if(!E::vacuum(299792458,v,w)||!H::same(w,{{1,1},{1,1}})||
 !E::lossless(m,1000000,z)||E::lossless(m,0,z)||!H::same(z.impedance_ohm,{{10,1},{10,1}}))return false;
 auto bad=m;bad.epsilon_pf_m=0;
 if(E::loss(bad,1,{1,1},a)||E::loss(m,1,{0,0},a))return false;
 if(!E::power_from_alpha({1,4},{1,1},v)||!H::same(v,{{1,2},{2,3}}))return false;
 H::Q x{7,9};
 return !H::mul({H::MAX,1},{2,1},x)&&H::same(x,{7,9})&&
 !H::add({H::MAX,1},{1,1},x)&&H::same(x,{7,9});
}
static_assert(boundary());
int main(){
 unsigned count=0;
 for(H::U eps=1000;eps<=4000;eps+=1000)for(H::U mu=100;mu<=400;mu+=100)
 for(H::U sigma=0;sigma<=1000;sigma+=1000){
  E::MATERIAL m{1,1,eps,mu,sigma};E::LOSS s{};E::LOSSLESS v{};
  if(!E::loss(m,1000000,{1,1},s)||!H::valid(s.tangent)||!H::valid(s.alpha_np_m)||
 !H::valid(s.power_fraction)||H::cmp(s.power_fraction.hi,{1,1})>0)return 1;
  if(!sigma){if(!E::lossless(m,1000000,v)||!H::same(s.power_fraction,{{1,1},{1,1}}))return 2;}
  else if(E::lossless(m,1000000,v))return 3;
  ++count;
 }
 return count==32&&boundary()&&E::fixture()&&H::RELEASE_HOLD?0:4;
}
