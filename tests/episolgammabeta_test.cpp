// SPDX-License-Identifier: 0BSD
#include "../shared/EPISOLGAMMABETA.hpp"
namespace {
using namespace GLONASS::EPISOLGAMMABETA;
constexpr INPUT<4> fixture()noexcept{
 INPUT<4> in{};in.container=1;in.revision=1;in.protocol=7;in.occupied_bp=54;
 for(unsigned i=0;i<5;++i){
  auto&l=in.limits[i];l.axis=static_cast<AXIS>(i);l.unit=unit(l.axis);l.known=true;l.source=i+1;l.protocol=7;
  R::make(false,i==0?109:200,1,l.available);
  R::make(false,2,1,l.per_pair);
 }return in;
}
constexpr bool tests()noexcept{
 auto in=fixture();auto r=evaluate(in);
 if(r.status!=STATUS::ADMITTED||r.max_bp.limb[0]!=54||r.remainder.limb[0]!=1||r.limiting_mask!=1||
 r.exact_bound.numerator.limb[0]!=109||r.exact_bound.denominator.limb[0]!=2)return false;
 in.occupied_bp=55;if(evaluate(in).status!=STATUS::EXCEEDS)return false;
 in.limits[4].known=false;if(evaluate(in).status!=STATUS::HOLD)return false;
 in.limits[0].per_pair={};if(evaluate(in).status!=STATUS::REJECTED)return false;
 in=fixture();in.limits[1].axis=AXIS::VOLUME;if(evaluate(in).status!=STATUS::REJECTED)return false;
 in=fixture();in.limits[2].protocol=8;if(evaluate(in).status!=STATUS::REJECTED)return false;
 in=fixture();in.limits[3].unit=UNIT::DALTON;if(evaluate(in).status!=STATUS::REJECTED)return false;
 in=fixture();in.limits[1].available=in.limits[0].available;if(evaluate(in).limiting_mask!=3)return false;
 in=fixture();in.limits[0].available={};in.occupied_bp=0;
 if(evaluate(in).status!=STATUS::ADMITTED||!R::zero(evaluate(in).max_bp))return false;
 in=fixture();in.limits[0].available=R::infinity<4>(false);if(evaluate(in).status!=STATUS::REJECTED)return false;
 return true;
}
static_assert(tests());
static_assert(canonical_lane[0]=='B'&&sigil_codepoints[0]==0x025c&&CHROMATID54==54);
}
int main(){return tests()?0:1;}
