#pragma once
// SPDX-License-Identifier: 0BSD
#include "Q62_ORACLE_R05.hpp"
namespace milletstoned::lot17 {
// Exhaust all symmetric signed 8-bit raw values with 6 fractional bits.
// Embedding by 2^56 preserves the exact real input in Q62.
// Compare full Q62 production against independent wide oracle;
// additionally verify reduced-width quantization with direct small integers.
constexpr long long reduced_limit=127,reduced_scale=64;
constexpr bool small_round(long long n,long long d,long long& out){
 if(d==0)return false;
 const bool neg=(n<0)!=(d<0);if(n<0)n=-n;if(d<0)d=-d;
 auto q=n/d;const auto rem=n%d;
 if(2*rem>d||(2*rem==d&&q%2==0))++q;
 if(q>reduced_limit)return false;
 out=neg?-q:q;return true;
}
constexpr bool small_serial(long long a,long long b,bool divide,long long& out){
 if(divide&&b==0)return false;
 const bool neg=(a<0)!=(b<0);
 unsigned x=static_cast<unsigned>(a<0?-a:a),y=static_cast<unsigned>(b<0?-b:b);
 unsigned numerator=0,den=64;
 if(divide){numerator=x<<6;den=y;}
 else for(unsigned i=0;i<7;++i)if((y>>i)&1U)numerator+=x<<i;
 unsigned q=0,rem=0;
 for(int i=13;i>=0;--i){rem=(rem<<1)|((numerator>>i)&1U);if(rem>=den){rem-=den;q|=1U<<i;}}
 if(rem>den-rem||(rem==den-rem&&(q&1U)==0))++q;
 if(q>127)return false;
 out=neg?-static_cast<long long>(q):static_cast<long long>(q);return true;
}
inline bool exhaustive_reduced(){
 constexpr long long embed=1LL<<56;
 for(long long a=-127;a<=127;++a)for(long long b=-127;b<=127;++b){
 for(int op=0;op<2;++op){
 long long x=999,y=999;
 const bool p=small_round(op?a*64:a*b,op?b:64,x);
 const bool q=small_serial(a,b,op!=0,y);
 if(p!=q||x!=y)return false;
 x=y=999;
 const bool f=op?lot15::qdiv(a*embed,b*embed,x):lot15::qmul(a*embed,b*embed,x);
 const bool g=op?lot16::oracle_div(a*embed,b*embed,y):lot16::oracle_mul(a*embed,b*embed,y);
 if(f!=g||x!=y)return false;
 }
 }
 return true;
}
}
