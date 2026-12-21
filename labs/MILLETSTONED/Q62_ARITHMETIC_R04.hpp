#pragma once
// SPDX-License-Identifier: 0BSD
#include "Q62_R03.hpp"
namespace milletstoned::lot15 {
using U=unsigned long long;
constexpr U qscale=1ULL<<62;
constexpr U limit=9223372036854775807ULL;
constexpr bool raw_valid(long long x){return x>=-rational_max;}
constexpr bool publish(U q,U rem,U den,bool negative,long long& out){
 if(q>limit)return false;
 // Compare remainder to complement, avoiding doubling overflow.
 if(rem>den-rem||(rem==den-rem&&(q&1)==0)){if(q==limit)return false;++q;}
 const auto z=static_cast<long long>(q);out=negative?-z:z;return true;
}
constexpr bool qadd(long long a,long long b,long long& out){
 if(!raw_valid(a)||!raw_valid(b))return false;
 if((b>0&&a>rational_max-b)||(b<0&&a< -rational_max-b))return false;
 out=a+b;return true;
}
constexpr bool qsub(long long a,long long b,long long& out){
 if(!raw_valid(b))return false;return qadd(a,-b,out);
}
// Exact 128-bit product using 32-bit limbs; round once after shifting.
constexpr bool qmul(long long a,long long b,long long& out){
 if(!raw_valid(a)||!raw_valid(b))return false;
 const U x=magnitude_r02(a),y=magnitude_r02(b),mask=0xffffffffULL;
 const U p=x% (1ULL<<32)*(y&mask),q=(x&mask)*(y>>32),r=(x>>32)*(y&mask),s=(x>>32)*(y>>32);
 const U m=(p>>32)+(q&mask)+(r&mask);
 const U hi=s+(q>>32)+(r>>32)+(m>>32),lo=(m<<32)|(p&mask);
 if(hi>=(1ULL<<61))return false;
 return publish((hi<<2)|(lo>>62),lo&(qscale-1),qscale,(a<0)!=(b<0),out);
}
constexpr bool qdiv(long long a,long long b,long long& out){
 if(!raw_valid(a)||!raw_valid(b)||b==0)return false;
 const U x=magnitude_r02(a),d=magnitude_r02(b);
 U q=x/d,rem=x%d;if(q>=2)return false;
 for(int i=0;i<62;++i){rem*=2;q=(q<<1)|(rem>=d?1ULL:0ULL);if(rem>=d)rem-=d;}
 return publish(q,rem,d,(a<0)!=(b<0),out);
}
}
