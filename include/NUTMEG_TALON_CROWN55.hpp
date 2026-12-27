// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_CROWN_R03.hpp"
#include "NUTMEG_TALON_PRISM.hpp"
namespace pxor::nutmeg::talon_crown55 {
namespace B=GLONASS::BIOFIZZ::CROWN_R03;
namespace P=talon_prism;
namespace L=talon_lace;
namespace A=anena;
namespace C=lrtrl4326;
using Status=P::Status;
inline constexpr usize bytes=B::wire;
static_assert(bytes==55&&B::limb==11);
// New CROWN55 API only; no implicit v7 or v4 frame reinterpretation.
constexpr Status encode(const u8* expected,usize en,u8* dst,usize cap) noexcept {
    A::head::State h{};B::BASE base{};
    if(!dst||cap!=bytes||!L::decode_gate(expected,en,h))return Status::REJECTED;
    for(usize i=0;i<32;++i)base.byte[i]=expected[(i/8)*8+7-i%8];
    const auto frame=B::encode(base);
    for(usize i=0;i<bytes;++i)dst[i]=frame.byte[i];
    return Status::PASS;
}
// Recover from any three available limbs, bind to the trusted gate, then
// perform the existing five logical ALPINE checks. Loss never waives a gate.
// Missing limb slots are not read. Caller owns readable present spans,
// trusted expected state, availability metadata and exclusive output.
constexpr Status step(const u8* expected,usize en,const u8* src,usize n,
                      u64 present,u64 permit,u8* dst,usize cap) noexcept {
    if(!src||!dst||n!=bytes||cap!=bytes||present>31||permit>1)return Status::REJECTED;
    A::head::State h{};
    if(!L::decode_gate(expected,en,h))return Status::REJECTED;
    B::FRAME f{};
    for(usize k=0;k<5;++k)if(present&(1ULL<<k))
        for(usize j=0;j<B::limb;++j)f.byte[k*B::limb+j]=src[k*B::limb+j];
    B::BASE base{},next{};
    const auto result=B::recover(f,present,base);
    if(result==B::RESULT::HOLD)return Status::HOLD;
    if(result==B::RESULT::REJECTED)return Status::REJECTED;
    if(L::head::admit(expected,en,base.byte,32)!=Status::PASS)return Status::REJECTED;
    const auto s=P::step(expected,en,base.byte,32,static_cast<unsigned>(permit),next.byte,32);
    if(s!=Status::PASS)return s;
    L::Gate tail{};
    if(h.tick==~0ULL||!L::encode_gate({h.region,h.tick+1},tail)||
       L::head::admit(tail.data(),32,next.byte,32)!=Status::PASS)return Status::REJECTED;
    const auto output=B::encode(next);
    // Independent scalar oracle for every encoded egress limb. No claim
    // of independent physical computation or durable publication.
    for(usize i=0;i<B::limb;++i){
        const u8 x=output.byte[i],y=output.byte[B::limb+i],z=output.byte[2*B::limb+i];
        if(output.byte[3*B::limb+i]!=(x^y^z)||
           output.byte[4*B::limb+i]!=(x^B::scalar(y,2)^B::scalar(z,4)))return Status::REJECTED;
    }
    for(usize i=0;i<32;++i)if(output.byte[i]!=tail[(i/8)*8+7-i%8])return Status::REJECTED;
    for(usize i=32;i<3*B::limb;++i)if(output.byte[i])return Status::REJECTED;
    for(usize i=0;i<bytes;++i)dst[i]=output.byte[i];
    return Status::PASS;
}
constexpr C::Region region{0x0123456789abcdefULL,7,5*P::T::O::BANK,P::T::O::BANK};
constexpr bool fixture(u64 mask) noexcept {
    L::Gate g{},tail{};B::FRAME f{},out{},want{};
    if(!L::encode_gate({region,0},g)||!L::encode_gate({region,1},tail)||
       encode(g.data(),32,f.byte,bytes)!=Status::PASS||
       encode(tail.data(),32,want.byte,bytes)!=Status::PASS)return false;
    u64 count=0;
    for(usize k=0;k<5;++k)if(mask&(1ULL<<k))++count;
    else for(usize j=0;j<B::limb;++j)f.byte[k*B::limb+j]=0xa5;
    const auto s=step(g.data(),32,f.byte,bytes,mask,1,out.byte,bytes);
    if(s!=(count>=3?Status::PASS:Status::HOLD))return false;
    for(usize i=0;i<bytes;++i)if(out.byte[i]!=(count>=3?want.byte[i]:0))return false;
    return true;
}
template<u64 M> struct CHECK:CHECK<M-1>{static_assert(fixture(M));};
template<> struct CHECK<0>{static_assert(fixture(0));};
static_assert(sizeof(CHECK<31>)>0);
constexpr bool negatives() noexcept {
    L::Gate g{},tail{};B::FRAME f{},out{};
    if(!L::encode_gate({region,0},g)||!L::encode_gate({region,1},tail)||
       encode(g.data(),32,f.byte,bytes)!=Status::PASS)return false;
    // Exactly three surviving limbs: a wrong but algebraically plausible
    // codeword is rejected against external expected state.
    auto bad=f;bad.byte[0]^=1;
    u8 legacy[60]{};
    if(step(g.data(),32,bad.byte,bytes,7,1,out.byte,bytes)!=Status::REJECTED||
       step(g.data(),32,f.byte,bytes,31,0,out.byte,bytes)!=Status::HOLD||
       step(tail.data(),32,f.byte,bytes,31,1,out.byte,bytes)!=Status::REJECTED||
       step(g.data(),32,f.byte,bytes-1,31,1,out.byte,bytes)!=Status::REJECTED||
       step(g.data(),32,legacy,60,31,1,out.byte,bytes)!=Status::REJECTED||
       step(g.data(),32,f.byte,bytes,32,1,out.byte,bytes)!=Status::REJECTED||
       step(g.data(),32,f.byte,bytes,31,2,out.byte,bytes)!=Status::REJECTED)return false;
    for(usize i=0;i<bytes;++i)if(out.byte[i])return false;
    // L0 and L1 absent; recover using only L2/P/Q, with overlapping output.
    return step(g.data(),32,f.byte,bytes,28,1,f.byte,bytes)==Status::PASS;
}
static_assert(negatives());
} // namespace pxor::nutmeg::talon_crown55
