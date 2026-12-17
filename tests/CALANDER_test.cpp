// SPDX-License-Identifier: 0BSD
#include "../shared/CALANDER.hpp"
namespace A=GLONASS::CALANDER;
namespace X=A::X;
constexpr bool fixture(){
 X::RECORD r{{{1,2,3,4},5,6,X::ROLE::EVENT},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{768ULL*86400,17},true},back{};
 A::CONFIG c{10,11,9,3};A::VIEW v{};
 if(A::project(r,c,v)!=A::STATUS::EXACT||v.island.cycle!=1||v.ciesta.cycle!=2||
 v.yearicle.cycle!=2||v.yurgul.day!=768||v.hierarchy.coordinate.group.year!=2)return false;
 if(A::recover(v,c,back)!=A::STATUS::EXACT||!X::same(r.elapsed,back.elapsed))return false;
 auto bad=v;bad.ciesta=bad.yearicle;
 if(A::recover(bad,c,back)!=A::STATUS::REJECTED||!X::same(r.elapsed,back.elapsed))return false;
 bad=v;bad.hierarchy.coordinate.group.span++;
 if(A::verify(r,c,bad)!=A::STATUS::REJECTED)return false;
 return A::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
