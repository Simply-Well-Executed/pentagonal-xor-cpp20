// SPDX-License-Identifier: 0BSD
#include "../shared/MODELGENIC_FUSION.hpp"
namespace F=GLONASS::MODELGENIC_FUSION;
constexpr bool fixture(){
 for(unsigned a=0;a<2;++a){
  F::PLAN p{1,2,{{11,1,21,3,{F::C::make(2,1),F::C::make(4,1),F::C::make(0,1)}},
   {12,1,22,3,{F::C::make(6,1),F::C::make(8,1),F::C::make(0,1)}}},static_cast<F::AXIS>(a)};
  F::MODEL m(p);F::RECORD r{};
  if(m.freeze()||m.activate(1)||m.fuse()||m.horizontal()||m.read_frozen(r)||!m.vertical())return false;
  if(a){if(m.fuse()||!m.horizontal())return false;}else if(m.horizontal())return false;
  if(!m.fuse()||m.activate(0)||m.freeze()||!m.activate(99)||!m.reverse_validate()||!m.freeze()||!m.read_frozen(r))return false;
  if(!F::C::equal(r.fusion.x,F::C::make(-4,1))||!F::C::equal(r.fusion.y,F::C::make(a?-6:6,1)))return false;
  F::PLAN recovered{};if(!F::recover(r,p,recovered)||!F::same(recovered.member[0],p.member[0])||!F::same(recovered.member[1],p.member[1]))return false;
  if(m.vertical()||m.horizontal()||m.fuse()||m.activate(100)||m.reverse_validate()||m.freeze())return false;
  auto bad=r;bad.order.code^=1;if(F::recover(bad,p,recovered))return false;
  bad=r;bad.folded[0].x=F::C::make(7,1);if(F::recover(bad,p,recovered))return false;
  bad=r;bad.fusion.x=F::C::make(0,1);if(F::recover(bad,p,recovered))return false;
  bad=r;bad.plan.member[0].source++;if(F::recover(bad,p,recovered))return false;
  auto invalid=p;invalid.member[1].identity=invalid.member[0].identity;F::MODEL rejected(invalid);
  if(rejected.state()!=F::STATE::HOLD||rejected.vertical())return false;
 }
 return true;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
