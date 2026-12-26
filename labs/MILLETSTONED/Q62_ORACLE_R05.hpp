#pragma once
// SPDX-License-Identifier: 0BSD
#include "Q62_ARITHMETIC_R04.hpp"
namespace milletstoned::lot16 {
using U=unsigned long long;
struct Wide {U hi,lo;};
// Independent bit-serial shift/add, not 32-bit limb multiplication.
constexpr Wide serial_product(U a,U b){
 Wide p{},s{0,a};
 for(int i=0;i<64;++i){
 if(b&1){const U old=p.lo;p.lo+=s.lo;p.hi+=s.hi+(p.lo<old?1ULL:0ULL);}
 b>>=1;s.hi=(s.hi<<1)|(s.lo>>63);s.lo<<=1;
 }
 return p;
}
// Independent rounding implementation, including exact half ties.
constexpr bool oracle_round(U q,U rem,U den,bool neg,long long& out){
 constexpr U max=9223372036854775807ULL;
 if(q>max)return false;
 const U half=den/2;
 const bool up=rem>half||((den&1)==0&&rem==half&&(q&1)==0);
 if(up){if(q==max)return false;++q;}
 out=neg?-static_cast<long long>(q):static_cast<long long>(q);return true;
}
constexpr bool oracle_mul(long long a,long long b,long long& out){
 if(!lot15::raw_valid(a)||!lot15::raw_valid(b))return false;
 const auto p=serial_product(static_cast<U>(magnitude_r02(a)),static_cast<U>(magnitude_r02(b)));
 if(p.hi>= (1ULL<<61))return false;
 return oracle_round((p.hi<<2)|(p.lo>>62),p.lo&((1ULL<<62)-1),1ULL<<62,(a<0)!=(b<0),out);
}
constexpr bool oracle_div(long long a,long long b,long long& out){
 if(!lot15::raw_valid(a)||!lot15::raw_valid(b)||b==0)return false;
 const U x=magnitude_r02(a),d=magnitude_r02(b);
 const Wide n{x>>2,x<<62};
 U rem=0,q=0;
 for(int i=125;i>=0;--i){
 const U bit=i>=64?(n.hi>>(i-64))&1:(n.lo>>i)&1;
 rem=(rem<<1)|bit;
 if(rem>=d){rem-=d;if(i>=63)return false;q|=1ULL<<i;}
 }
 return oracle_round(q,rem,d,(a<0)!=(b<0),out);
}
}
