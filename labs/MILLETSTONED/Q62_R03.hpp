#pragma once
// SPDX-License-Identifier: 0BSD
#include "EXACT_RATIONAL_R02.hpp"
namespace milletstoned::lot14 {
// Signed raw Q62, symmetric range [-INT64_MAX,INT64_MAX].
// Scale 2^62; exact quotient via binary long division, ties to odd.
// Reject overflow, zero denominator, INT64_MIN; no partial publication.
constexpr unsigned long long scale=1ULL<<62;
constexpr bool q62_encode(Fraction f,long long& out){
 Fraction n{};if(!normalize_r02(f,n))return false;
 using U=unsigned long long;
 const U a=static_cast<U>(magnitude_r02(n.n)),d=static_cast<U>(n.d);
 const U whole=a/d; U rem=a%d;
 if(whole>=2)return false;
 U raw=whole;
 for(int i=0;i<62;++i){
 rem*=2;raw=(raw<<1)|(rem>=d?1ULL:0ULL);
 if(rem>=d)rem-=d;
 }
 // 2*rem cannot overflow unsigned 64-bit for d<=INT64_MAX.
 const U twice=rem*2;
 if(twice>d||(twice==d&&(raw&1ULL)==0)){
 if(raw==static_cast<U>(rational_max))return false;
 ++raw;
 }
 const auto signed_raw=static_cast<long long>(raw);
 out=n.n<0?-signed_raw:signed_raw;return true;
}
constexpr bool q62_decode(long long raw,Fraction& out){
 return normalize_r02({raw,static_cast<long long>(scale)},out);
}
}
