// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_BREBAKING_LADDERDI.hpp"
// RAMEN/LADDERDI/DIVISION/1: original unsigned fraction is never reduced.
// Caller-owned outputs; no floating point, no dynamic allocation.
// Not constant-time; not a cryptographic primitive.
namespace BOOLEANSTAR::CALCI::BREBAKING::RAMEN {
enum class STATE:unsigned {INVALID,EXACT,CONTRADICTED};
template<unsigned N>
constexpr bool ZERO(const U64 (&a)[N]) noexcept {
    for(unsigned i=0;i<N;++i)if(a[i])return false;
    return true;
}
template<unsigned N>
constexpr int COMPARE(const U64 (&a)[N],const U64 (&b)[N]) noexcept {
    for(unsigned i=N;i!=0;--i){
        if(a[i-1]<b[i-1])return -1;
        if(a[i-1]>b[i-1])return 1;
    }
    return 0;
}
template<unsigned N>
constexpr bool SHIFT_IN(U64 (&a)[N],bool bit) noexcept {
    bool carry=bit;
    for(unsigned i=0;i<N;++i){
        bool next=(a[i]>>63)!=0;
        a[i]=(a[i]<<1)|U64(carry);
        carry=next;
    }
    return carry;
}
// Distinct output buffers; neither may alias either input.
// Reject before writing. Inputs stay available for exact fraction custody.
template<unsigned N>
[[nodiscard]] constexpr STATE DIVIDE(
    const U64 (&numerator)[N],const U64 (&denominator)[N],
    U64 (&quotient)[N],U64 (&remainder)[N]) noexcept {
    static_assert(N>=1&&N<=MAX_LIMBS);
    if(&quotient==&remainder||&quotient==&numerator||&quotient==&denominator||
       &remainder==&numerator||&remainder==&denominator||ZERO(denominator))
        return STATE::INVALID;
    U64 q[N]{},r[N]{};
    for(unsigned k=64*N;k!=0;--k){
        unsigned bit=k-1;
        bool high=SHIFT_IN(r,((numerator[bit/64]>>(bit%64))&1)!=0);
        if(high||COMPARE(r,denominator)>=0){
            bool borrow=LADDERDI_SUB(r,denominator,r);
            // The extra high bit must exactly cancel the low-limb borrow.
            if(borrow!=high)return STATE::CONTRADICTED;
            q[bit/64]|=1ULL<<(bit%64);
        }
        if(COMPARE(r,denominator)>=0)return STATE::CONTRADICTED;
    }
    for(unsigned i=0;i<N;++i){quotient[i]=q[i];remainder[i]=r[i];}
    return STATE::EXACT;
}
constexpr bool KNOWN_ANSWER() noexcept {
    U64 n[2]{31,0},d[2]{4,0},q[2]{},r[2]{};
    if(DIVIDE(n,d,q,r)!=STATE::EXACT)return false;
    return q[0]==7&&!q[1]&&r[0]==3&&!r[1]&&n[0]==31&&d[0]==4;
}
static_assert(KNOWN_ANSWER());
}
