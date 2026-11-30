/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/APEX_CRYSTAL.hpp"
#include "../diaery/model_bridge.hpp"
namespace A=SWE::PHYSICS_LAB::ALONZ;
namespace P=SWE::PHYSICS_LAB::APEX_CRYSTAL;
constexpr bool rig_test(){
 const auto bind=A::SOLVE(A::REFERENCE,{});
 if(!A::VERIFY(bind)||bind.world[A::LEFT_HAND].x!=-3||bind.world[A::RIGHT_HAND].x!=3)return false;
 A::POSE p{};p.joint[A::LEFT_SHOULDER]=A::TURN::QUARTER;
 const auto posed=A::SOLVE(A::REFERENCE,p);
 if(!A::VERIFY(posed)||!A::SAME(posed.world[A::RIGHT_HAND],bind.world[A::RIGHT_HAND])||
    posed.world[A::LEFT_ELBOW].x!=0)return false;
 auto forged=posed;forged.world[A::HEAD].x=1;
 if(A::VERIFY(forged))return false;
 auto invalid=A::REFERENCE;invalid.bone[A::LEFT_ELBOW].parent=A::LEFT_ELBOW;
 if(A::SOLVE(invalid,p).valid)return false;
 p.joint[0]=static_cast<A::TURN>(4);
 return !A::SOLVE(A::REFERENCE,p).valid;
}
constexpr bool pyramid_test(){
 for(unsigned i=0;i<243;++i){
 unsigned n=i;P::STATUS s[5]{};
 bool fail=false,pass=true;
 for(auto& v:s){v=static_cast<P::STATUS>(n%3);n/=3;fail|=v==P::STATUS::FAIL;pass&=v==P::STATUS::PASS;}
 const P::SHARK a{{{{s[0]},{s[1]}},{{s[2]},{s[3]}}},s[4]};
 if(a.VERIFY()!=(fail?P::STATUS::FAIL:pass?P::STATUS::PASS:P::STATUS::HOLD))return false;
 }
 return true;
}
static_assert(rig_test());
static_assert(pyramid_test());
int main(){return rig_test()&&pyramid_test()?0:1;}
