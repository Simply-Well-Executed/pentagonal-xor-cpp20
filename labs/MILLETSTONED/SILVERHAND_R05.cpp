// SPDX-License-Identifier: 0BSD
#include "DERIVATIVE_R05.hpp"
#include "Q62_ORACLE_R05.hpp"
#include "CORE_POLARITY.hpp"
using namespace milletstoned;
using namespace milletstoned::lot16;
constexpr bool compare(long long a,long long b){
 long long x=17,y=17;
 const bool p=lot15::qmul(a,b,x),q=oracle_mul(a,b,y);
 if(p!=q||x!=y)return false;
 x=y=17;
 const bool v=lot15::qdiv(a,b,x),w=oracle_div(a,b,y);
 return v==w&&x==y;
}
constexpr bool fixed(){
 constexpr long long s=1LL<<62;
 return compare(1,s/2)&&compare(3,s/2)&&compare(-3,s/2)&&
 compare(rational_max,rational_max)&&compare(s,0)&&compare(-rational_max,1)&&
 compare(-rational_max-1,1)&&coreao_polarity_witness();
}
static_assert(fixed());
int main(){
 if(!fixed())return 1;
 constexpr long long s=1LL<<62;
 const long long v[]={-rational_max-1,-rational_max,-s,-s/2,-3,-2,-1,0,1,2,3,s/2,s,s+1,rational_max};
 for(auto a:v)for(auto b:v)if(!compare(a,b))return 2;
 U seed=0xA53C97F21ULL;
 for(int i=0;i<4096;++i){
 seed=seed*6364136223846793005ULL+1;const auto a=static_cast<long long>(seed>>1);
 seed=seed*6364136223846793005ULL+1;const auto b=static_cast<long long>(seed>>1);
 if(!compare((i&1)?-a:a,(i&2)?-b:b))return 3;
 }
 Bounds d{};
 if(!derivative_r05(5,3,0,d)||!contains(d.distance,2)||!contains(d.first,0)||!contains(d.second,7.5))return 4;
 if(derivative_r05(5,5,0,d)||derivative_r05(-1,3,0,d)||derivative_r05(5,3,4,d))return 5;
 if(!contains(d.distance,2)||!contains(d.second,7.5))return 6;
 for(int i=0;i<=314;++i){
 Bounds p{},n{};const double t=i/100.0;
 if(!derivative_r05(5,3,t,p)||!derivative_r05(5,3,-t,n))return 7;
 if(p.distance.lo>n.distance.hi||n.distance.lo>p.distance.hi||
 p.first.lo> -n.first.lo|| -n.first.hi>p.first.hi||
 p.second.lo>n.second.hi||n.second.lo>p.second.hi)return 8;
 }
 return 0;
}
