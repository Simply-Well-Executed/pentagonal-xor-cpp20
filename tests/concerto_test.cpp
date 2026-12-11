// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO.hpp"
namespace {
namespace C=GLONASS::CONCERTO;
namespace S=GLONASS::SUMSTAR;
constexpr bool fixtures()noexcept{
 C::MODEL_COORD m{};C::T::CLOCK back{};
 if(!C::model({32ULL*86400-1,C::T::FS_PER_SECOND-1},3,m)||m.phase.month!=0||m.phase.period!=3||m.phase.day!=7||
 !C::recover(m,back)||back.seconds!=32ULL*86400-1||back.femtoseconds!=C::T::FS_PER_SECOND-1)return false;
 if(!C::model({96ULL*86400,0},3,m)||m.year.quarter!=1||m.year.month!=0)return false;
 if(!C::model({384ULL*86400,0},3,m)||m.year.year!=1||m.group.year!=1)return false;
 if(!C::model({3ULL*384*86400,0},3,m)||m.group.group!=1||m.group.year!=0)return false;
 if(!C::model({~C::U(0),C::T::FS_PER_SECOND-1},3,m)||!C::recover(m,back)||back.seconds!=~C::U(0))return false;
 m.year.year++;if(C::recover(m,back)||C::model({0,0},0,m))return false;
 C::PHASE<8> lunar{},solar{},model{};
 auto p=C::period(C::DOMAIN::SYNODIC_REFERENCE,1,2);
 if(C::project({32ULL*86400,0},p,lunar)!=C::STATUS::EXACT||!lunar.approximate||lunar.cycle.limb[0]!=1||
 C::R::zero(lunar.fraction.numerator))return false;
 if(C::project({32ULL*86400,0},C::period(C::DOMAIN::MODEL_LUNAR32,1,2),model)!=C::STATUS::EXACT||
 model.approximate||model.cycle.limb[0]!=1||!C::R::zero(model.fraction.numerator))return false;
 if(C::project({384ULL*86400,0},C::period(C::DOMAIN::TROPICAL_REFERENCE,1,2),solar)!=C::STATUS::EXACT||
 !solar.approximate||solar.cycle.limb[0]!=1||C::R::zero(solar.fraction.numerator))return false;
 p.approximate=false;if(C::project({0,0},p,lunar)!=C::STATUS::REJECTED)return false;
 if(C::project({0,C::T::FS_PER_SECOND},C::period(C::DOMAIN::MODEL_LUNAR32,1,2),model)!=C::STATUS::REJECTED)return false;
 return true;
}
constexpr void copy(char(&out)[41],const char*in)noexcept{for(unsigned i=0;i<41;++i)out[i]=in[i];}
constexpr bool chronology()noexcept{
 C::TIMED_WITNESS w[5]{};
 for(unsigned i=0;i<5;++i){
 auto&x=w[i];x.origin=1;x.elapsed={i,0};x.witness.face=static_cast<S::FACE>(i);x.witness.state=S::STATE::PASS;
 x.witness.source=i+1;x.witness.observer=i+1;x.witness.sequence=i+1;
 auto&c=x.witness.context;c.transaction=1;c.revision=1;c.protocol=1;
 copy(c.head,"1111111111111111111111111111111111111111");copy(c.execution,"2222222222222222222222222222222222222222");
 copy(c.tree,"3333333333333333333333333333333333333333");copy(x.witness.evidence,"4444444444444444444444444444444444444444");
 }
 if(!C::ordered(w))return false;
 w[2].elapsed={0,0};if(C::ordered(w))return false;w[2].elapsed={2,0};
 w[2].origin=2;if(C::ordered(w))return false;w[2].origin=1;
 w[2].witness.sequence=1;if(C::ordered(w))return false;return true;
}
static_assert(fixtures()&&chronology());
}
int main(){return fixtures()&&chronology()?0:1;}
