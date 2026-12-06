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
constexpr bool fresh_models(){
 constexpr P::PYRAMID1 one{P::STATUS::PASS};
 constexpr P::PYRAMID2 two{one,one};
 constexpr P::PYRAMID3 three{one,one,one};
 constexpr P::PYRAMID4 four{two,two};
 constexpr P::PYRAMID0 zero{one,two,three,four};
 if(P::VERIFY(zero)!=P::STATUS::PASS||P::VERIFY(P::PYRAMID0{})!=P::STATUS::HOLD||
 P::VERIFY(P::SHARK0{zero,P::STATUS::FAIL})!=P::STATUS::FAIL)return false;
 if(P::VERIFY(P::PYRAMID1_PAIR{one,one})!=P::STATUS::PASS||
 P::VERIFY(P::PYRAMID2_PAIR{two,two})!=P::STATUS::PASS||
 P::VERIFY(P::PYRAMID3_PAIR{three,three})!=P::STATUS::PASS||
 P::VERIFY(P::PYRAMID4_PAIR{four,four})!=P::STATUS::PASS)return false;
 constexpr P::TING wide{{100,100},{{{50},{50}},P::BASE_FORM::SQUARE}};
 constexpr P::TING narrow{{100,100},{{{25},{75}},P::BASE_FORM::SQUARE}};
 if(!P::VERIFY(wide)||!P::VERIFY(narrow)||P::VERIFY(P::TING{}))return false;
 if(P::VERIFY(P::PYRAMID1_TEMO{one,narrow})!=P::STATUS::PASS||
 P::VERIFY(P::PYRAMID2_TEMO{two,narrow})!=P::STATUS::PASS||
 P::VERIFY(P::PYRAMID3_TEMO{three,narrow})!=P::STATUS::PASS||
 P::VERIFY(P::PYRAMID4_TEMO{four,narrow})!=P::STATUS::PASS)return false;
 const auto best=P::OPTIMAL({wide,true},{narrow,true});
 if(best.status!=P::STATUS::PASS||best.selected.geometry.complement.foundation.yang.width!=25||
 P::OPTIMAL({wide,false},{narrow,false}).status!=P::STATUS::HOLD)return false;
 const auto spot=A::SPOTLAMPING({0,0,0},{0,1,0},narrow);
 if(!spot.valid||spot.direction.y!=1||A::SPOTLAMPING({0,0,0},{0,0,0},narrow).valid)return false;
 const auto g=A::SPOTLAMPING({1,-1,0},{0,1,0});
 if(!g.valid||g.reflected.x!=1||g.reflected.y!=1||
 A::SPOTLAMPING({1,-1,0},{0,0,0}).valid)return false;
 const auto s=A::PREPARE(g,0.5,{0.5});
 if(!s.valid||A::SHADE(0.5,s)!=0.125||A::PREPARE(g,0.5,{2}).valid)return false;
 auto forged=g;forged.reflected.y=0;
 if(A::PREPARE(forged,0.5,{0.5}).valid)return false;
 namespace S=SWE::SHADERS;
 const auto optimal=S::OPTIMAL({20,15,true},{20,11,true});
 return optimal.qualified&&S::GAIN(optimal.selected)==9&&
 S::PENALIZER({20,21,true})==1&&!S::OPTIMAL({20,1,false},{20,2,false}).qualified&&
 !S::OPTIMAL({20,1,true},{21,1,true}).qualified;
}
static_assert(fresh_models());
int main(){return rig_test()&&pyramid_test()&&fresh_models()?0:1;}

