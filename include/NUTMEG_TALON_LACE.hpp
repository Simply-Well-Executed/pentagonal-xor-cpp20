// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_TALON_ALPINE.hpp"

namespace pxor::nutmeg::talon_lace {
namespace T=talon32;
namespace A=anena;
namespace C=lrtrl4326;
using Status=T::Status;
inline constexpr u8 version=4;
using Bus=T::Base;
using Gate=FixedBuffer<u8,32>;
using Application=T::Extended;

// Four pairs of LE32 limbs on the SUPINE bus. Each pair crosses through
// CHORUS into one BE64 ALPINE gate word; the inverse closes the knot.
// No global reversal, physical bus change, or extra persistent base bytes.
constexpr void cross(const u8* src,u8* dst) noexcept {
    for(unsigned w=0;w<4;++w) {
        wsxs::Stream pair{};
        for(unsigned i=0;i<8;++i) pair[i]=src[8*w+i];
        const auto folded=wsxs::flutter(pair);
        for(unsigned i=0;i<8;++i) dst[8*w+i]=folded[i];
    }
}
constexpr bool encode_gate(A::head::State h,Gate& out) noexcept {
    T::Base old{};
    if(!T::encode(h,old)) return false;
    Gate g{};
    for(unsigned i=0;i<32;++i) g[i]=old[i];
    g[24]=version;
    out=g;return true;
}
constexpr bool decode_gate(const u8* src,usize n,A::head::State& h) noexcept {
    if(!src||n!=32||src[24]!=version) return false;
    T::Base old{};
    for(unsigned i=0;i<32;++i) old[i]=src[i];
    old[24]=static_cast<u8>(T::version);
    return T::decode(old.data(),32,h);
}
constexpr bool encode_bus(A::head::State h,Bus& out) noexcept {
    Gate g{};if(!encode_gate(h,g)) return false;
    Bus b{};cross(g.data(),b.data());out=b;return true;
}
constexpr bool decode_bus(const u8* src,usize n,A::head::State& h) noexcept {
    if(!src||n!=32) return false;
    Gate g{};cross(src,g.data());
    return decode_gate(g.data(),32,h);
}
// A gate view is a representation only. Caller must independently
// establish the expected gate; generating it from untrusted bus data
// does not authenticate the bus.
constexpr Status view(const u8* bus,usize n,u8* dst,usize cap) noexcept {
    A::head::State h{};Gate g{};
    if(!dst||cap!=32||!decode_bus(bus,n,h)||!encode_gate(h,g))
        return Status::REJECTED;
    for(unsigned i=0;i<32;++i) dst[i]=g[i];
    return Status::PASS;
}
constexpr Status from_legacy(const u8* src,usize n,u8* dst,usize cap) noexcept {
    A::head::State h{};Bus b{};
    if(!dst||cap!=32||!T::decode(src,n,h)||!encode_bus(h,b))
        return Status::REJECTED;
    for(unsigned i=0;i<32;++i) dst[i]=b[i];
    return Status::PASS;
}
namespace head {
constexpr Status admit(const u8* expected,usize en,const u8* bus,usize n) noexcept {
    A::head::State h{},v{};Gate g{};
    if(!decode_gate(expected,en,h)||!decode_bus(bus,n,v)||
       !T::T::same_head(h,v)||!encode_gate(v,g)) return Status::REJECTED;
    for(unsigned i=0;i<32;++i) if(g[i]!=expected[i]) return Status::REJECTED;
    return Status::PASS;
}
} // namespace head
namespace maestro {
// Two gate checks bracket the SUPINE bus. HEAD checks the externally
// expected ingress state; TAIL checks the exact successor before publishing.
// Application extension stays LE32; no application witness on base-only ticks.
constexpr Status step(const u8* expected,usize en,const u8* bus,usize n,
                      unsigned permit,u8* dst,usize cap) noexcept {
    if(!dst||(n!=32&&n!=48)||cap!=n||
       head::admit(expected,en,bus,32)!=Status::PASS) return Status::REJECTED;
    A::head::State h{};if(!decode_gate(expected,en,h)) return Status::REJECTED;
    T::Base old{};if(!T::encode(h,old)) return Status::REJECTED;
    Application input{},output{},staged{};
    for(unsigned i=0;i<32;++i) input[i]=old[i];
    for(usize i=32;i<n;++i) input[i]=bus[i];
    const auto route=n==32?T::Route::BASE_TICK:T::Route::FLUTTER;
    const auto status=T::convert(route,old.data(),32,input.data(),n,permit,output.data(),n);
    if(status!=Status::PASS) return status;
    A::head::State next{};
    if(h.tick==~0ULL||!T::decode(output.data(),32,next)||
       !T::T::same_head(next,{h.region,h.tick+1u})) return Status::REJECTED;
    Bus b{};Gate tail{};
    if(!encode_bus(next,b)||!encode_gate({h.region,h.tick+1u},tail)||
       head::admit(tail.data(),32,b.data(),32)!=Status::PASS) return Status::REJECTED;
    for(unsigned i=0;i<32;++i) staged[i]=b[i];
    for(usize i=32;i<n;++i) {
        if(output[i]!=input[i]) return Status::REJECTED;
        staged[i]=output[i];
    }
    for(usize i=0;i<n;++i) dst[i]=staged[i];
    return Status::PASS;
}
} // namespace maestro
constexpr bool fixtures() noexcept {
    const C::Region r{0x0123456789abcdefULL,7,5*T::O::BANK,T::O::BANK};
    const A::head::State h{r,0};
    Gate g{},tail{};Bus b{},back{},next{};
    if(!encode_gate(h,g)||!encode_bus(h,b)) return false;
    if(g[0]!=1||g[7]!=0xef||b[0]!=0xef||b[7]!=1||
       b[24]!=255||b[28]!=5||b[31]!=4||g[24]!=4||g[27]!=5) return false;
    cross(g.data(),back.data());
    if(!C::equal(b,back)||view(b.data(),32,tail.data(),32)!=Status::PASS||
       !C::equal(g,tail)||head::admit(g.data(),32,b.data(),32)!=Status::PASS)
        return false;
    A::head::State wrong{};
    if(decode_bus(g.data(),32,wrong)||decode_gate(b.data(),32,wrong)) return false;
    auto corrupt=b;corrupt[0]^=1u;
    if(head::admit(g.data(),32,corrupt.data(),32)!=Status::REJECTED) return false;
    if(maestro::step(g.data(),32,b.data(),32,1,next.data(),32)!=Status::PASS||
       !encode_gate({r,1},tail)||head::admit(tail.data(),32,next.data(),32)!=Status::PASS)
        return false;
    const auto keep=next;
    if(maestro::step(g.data(),32,b.data(),32,0,next.data(),32)!=Status::HOLD||
       maestro::step(g.data(),32,next.data(),32,1,next.data(),32)!=Status::REJECTED||
       maestro::step(g.data(),32,b.data(),32,2,next.data(),32)!=Status::REJECTED||
       !C::equal(next,keep)) return false;
    C::Common c{};c.region=r;
    for(unsigned i=0;i<4;++i) if(C::pair(r,i,c.pairs[i])!=C::Status::PASS) return false;
    Application ext{},out{};
    if(!T::encode_extended(h,c,ext)) return false;
    for(unsigned i=0;i<32;++i) ext[i]=b[i];
    if(maestro::step(g.data(),32,ext.data(),48,1,out.data(),48)!=Status::PASS) return false;
    for(unsigned i=0;i<32;++i) if(out[i]!=next[i]) return false;
    for(unsigned i=32;i<48;++i) if(out[i]!=ext[i]) return false;
    if(maestro::step(g.data(),32,ext.data(),48,1,ext.data(),48)!=Status::PASS||
       !C::equal(ext,out)) return false;
    T::Base legacy{};
    return T::encode(h,legacy)&&from_legacy(legacy.data(),32,back.data(),32)==Status::PASS&&C::equal(b,back);
}
static_assert(fixtures(),"TALON SUPINE bus ALPINE gate lace");
} // namespace pxor::nutmeg::talon_lace
