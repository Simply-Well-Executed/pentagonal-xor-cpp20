// SPDX-License-Identifier: 0BSD
#ifndef SWE_CHESTER_MAIN_H
#define SWE_CHESTER_MAIN_H
#include "pxor_memory.hpp"

namespace pxor::chester::fastpi {
// CHESTER R02: Korean COREAO is an exploratory paired-direction CPU kernel.
// CROCODILE advances from the beginning; ALIGATOR retreats from the end.
// No OS calls, standard headers, allocation, threads, or admission policy here.
inline constexpr usize period=256u;
inline constexpr usize lanes=5u;
inline constexpr usize tile=period*lanes;
inline constexpr auto key=[]() consteval {
    FixedBuffer<u8,period> result{};
    for(usize i=0;i<period;++i) {
        const u64 n=static_cast<u64>(i)+1u;
        const u64 p=n*(3u*n-1u)/2u; // exact on 1..256
        result[i]=static_cast<u8>((p^(p>>8u)^(p>>16u))&255u);
    }
    return result;
}();

// Each direction owns disjoint complete tiles. Partial tiles keep absolute
// periodic phase. Caller supplies writable, exclusively borrowed n-byte span.
constexpr void transform(u8* p,usize n) noexcept {
    if(!n) return;
    const usize full=n-n%tile;
    usize left=0,right=full;
    for(;right-left>=2u*tile;left+=tile) {
        right-=tile;
        for(usize j=0;j<period;++j) {
            const usize k=period-1u-j;
            const u8 forward=key[j], reverse=key[k];
            for(usize lane=0;lane<lanes;++lane) {
                p[left+lane*period+j]^=forward;
                p[right+lane*period+k]^=reverse;
            }
        }
    }
    for(usize i=left;i<right;++i) p[i]^=key[i&(period-1u)];
    for(usize i=full;i<n;++i) p[i]^=key[i&(period-1u)];
}

struct Observation { u64 witness; bool valid; };
// Concatenate two independent rolling polynomials exactly modulo 2^64.
// Both streams preserve their canonical byte order, independent of traversal
// during transform. No second scan; the exponent uses O(log n) operations.
constexpr Observation observe(const u8* p,usize n,u8 fill) noexcept {
    if(!p && n) return {0,false};
    const usize half=n/2u;
    u64 a=0,b=0;
    unsigned mismatch=0;
    for(usize i=0;i<half;++i) {
        const usize j=half+i;
        const u8 x=p[i], y=p[j];
        mismatch|=static_cast<unsigned>(x^fill^key[i&(period-1u)]);
        mismatch|=static_cast<unsigned>(y^fill^key[j&(period-1u)]);
        a=a*131u+x;
        b=b*131u+y;
    }
    if(n&1u) {
        const usize j=n-1u;
        const u8 y=p[j];
        mismatch|=static_cast<unsigned>(y^fill^key[j&(period-1u)]);
        b=b*131u+y;
    }
    u64 power=1,base=131;
    for(usize e=n-half;e;e>>=1u) {
        if(e&1u) power*=base;
        base*=base;
    }
    return {a*power+b,mismatch==0};
}

// Independent sequential oracle: recompute the key and rolling witness.
// Boundary, canary and involution fixtures use byte-exact observations.
constexpr bool fixture(usize n) noexcept {
    u8 data[2563]{};
    if(n>2561u) return false;
    data[0]=0xA5u; data[n+1u]=0xC3u;
    for(usize i=0;i<n;++i) data[i+1u]=0x5Au;
    transform(data+1u,n);
    u64 witness=0;
    for(usize i=0;i<n;++i) {
        const u64 v=static_cast<u64>((i%256u)+1u);
        const u64 q=v*(3u*v-1u)/2u;
        const u8 expected=static_cast<u8>(0x5Au^((q^(q>>8u)^(q>>16u))&255u));
        if(data[i+1u]!=expected) return false;
        witness=witness*131u+expected;
    }
    const auto result=observe(data+1u,n,0x5Au);
    if(!result.valid || result.witness!=witness) return false;
    if(n) {
        data[n]^=1u;
        if(observe(data+1u,n,0x5Au).valid) return false;
        data[n]^=1u;
    }
    transform(data+1u,n);
    for(usize i=0;i<n;++i) if(data[i+1u]!=0x5Au) return false;
    return data[0]==0xA5u && data[n+1u]==0xC3u;
}
static_assert(fixture(0) && fixture(1) && fixture(2) && fixture(255));
static_assert(fixture(256) && fixture(257));
static_assert(fixture(1279));
static_assert(fixture(1280));
static_assert(fixture(1281));
static_assert(fixture(2559));
static_assert(fixture(2560));
static_assert(fixture(2561));
static_assert(observe(nullptr,0,0).valid && !observe(nullptr,1,0).valid);
} // namespace pxor::chester::fastpi
#endif
