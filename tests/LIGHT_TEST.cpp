/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../diaery/model_bridge.hpp"
#include "../shared/toolong_photon_model.hpp"
namespace N=SWE::PHYSICS_LAB::NICER;
namespace A=SWE::PHYSICS_LAB::ALONZ;
constexpr bool light_test(){
 const auto r=A::SOLVE(A::REFERENCE,{});
 constexpr N::FRAME frame{{{-12,-12},{12,-12},{12,12},{-12,12}}};
 const auto small=N::NICER(r,frame,{0,0,576});
 const auto good=N::NICER(r,frame,{0,0,1152});
 if(small.containment||!good.containment||good.rotation!=N::STATUS::HOLD)return false;
 constexpr N::PENTAGRAM p{1,2,4,8,16};
 const auto c=N::CAST(p);
 return c.parity==31&&N::PING_LIGHT(p,c.parity)==1&&c.expansion==N::STATUS::HOLD
 &&N::DIMENSIONS==12&&good.orientation.degrees==96;
}
static_assert(light_test());
int main(){
 namespace I=swe::iamkarate;
 const auto photon=I::OBSERVE(I::INTEGER(1));
 return light_test()&&I::VERIFY(photon)?0:1;
}
