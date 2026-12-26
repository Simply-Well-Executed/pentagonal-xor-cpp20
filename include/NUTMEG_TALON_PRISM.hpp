// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_TALON_LACE.hpp"

namespace pxor::nutmeg::talon_prism {
namespace L=talon_lace;
namespace T=talon32;
namespace A=anena;
namespace C=lrtrl4326;
namespace J=GLONASS::J3W5LA;
using Status=J::STATUS;
using Witness=J::WITNESS;
enum class Face:unsigned { HEAD=0, CROSS_IN=1, KERNEL=2, CROSS_OUT=3, MAESTRO=4 };

// Five ALPINE logical gates surround one SUPINE bus. A rotated football
// is a presentation of this pentagonal prism, not five different buses.
// Compare fixed-width words individually, never reverse the whole record.
constexpr bool lace_matches(const u8* bus,const u8* gate) noexcept {
    for(unsigned w=0;w<4;++w)
        for(unsigned i=0;i<8;++i)
            if(bus[8*w+i]!=gate[8*w+7-i]) return false;
    return true;
}
constexpr Status step(const u8* expected,usize en,const u8* bus,usize n,
                      unsigned permit,u8* dst,usize cap) noexcept {
    if(!dst||(n!=32&&n!=48)||cap!=n) return Status::REJECTED;
    J::EVIDENCE e{};
    A::head::State h{},next{};
    L::Gate ingress{},egress{},tail{};
    L::Bus next_bus{};
    L::Application input{},output{},staged{};

    // 1 HEAD: external expected ALPINE state binds the SUPINE ingress.
    if(L::head::admit(expected,en,bus,32)!=Status::PASS||
       !L::decode_gate(expected,en,h)) return Status::REJECTED;
    e.lane[0]=Witness::VERIFIED;

    // 2 CROSS_IN: independent byte-position oracle checks the lace fold.
    if(L::view(bus,32,ingress.data(),32)!=Status::PASS||
       !lace_matches(bus,ingress.data())) return Status::REJECTED;
    for(unsigned i=0;i<32;++i) if(ingress[i]!=expected[i]) return Status::REJECTED;
    e.lane[1]=Witness::VERIFIED;

    // 3 KERNEL: existing bounded TALON logic. Legacy BE representation is
    // private scratch, never the SUPINE bus. No application witness for base.
    T::Base old{};
    if(!T::encode(h,old)) return Status::REJECTED;
    for(unsigned i=0;i<32;++i) input[i]=old[i];
    for(usize i=32;i<n;++i) input[i]=bus[i];
    const auto route=n==32?T::Route::BASE_TICK:T::Route::FLUTTER;
    const auto status=T::convert(route,old.data(),32,input.data(),n,permit,output.data(),n);
    if(status!=Status::PASS) return status;
    if(!T::decode(output.data(),32,next)||!L::encode_gate(next,egress))
        return Status::REJECTED;
    e.lane[2]=Witness::VERIFIED;

    // 4 CROSS_OUT: inverse knot restores LE32 limbs / LE64 word ordering.
    L::cross(egress.data(),next_bus.data());
    if(!lace_matches(next_bus.data(),egress.data())) return Status::REJECTED;
    A::head::State roundtrip{};
    if(!L::decode_bus(next_bus.data(),32,roundtrip)||!T::T::same_head(next,roundtrip))
        return Status::REJECTED;
    e.lane[3]=Witness::VERIFIED;

    // 5 MAESTRO: ALPINE terminal gate binds exact next tick and region.
    if(h.tick==~0ULL||!L::encode_gate({h.region,h.tick+1u},tail)||
       L::head::admit(tail.data(),32,next_bus.data(),32)!=Status::PASS)
        return Status::REJECTED;
    for(unsigned i=0;i<32;++i) staged[i]=next_bus[i];
    for(usize i=32;i<n;++i) {
        if(output[i]!=input[i]) return Status::REJECTED;
        staged[i]=output[i];
    }
    e.lane[4]=Witness::VERIFIED;
    const auto verdict=J::PENTAGONAL_XAND(e);
    if(verdict!=Status::PASS) return verdict;
    for(usize i=0;i<n;++i) dst[i]=staged[i];
    return Status::PASS;
}
constexpr bool fixtures() noexcept {
    const C::Region r{0x0123456789abcdefULL,7,5*T::O::BANK,T::O::BANK};
    A::head::State h{r,0};
    L::Gate g{};L::Bus b{},out{},witness{};
    if(!L::encode_gate(h,g)||!L::encode_bus(h,b)) return false;
    out[0]=0xa5;const auto keep=out;
    if(step(g.data(),32,b.data(),32,0,out.data(),32)!=Status::HOLD||
       step(g.data(),32,b.data(),32,2,out.data(),32)!=Status::REJECTED||
       step(g.data(),31,b.data(),32,1,out.data(),32)!=Status::REJECTED||
       !C::equal(out,keep)) return false;
    for(unsigned tick=0;tick<4;++tick) {
        if(step(g.data(),32,b.data(),32,1,b.data(),32)!=Status::PASS||
           !L::encode_bus({r,tick+1u},witness)||!C::equal(b,witness)||
           !L::encode_gate({r,tick+1u},g)) return false;
    }
    auto bad=b;bad[0]^=1;
    if(step(g.data(),32,bad.data(),32,1,out.data(),32)!=Status::REJECTED||
       !C::equal(out,keep)) return false;
    C::Common c{};c.region=r;h.tick=4;
    for(unsigned i=0;i<4;++i) if(C::pair(r,i,c.pairs[i])!=C::Status::PASS) return false;
    L::Application ext{},expected{};
    if(!T::encode_extended(h,c,ext)) return false;
    for(unsigned i=0;i<32;++i) ext[i]=b[i];
    expected=ext;
    if(!L::encode_bus({r,5},witness)) return false;
    for(unsigned i=0;i<32;++i) expected[i]=witness[i];
    return step(g.data(),32,ext.data(),48,1,ext.data(),48)==Status::PASS&&C::equal(ext,expected);
}
static_assert(fixtures(),"TALON five-gated prism and SUPINE lace closure");
} // namespace pxor::nutmeg::talon_prism
