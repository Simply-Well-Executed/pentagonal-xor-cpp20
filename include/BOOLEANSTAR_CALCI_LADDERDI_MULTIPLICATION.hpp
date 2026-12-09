// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_BREBAKING_LADDERDI.hpp"
// LADDERDI/MULTIPLY/1: unsigned, little-endian, full widening product.
// No native 128-bit extension, allocation, floating point or narrowing loss.
// Not a constant-time cryptographic primitive.
namespace BOOLEANSTAR::CALCI::BREBAKING::PRODUCT {
enum class STATE:unsigned {EXACT,CONTRADICTED};
inline constexpr U64 MASK32=0xffffffffULL;
// Radix 2^32 schoolbook multiplication. Each inner accumulator is bounded:
// (B-1)^2 + (B-1) + (B-1) = B^2-1, B=2^32.
template<unsigned N,unsigned M>
[[nodiscard]] constexpr STATE MULTIPLY(const U64 (&a)[N],const U64 (&b)[M],
                                        U64 (&out)[N+M]) noexcept {
    static_assert(N>=1&&N<=MAX_LIMBS&&M>=1&&M<=MAX_LIMBS);
    U64 digits[2*(N+M)]{};
    for(unsigned i=0;i<2*N;++i){
        U64 x=(a[i/2]>>(32*(i%2)))&MASK32;
        U64 carry=0;
        for(unsigned j=0;j<2*M;++j){
            U64 y=(b[j/2]>>(32*(j%2)))&MASK32;
            U64 acc=x*y+digits[i+j]+carry;
            digits[i+j]=acc&MASK32;
            carry=acc>>32;
        }
        // No earlier row has reached this terminal slot.
        if(digits[i+2*M])return STATE::CONTRADICTED;
        digits[i+2*M]=carry;
    }
    for(unsigned i=0;i<N+M;++i)out[i]=digits[2*i]|(digits[2*i+1]<<32);
    return STATE::EXACT;
}
// Canonical transport covers products as well as operand widths.
template<unsigned N>
constexpr void TX_PRODUCT(const U64 (&source)[N],BYTE (&bus)[8*N]) noexcept {
    static_assert(N>=2&&N<=2*MAX_LIMBS);
    for(unsigned i=0;i<N;++i)for(unsigned j=0;j<8;++j)
        bus[8*i+j]=BYTE(source[i]>>(8*j));
}
template<unsigned N>
constexpr void RX_PRODUCT(const BYTE (&bus)[8*N],U64 (&out)[N]) noexcept {
    static_assert(N>=2&&N<=2*MAX_LIMBS);
    for(unsigned i=0;i<N;++i){
        U64 r=0;for(unsigned j=0;j<8;++j)r|=U64(bus[8*i+j])<<(8*j);
        out[i]=r;
    }
}
constexpr bool KNOWN_ANSWER() noexcept {
    U64 a[1]{MAX},b[1]{MAX},p[2]{};
    if(MULTIPLY(a,b,p)!=STATE::EXACT||p[0]!=1||p[1]!=MAX-1)return false;
    U64 n[16]{},m[16]{},wide[32]{};
    for(unsigned i=0;i<16;++i)n[i]=m[i]=MAX;
    if(MULTIPLY(n,m,wide)!=STATE::EXACT||wide[0]!=1||wide[16]!=MAX-1)return false;
    for(unsigned i=1;i<16;++i)if(wide[i])return false;
    for(unsigned i=17;i<32;++i)if(wide[i]!=MAX)return false;
    return true;
}
static_assert(KNOWN_ANSWER());
}
