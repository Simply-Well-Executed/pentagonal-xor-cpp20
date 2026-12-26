// SPDX-License-Identifier: 0BSD
#ifndef SWE_PXOR_COREAO_R01_HPP
#define SWE_PXOR_COREAO_R01_HPP
#include "pentagonal_xor.hpp"

namespace pxor::coreao_r01 {
// Five disjoint 256-byte lanes; identical periodic LUT semantics.
// Caller owns valid storage of n bytes. No allocation or OS calls.
constexpr void transform(u8* p, usize n) noexcept {
    constexpr usize period=256, tile=5*period;
    const u8* const key=PENTAGONAL_LUT.data();
    usize i=0;
    for (; n-i>=tile; i+=tile) {
        for (usize j=0; j<period; ++j) {
            const u8 k=key[j];
            p[i+j]^=k;
            p[i+period+j]^=k;
            p[i+2*period+j]^=k;
            p[i+3*period+j]^=k;
            p[i+4*period+j]^=k;
        }
    }
    for (; n-i>=period; i+=period)
        for (usize j=0; j<period; ++j) p[i+j]^=key[j];
    for (usize j=0; j<n-i; ++j) p[i+j]^=key[j];
}
// Separate scalar oracle recomputes the pentagonal key rather than reading LUT.
constexpr bool verify_filled(const u8* p, usize n, u8 fill) noexcept {
    for (usize i=0; i<n; ++i) {
        const u64 x=pentagonal(static_cast<u64>((i%256)+1));
        const u8 k=static_cast<u8>((x^(x>>8)^(x>>16))&255u);
        if (p[i]!=static_cast<u8>(fill^k)) return false;
    }
    return true;
}
constexpr bool fixture(usize n) noexcept {
    u8 a[1283]{}, b[1283]{};
    if(n>1281) return false;
    for(usize i=0;i<1283;++i) a[i]=b[i]=static_cast<u8>(i*17u+3u);
    transform(a+1,n);
    fast_xor_buffer(ByteSlice{b+1,n});
    for(usize i=0;i<1283;++i) if(a[i]!=b[i]) return false;
    transform(a+1,n);
    for(usize i=0;i<1283;++i)
        if(a[i]!=static_cast<u8>(i*17u+3u)) return false;
    return true;
}
static_assert(fixture(0) && fixture(1) && fixture(7) && fixture(8));
static_assert(fixture(255) && fixture(256) && fixture(257));
static_assert(fixture(1279) && fixture(1280) && fixture(1281));
static_assert([]() constexpr {
    u8 a[257]{};
    transform(a,257);
    if(!verify_filled(a,257,0)) return false;
    a[256]^=1;
    return !verify_filled(a,257,0);
}());
}
#endif
