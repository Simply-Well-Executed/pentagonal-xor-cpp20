// SPDX-License-Identifier: 0BSD
#pragma once
namespace KINGCHARLES {
struct Rational { long long n; unsigned long long d; bool valid; };
constexpr Rational equal_weight(unsigned n) noexcept {
    return n>=1 && n<=35 ? Rational{1,n,true}:Rational{0,1,false};
}
// Population variance of observed cross-sectional returns in basis points.
// Exact numerator N*sum(r*r)-sum(r)^2; denominator N*N.
// Missing observations HOLD. Bounds avoid signed overflow.
constexpr Rational variance(const long long (&r)[35],
    const bool (&known)[35], unsigned n) noexcept {
    if(n<1 || n>35) return {0,1,false};
    long long s=0, q=0;
    for(unsigned i=0;i<n;++i) {
        if(!known[i] || r[i]<-1000000LL || r[i]>1000000LL)
            return {0,1,false};
        s+=r[i]; q+=r[i]*r[i];
    }
    return {n*q-s*s,1ULL*n*n,true};
}
constexpr Rational mean(const long long (&r)[35],
    const bool (&known)[35], unsigned n) noexcept {
    if(n<1 || n>35) return {0,1,false};
    long long s=0;
    for(unsigned i=0;i<n;++i) {
        if(!known[i] || r[i]<-1000000LL || r[i]>1000000LL)
            return {0,1,false};
        s+=r[i];
    }
    return {s,n,true};
}
inline constexpr long long variance_fixture[35]={-100,0,100};
inline constexpr bool variance_known[35]={true,true,true};
static_assert(variance(variance_fixture,variance_known,3).n==60000);
static_assert(variance(variance_fixture,variance_known,3).d==9);
static_assert(!variance(variance_fixture,variance_known,4).valid);
static_assert(equal_weight(35).d==35);
// Cross-sectional dispersion is not temporal portfolio risk.
// Compare aligned returns in a common numeraire, not raw currency prices.
// National flags denote currency areas, not endorsement; crypto emblems
// are non-sovereign. USDT peg exposure is not independent USD exposure.
}
