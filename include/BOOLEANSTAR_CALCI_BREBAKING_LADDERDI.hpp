// SPDX-License-Identifier: 0BSD
#pragma once
// BREBAKING/LADDERDI/1: unsigned exact limb arithmetic.
// Little-endian limb and byte order, 1..16 limbs. Caller-owned storage.
// Carry/borrow is part of the result, not a discardable overflow flag.
namespace BOOLEANSTAR::CALCI::BREBAKING {
using U64=unsigned long long;
using BYTE=unsigned char;
static_assert(sizeof(U64)==8 && U64(-1)==0xffffffffffffffffULL);
static_assert(BYTE(255)==255 && BYTE(256)==0);
inline constexpr U64 MAX=~0ULL;
inline constexpr unsigned MAX_LIMBS=16;
[[nodiscard]] constexpr bool ADD64(U64 a,U64 b,U64& out) noexcept {
    out=a+b;return out<a;
}
[[nodiscard]] constexpr bool SUB64(U64 a,U64 b,U64& out) noexcept {
    out=a-b;return a<b;
}
constexpr void TX64(U64 source,BYTE (&bus)[8]) noexcept {
    for(unsigned i=0;i<8;++i)bus[i]=BYTE(source>>(8*i));
}
constexpr U64 RX64(const BYTE (&bus)[8]) noexcept {
    U64 r=0;for(unsigned i=0;i<8;++i)r|=U64(bus[i])<<(8*i);return r;
}
template<unsigned N>
constexpr void TX(const U64 (&source)[N],BYTE (&bus)[8*N]) noexcept {
    static_assert(N>=1&&N<=MAX_LIMBS);
    for(unsigned i=0;i<N;++i)for(unsigned j=0;j<8;++j)
        bus[8*i+j]=BYTE(source[i]>>(8*j));
}
template<unsigned N>
constexpr void RX(const BYTE (&bus)[8*N],U64 (&out)[N]) noexcept {
    static_assert(N>=1&&N<=MAX_LIMBS);
    for(unsigned i=0;i<N;++i){
        U64 r=0;for(unsigned j=0;j<8;++j)r|=U64(bus[8*i+j])<<(8*j);
        out[i]=r;
    }
}
template<unsigned N>
[[nodiscard]] constexpr bool LADDERDI_ADD(const U64 (&a)[N],const U64 (&b)[N],U64 (&out)[N]) noexcept {
    static_assert(N>=1&&N<=MAX_LIMBS);
    bool carry=false;
    for(unsigned i=0;i<N;++i){
        U64 first=0,second=0;
        bool c1=ADD64(a[i],b[i],first);
        bool c2=ADD64(first,U64(carry),second);
        out[i]=second;carry=c1||c2;
    }
    return carry;
}
template<unsigned N>
[[nodiscard]] constexpr bool LADDERDI_SUB(const U64 (&a)[N],const U64 (&b)[N],U64 (&out)[N]) noexcept {
    static_assert(N>=1&&N<=MAX_LIMBS);
    bool borrow=false;
    for(unsigned i=0;i<N;++i){
        U64 first=0,second=0;
        bool b1=SUB64(a[i],b[i],first);
        bool b2=SUB64(first,U64(borrow),second);
        out[i]=second;borrow=b1||b2;
    }
    return borrow;
}
// Exact widening addition: the N+1th limb explicitly retains carry.
template<unsigned N>
constexpr void LADDERDI_WIDE_ADD(const U64 (&a)[N],const U64 (&b)[N],U64 (&out)[N+1]) noexcept {
    static_assert(N>=1&&N<=MAX_LIMBS);
    U64 low[N]{};
    bool carry=LADDERDI_ADD(a,b,low);
    for(unsigned i=0;i<N;++i)out[i]=low[i];
    out[N]=U64(carry);
}
constexpr bool QUALIFY() noexcept {
    BYTE bus[8]{};TX64(MAX,bus);
    if(RX64(bus)!=MAX)return false;
    U64 a[2]{MAX,MAX},b[2]{1,0},out[2]{},wide[3]{};
    if(!LADDERDI_ADD(a,b,out)||out[0]||out[1])return false;
    LADDERDI_WIDE_ADD(a,b,wide);
    if(wide[0]||wide[1]||wide[2]!=1)return false;
    if(!LADDERDI_SUB(out,b,out)||out[0]!=MAX||out[1]!=MAX)return false;
    return true;
}
static_assert(QUALIFY());
}
