// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_TALON_SAPPHIRE.hpp"
namespace pxor::nutmeg::talon162 {
namespace S=talon_sapphire;
namespace L=talon_lace;
namespace A=anena;
namespace C=lrtrl4326;
using Status=S::Status;
using State=S::State;
using Receipt=S::Receipt;
inline constexpr unsigned lanes=5, words=4, lane_bytes=32, bytes=162;
inline constexpr u8 frame_version=7;
using Bus=FixedBuffer<u8,bytes>;
static_assert(sizeof(usize)==8 && sizeof(u64)==8 && sizeof(void*)==8);
static_assert(static_cast<u8>(~0u)==255u);
static_assert(sizeof(Bus)==162 && lanes*lane_bytes+2==bytes);

// WHY: 20 LE64 words plus two framing octets; no struct padding or casts.
// Lane 0 preserves the canonical base. Lanes 1..4 are derived XOR checks,
// adapted from the supplied five-tap monolith stencil, not independent copies.
// ALPINE remains a transient BE64 gate view; LACE is word-local zippering.
constexpr u64 be64(const u8* p) noexcept {
    u64 v=0;
    for(unsigned i=0;i<8;++i) v=(v<<8)|p[i];
    return v;
}
constexpr void le64(u8* p,u64 v) noexcept {
    for(unsigned i=0;i<8;++i) p[i]=static_cast<u8>(v>>(8*i));
}
// WHY: An eight-octet cyclic window using native u64 words.
// Guard the zero-shift case so no shift by 64 occurs.
constexpr u64 window(const u64 (&base)[4],usize offset) noexcept {
    const usize at=(offset/8)%4;
    const usize shift=(offset%8)*8;
    if(!shift) return base[at];
    return (base[at]>>shift)|(base[(at+1)%4]<<(64-shift));
}
constexpr bool pack(const u8* gate,usize n,Bus& out) noexcept {
    A::head::State h{};
    if(!L::decode_gate(gate,n,h)) return false;
    Bus b{};u64 base[4]{};
    for(usize w=0;w<words;++w) {
        base[w]=be64(gate+8*w);
        le64(b.data()+8*w,base[w]);
    }
    // WHY: Five cyclic taps, lane-specific repeated octet mask.
    // A single 64-bit XOR computes eight consecutive output bytes.
    for(usize k=1;k<lanes;++k) {
        const u64 mask=0x0101010101010101ULL*(0x11ULL*k);
        for(usize w=0;w<words;++w) {
            u64 v=mask;
            for(usize t=0;t<5;++t) v^=window(base,8*w+k*t);
            le64(b.data()+k*lane_bytes+8*w,v);
        }
    }
    b[160]=frame_version;b[161]=lanes;
    out=b;return true;
}
// WHY: Scalar independent oracle uses gate byte indices, not window/pack.
constexpr u8 expected_byte(const u8* gate,usize i) noexcept {
    if(i==160) return frame_version;
    if(i==161) return static_cast<u8>(lanes);
    const usize k=i/32, j=i%32;
    if(!k) return gate[(j/8)*8+7-j%8];
    u8 v=static_cast<u8>(0x11u*k);
    for(usize t=0;t<5;++t) {
        const usize p=(j+k*t)%32;
        v^=gate[(p/8)*8+7-p%8];
    }
    return v;
}
// Independent byte oracle checks the entire frame against a trusted gate.
// Budget is comparison bytes, not CPU time or preliminary decoding work.
constexpr Receipt prove(const u8* gate,usize gn,const u8* bus,usize n,
                        u64 budget) noexcept {
    A::head::State h{};
    if(!bus||n!=bytes||!L::decode_gate(gate,gn,h)) return {State::REJECTED,0};
    unsigned checked=0;
    for(unsigned i=0;i<bytes&&checked<budget;++i) {
        const u8 want=expected_byte(gate,i);
        ++checked;
        if(bus[i]!=want) return {State::REJECTED,checked};
    }
    return {checked==bytes?State::SAPPHIRE:checked?State::TOPAZ:State::HOLD,checked};
}
constexpr Status admission(Receipt r) noexcept {
    if(r.state==State::SAPPHIRE&&r.checked==bytes) return Status::PASS;
    if(r.state==State::TOPAZ||r.state==State::HOLD) return Status::HOLD;
    return Status::REJECTED;
}
constexpr Status encode(const u8* gate,usize gn,u8* dst,usize cap) noexcept {
    Bus b{};
    if(!dst||cap!=bytes||!pack(gate,gn,b)) return Status::REJECTED;
    for(unsigned i=0;i<bytes;++i) dst[i]=b[i];
    return Status::PASS;
}
// Base-only tick: existing five-gate prism and SAPPHIRE checks remain.
// App data stays outside the 162-byte transport; no app witness here.
constexpr Status step(const u8* gate,usize gn,const u8* bus,usize n,
                      u64 permit,u8* dst,usize cap) noexcept {
    if(!dst||cap!=bytes||permit>1) return Status::REJECTED;
    const auto in=::pxor::nutmeg::talon162::admission(prove(gate,gn,bus,n,bytes));
    if(in!=Status::PASS) return in;
    A::head::State h{};
    if(!L::decode_gate(gate,gn,h)) return Status::REJECTED;
    L::Bus next{};
    const auto s=S::step(gate,gn,bus,32,static_cast<unsigned>(permit),next.data(),32);
    if(s!=Status::PASS) return s;
    L::Gate tail{};
    if(h.tick==~0ULL||!L::encode_gate({h.region,h.tick+1u},tail)) return Status::REJECTED;
    Bus staged{};
    if(!pack(tail.data(),32,staged)) return Status::REJECTED;
    for(unsigned i=0;i<32;++i) if(staged[i]!=next[i]) return Status::REJECTED;
    if(::pxor::nutmeg::talon162::admission(prove(tail.data(),32,staged.data(),bytes,bytes))!=Status::PASS)
        return Status::REJECTED;
    for(unsigned i=0;i<bytes;++i) dst[i]=staged[i];
    return Status::PASS;
}
constexpr C::Region region{0x0123456789abcdefULL,7,5*S::T::O::BANK,S::T::O::BANK};
constexpr bool layout_fixture() noexcept {
    L::Gate g{};Bus b{};
    if(!L::encode_gate({region,0},g)||!pack(g.data(),32,b)) return false;
    if(b[0]!=0xef||b[7]!=1||b[32]!=0x76||b[64]!=0x25||
       b[96]!=0x76||b[128]!=0xcb) return false;
    if(b[160]!=7||b[161]!=5) return false;
    constexpr unsigned limits[]={0,1,32,160,161,162};
    for(unsigned limit:limits) {
        const auto r=prove(g.data(),32,b.data(),bytes,limit);
        if(r.checked!=limit||r.state!=(limit==0?State::HOLD:limit==bytes?State::SAPPHIRE:State::TOPAZ))
            return false;
    }
    return true;
}
template<unsigned K> constexpr bool corrupt_fixture() noexcept {
    L::Gate g{};Bus b{};
    if(!L::encode_gate({region,0},g)||!pack(g.data(),32,b)) return false;
    // One byte per independent static_assert instantiation, eight bit flips.
    for(unsigned j=0;j<8;++j) {
        auto bad=b;bad[K]^=static_cast<u8>(1u<<j);
        if(prove(g.data(),32,bad.data(),bytes,bytes).state!=State::REJECTED) return false;
    }
    return true;
}
template<unsigned K> struct Corrupt : Corrupt<K-1> {
    static_assert(corrupt_fixture<K>());
};
template<> struct Corrupt<0> { static_assert(corrupt_fixture<0>()); };
static_assert(sizeof(Corrupt<161>)>0);
constexpr bool step_fixture() noexcept {
    L::Gate g{},tail{};Bus b{},next{};
    if(!L::encode_gate({region,0},g)||!pack(g.data(),32,b)) return false;
    const auto old=next;
    if(step(g.data(),32,b.data(),bytes,0,next.data(),bytes)!=Status::HOLD||
       step(g.data(),32,b.data(),bytes,2,next.data(),bytes)!=Status::REJECTED||
       step(g.data(),32,b.data(),161,1,next.data(),bytes)!=Status::REJECTED||
       !C::equal(old,next)) return false;
    if(step(g.data(),32,b.data(),bytes,1,b.data(),bytes)!=Status::PASS||
       !L::encode_gate({region,1},tail)) return false;
    return prove(tail.data(),32,b.data(),bytes,bytes).state==State::SAPPHIRE&&
           prove(g.data(),32,b.data(),bytes,bytes).state==State::REJECTED;
}
static_assert(layout_fixture());
static_assert(step_fixture());
} // namespace pxor::nutmeg::talon162
