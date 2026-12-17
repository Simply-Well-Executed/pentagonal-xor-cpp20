// SPDX-License-Identifier: 0BSD
#include "../shared/biomizz.hpp"
namespace B=GLONASS::BIOMIZZ;
namespace R=B::R;
namespace T=B::T;
using Q=B::Q<4>;
bool make(B::U n,B::U d,Q& q){return R::make(false,n,d,q)==R::STATE::EXACT;}
bool eq(const Q& q,B::U n,B::U d=1){Q v{};return make(n,d,v)&&B::equal(q,v);}
struct V {bool allow{};bool verify(const B::ROLLFORWARD<4>&,const B::CLOSURE<4>&)const noexcept{return allow;}};
int main(){
 Q x[3]{},q{};if(!make(1,1,x[0])||!make(2,1,x[1])||!make(3,1,x[2]))return 1;
 B::MOMENTS<4> m{};
 if(B::moments(x,3,m)!=B::STATUS::EXACT||!eq(m.sum,6)||!eq(m.mean,2)||
 !eq(m.population_variance,2,3)||!m.sample_present||!eq(m.sample_variance,1))return 2;
 if(B::moments(x,1,m)!=B::STATUS::EXACT||m.sample_present||!eq(m.population_variance,0))return 3;
 if(B::pi(x,3,q)!=B::STATUS::EXACT||!eq(q,6)||B::sigma(x,0,q)!=B::STATUS::HOLD||!eq(q,6))return 4;
 if(B::experience(x[0],x[1],q)!=B::STATUS::EXACT||!eq(q,1,2))return 5;
 Q zero{},z{};if(B::experience(x[0],zero,q)!=B::STATUS::HOLD||!make(1,4,z)||
 B::credibility(z,x[0],x[2],q)!=B::STATUS::EXACT||!eq(q,5,2))return 6;
 if(B::reserve(x[0],x[2],q)!=B::STATUS::REVIEW||!q.negative)return 7;
 T::RECORD origin{{{1,2,3,4},5,6,T::ROLE::EVENT},{7,8,9,T::SCALE::LOGICAL_ELAPSED},{0,0},true};
 B::SCOPE scope{{10,11,9},12,13,14,{{15,16,9},17,18,origin}};
 B::CASHFLOW<4> rows[2]{};
 for(unsigned i=0;i<2;++i){rows[i].source={20+i,1,9};rows[i].time=origin;rows[i].time.elapsed.seconds=i+1;
 if(!make(i?121:110,1,rows[i].amount)||!make(1,10,rows[i].rate))return 8;}
 B::VALUATION<4> v{};
 if(B::present_value(scope,origin,rows,2,v)!=B::STATUS::EXACT||!eq(v.present,200)||!eq(v.factor,121,100))return 9;
 rows[1].time=rows[0].time;if(B::present_value(scope,origin,rows,2,v)!=B::STATUS::REJECTED||!eq(v.present,200))return 10;
 B::ROLLFORWARD<4> b{};b.scope=scope;b.observed_source={30,1,9};
 if(!make(1000000,1,b.opening)||!make(250000,1,b.new_obligations)||!make(175000,1,b.payments)||
 !make(30000,1,b.assumption_change)||!make(20000,1,b.unwinding)||!make(1125000,1,b.observed_closing))return 11;
 B::CLOSURE<4> c{};
 if(B::close(b,c)!=B::STATUS::EXACT||!eq(c.calculated,1125000)||!eq(c.pigma,0)||
 B::attest(b,c,V{false})!=B::STATUS::HOLD||B::attest(b,c,V{true})!=B::STATUS::EXACT)return 12;
 if(!make(1125001,1,b.observed_closing)||B::close(b,c)!=B::STATUS::REVIEW||
 !c.pigma.negative||B::attest(b,c,V{true})!=B::STATUS::REVIEW)return 13;
 c.pigma={};if(B::attest(b,c,V{true})!=B::STATUS::REJECTED)return 14;
 return B::RELEASE_HOLD&&!B::NATIVE_QUALIFIED&&!B::FRAUD_VERDICT?0:15;
}
