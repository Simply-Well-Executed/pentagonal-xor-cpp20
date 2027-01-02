/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R06_BOUNDARY.hpp"
namespace H=GLONASS::BIOFIZZ::FLEC_R06;
namespace B=H::BOUNDARY;
constexpr bool boundary() noexcept {
 B::NORMAL n{};
 const B::IMPEDANCE a{B::FAMILY::EM,{2,1}},b{B::FAMILY::ACOUSTIC,{2,1}};
 if(!B::normal(a,a,n)||n.reflection_amplitude.negative||!H::same(n.reflection_power,{0,1})||
 !H::same(n.transmission_power,{1,1})||!H::same(n.transmission_amplitude,{1,1}))return false;
 if(B::normal(a,b,n)||B::normal(a,{B::FAMILY::EM,{0,1}},n)||!H::same(n.transmission_power,{1,1}))return false;
 B::REFRACTION r{};const B::SPEED slow{B::FAMILY::ACOUSTIC,{343,1}},fast{B::FAMILY::ACOUSTIC,{1500,1}};
 if(!B::refract(slow,fast,{false,{343,1500}},r)||r.kind!=B::REFRACTION_KIND::CRITICAL||
 !H::same(r.transmitted_sine.magnitude,{1,1}))return false;
 if(B::refract(slow,fast,{false,{1,1}},r)||B::refract(slow,fast,{true,{0,1}},r)||
 B::refract(slow,{B::FAMILY::EM,{1500,1}},{false,{1,10}},r))return false;
 return r.kind==B::REFRACTION_KIND::CRITICAL;
}
static_assert(boundary());
int main(){
 unsigned count=0;
 for(unsigned family=0;family<2;++family)for(H::U z1=1;z1<=4;++z1)for(H::U z2=1;z2<=4;++z2){
  const auto k=static_cast<B::FAMILY>(family);
  B::NORMAL n{};H::Q r{},t{},s{};const H::U delta=z1>z2?z1-z2:z2-z1,den=(z1+z2)*(z1+z2);
  if(!B::normal({k,{z1,1}},{k,{z2,1}},n)||!H::make(delta*delta,den,r)||
    !H::make(4*z1*z2,den,t)||!H::same(n.reflection_power,r)||!H::same(n.transmission_power,t)||
    !H::add(r,t,s)||!H::same(s,{1,1})||n.reflection_amplitude.negative!=(z2<z1))return 1;
  ++count;
 }
 return count==32&&boundary()&&B::fixture()&&H::RELEASE_HOLD?0:2;
}
