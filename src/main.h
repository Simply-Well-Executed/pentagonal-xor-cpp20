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

// R03 FLYWHEEL: stable spindle coordinates, movable ternary digit.
// Labels are project conventions, not physical attitude or evidence.
namespace pxor::chester::flywheel {
enum class Digit : u8 { YOKED=0, BACHED=1, YAWED=2 };
inline constexpr unsigned invalid=255u, full=121u;
constexpr unsigned weight(unsigned s) noexcept {
    return s==0?1u:s==1?3u:s==2?9u:s==3?27u:s==4?81u:0u;
}
constexpr unsigned digit(unsigned p,unsigned s) noexcept {
    const unsigned w=weight(s);
    return p<243u && w ? (p/w)%3u : invalid;
}
constexpr unsigned move(unsigned p,unsigned s,Digit candidate) noexcept {
    const unsigned old=digit(p,s), next=static_cast<unsigned>(candidate);
    if(old==invalid || next>2u) return invalid;
    const unsigned w=weight(s);
    return p-old*w+next*w;
}
constexpr bool fixture(unsigned start,unsigned end) noexcept {
    for(unsigned p=start;p<end;++p) {
        unsigned restored=0;
        for(unsigned s=0;s<5;++s) {
            const unsigned d=digit(p,s);
            if(p>=243u) {
                if(d!=invalid || move(p,s,Digit::BACHED)!=invalid) return false;
                continue;
            }
            restored+=d*weight(s);
            for(unsigned k=0;k<3;++k) {
                const unsigned q=move(p,s,static_cast<Digit>(k));
                if(digit(q,s)!=k || move(q,s,static_cast<Digit>(d))!=p) return false;
                for(unsigned t=0;t<5;++t)
                    if(t!=s && digit(q,t)!=digit(p,t)) return false;
            }
        }
        if(p<243u && restored!=p) return false;
    }
    return true;
}
static_assert(fixture(0,8));
static_assert(fixture(8,16));
static_assert(fixture(16,24));
static_assert(fixture(24,32));
static_assert(fixture(32,40));
static_assert(fixture(40,48));
static_assert(fixture(48,56));
static_assert(fixture(56,64));
static_assert(fixture(64,72));
static_assert(fixture(72,80));
static_assert(fixture(80,88));
static_assert(fixture(88,96));
static_assert(fixture(96,104));
static_assert(fixture(104,112));
static_assert(fixture(112,120));
static_assert(fixture(120,128));
static_assert(fixture(128,136));
static_assert(fixture(136,144));
static_assert(fixture(144,152));
static_assert(fixture(152,160));
static_assert(fixture(160,168));
static_assert(fixture(168,176));
static_assert(fixture(176,184));
static_assert(fixture(184,192));
static_assert(fixture(192,200));
static_assert(fixture(200,208));
static_assert(fixture(208,216));
static_assert(fixture(216,224));
static_assert(fixture(224,232));
static_assert(fixture(232,240));
static_assert(fixture(240,248));
static_assert(fixture(248,256));
static_assert(digit(full,5)==invalid && move(full,0,static_cast<Digit>(3))==invalid);
} // namespace pxor::chester::flywheel

namespace pxor::chester::fastpi::r03 {
// Four interleaved polynomial accumulators, one contiguous scan.
// Each lane advances by 131^4; merge in canonical order, modulo 2^64.
// No alignment assumptions, type punning, allocation or OS calls.
// R02 transform stays unchanged to isolate observer comparison.
constexpr Observation observe(const u8* p,usize n,u8 fill) noexcept {
    if(!p && n) return {0,false};
    constexpr u64 radix=131u, stride=radix*radix*radix*radix;
    u64 a=0,b=0,c=0,d=0;
    unsigned mismatch=0;
    usize i=0;
    for(;n-i>=4u;i+=4u) {
        const u8 x=p[i], y=p[i+1u], z=p[i+2u], w=p[i+3u];
        mismatch|=static_cast<unsigned>(x^fill^key[i&255u]);
        mismatch|=static_cast<unsigned>(y^fill^key[(i+1u)&255u]);
        mismatch|=static_cast<unsigned>(z^fill^key[(i+2u)&255u]);
        mismatch|=static_cast<unsigned>(w^fill^key[(i+3u)&255u]);
        a=a*stride+x; b=b*stride+y; c=c*stride+z; d=d*stride+w;
    }
    u64 witness=((a*radix+b)*radix+c)*radix+d;
    for(;i<n;++i) {
        const u8 x=p[i];
        mismatch|=static_cast<unsigned>(x^fill^key[i&255u]);
        witness=witness*radix+x;
    }
    return {witness,mismatch==0};
}
constexpr bool fixture(usize n) noexcept {
    u8 data[2565]{};
    if(n>2565u) return false;
    for(usize i=0;i<n;++i) {
        const u64 k=static_cast<u64>(i%256u)+1u;
        const u64 q=k*(3u*k-1u)/2u;
        data[i]=static_cast<u8>(0xA5u^((q^(q>>8u)^(q>>16u))&255u));
    }
    u64 witness=0;
    for(usize i=0;i<n;++i) witness=witness*131u+data[i];
    const auto v=observe(data,n,0xA5u);
    if(!v.valid || v.witness!=witness) return false;
    if(n) {data[n/2u]^=1u; if(observe(data,n,0xA5u).valid) return false;}
    return true;
}
static_assert(fixture(0)&&fixture(1)&&fixture(2)&&fixture(3)&&fixture(4)&&fixture(5));
static_assert(fixture(255)&&fixture(256)&&fixture(257));
static_assert(fixture(1279));
static_assert(fixture(1280));
static_assert(fixture(1281));
static_assert(fixture(2559));
static_assert(fixture(2560));
static_assert(fixture(2561));
static_assert(fixture(2562));
static_assert(fixture(2563));
static_assert(observe(nullptr,0,0).valid && !observe(nullptr,1,0).valid);
} // namespace pxor::chester::fastpi::r03

#endif
