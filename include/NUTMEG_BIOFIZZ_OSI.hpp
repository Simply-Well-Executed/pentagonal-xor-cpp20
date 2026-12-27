// SPDX-License-Identifier: 0BSD
#pragma once
// BIOFIZZ OSI R01: offline cross-layer representation boundary.
#include "BIOFIZZ_CROWN_R02.hpp"
#include "BIOFIZZ_CROWN_R03.hpp"
#include "NUTMEG_TALON_LACE.hpp"
namespace pxor::nutmeg::biofizz_osi {
namespace SPERM=GLONASS::BIOFIZZ::CROWN_R02;
namespace OVUM=GLONASS::BIOFIZZ::CROWN_R03;
namespace L=talon_lace;
using Status=L::Status;
enum class Route:u64 { L2_TO_L3=0,L3_TO_L2=1 };
static_assert(SPERM::wire==60&&OVUM::wire==55&&SPERM::payload==OVUM::payload);
// Project-specific profiles, not IEEE 802.3 or IP packet encoders.
// No forwarding, address mutation, TTL decrement or TALON clock advance.
template<class CodecFrame,class CodecBase,usize Limb,usize Wire>
constexpr bool valid_codeword(const CodecFrame& f,const CodecBase& b) noexcept {
    for(usize i=0;i<32;++i)if(f.byte[i]!=b.byte[i])return false;
    for(usize i=32;i<3*Limb;++i)if(f.byte[i])return false;
    for(usize i=0;i<Limb;++i){
        const u8 a=f.byte[i],d=f.byte[Limb+i],e=f.byte[2*Limb+i];
        if(f.byte[3*Limb+i]!=(a^d^e)||
           f.byte[4*Limb+i]!=(a^OVUM::scalar(d,2)^OVUM::scalar(e,4)))return false;
    }
    return sizeof(f)==Wire;
}
template<bool Up> constexpr Status transfer(const u8* gate,usize gn,
    const u8* src,usize n,u64 present,u8* dst,usize cap) noexcept {
    constexpr usize input=Up?SPERM::wire:OVUM::wire;
    constexpr usize output=Up?OVUM::wire:SPERM::wire;
    constexpr usize limb=Up?SPERM::limb:OVUM::limb;
    if(!src||!dst||n!=input||cap!=output||present>31)return Status::REJECTED;
    L::A::head::State h{};
    if(!L::decode_gate(gate,gn,h))return Status::REJECTED;
    if constexpr(Up){
        SPERM::FRAME f{};SPERM::BASE b{};OVUM::BASE next{};
        for(usize k=0;k<5;++k)if(present&(1ULL<<k))
            for(usize j=0;j<limb;++j)f.byte[k*limb+j]=src[k*limb+j];
        const auto r=SPERM::recover(f,present,b);
        if(r==SPERM::RESULT::HOLD)return Status::HOLD;
        if(r==SPERM::RESULT::REJECTED||L::head::admit(gate,gn,b.byte,32)!=Status::PASS)
            return Status::REJECTED;
        for(usize i=0;i<32;++i)next.byte[i]=b.byte[i];
        const auto out=OVUM::encode(next);
        if(!valid_codeword<OVUM::FRAME,OVUM::BASE,OVUM::limb,OVUM::wire>(out,next))
            return Status::REJECTED;
        for(usize i=0;i<output;++i)dst[i]=out.byte[i];
    }else{
        OVUM::FRAME f{};OVUM::BASE b{};SPERM::BASE next{};
        for(usize k=0;k<5;++k)if(present&(1ULL<<k))
            for(usize j=0;j<limb;++j)f.byte[k*limb+j]=src[k*limb+j];
        const auto r=OVUM::recover(f,present,b);
        if(r==OVUM::RESULT::HOLD)return Status::HOLD;
        if(r==OVUM::RESULT::REJECTED||L::head::admit(gate,gn,b.byte,32)!=Status::PASS)
            return Status::REJECTED;
        for(usize i=0;i<32;++i)next.byte[i]=b.byte[i];
        const auto out=SPERM::encode(next);
        if(!valid_codeword<SPERM::FRAME,SPERM::BASE,SPERM::limb,SPERM::wire>(out,next))
            return Status::REJECTED;
        for(usize i=0;i<output;++i)dst[i]=out.byte[i];
    }
    return Status::PASS;
}
constexpr Status convert(u64 route,const u8* gate,usize gn,const u8* src,
    usize n,u64 present,u8* dst,usize cap) noexcept {
    if(route==static_cast<u64>(Route::L2_TO_L3))return transfer<true>(gate,gn,src,n,present,dst,cap);
    if(route==static_cast<u64>(Route::L3_TO_L2))return transfer<false>(gate,gn,src,n,present,dst,cap);
    return Status::REJECTED;
}
inline constexpr L::C::Region region{0x0123456789abcdefULL,7,5*L::T::O::BANK,L::T::O::BANK};
template<bool Up> constexpr bool fixture(u64 mask) noexcept {
    L::Gate gate{};L::Bus bus{};
    if(!L::encode_gate({region,17},gate)||!L::encode_bus({region,17},bus))return false;
    SPERM::BASE a{};OVUM::BASE b{};
    for(usize i=0;i<32;++i){a.byte[i]=bus[i];b.byte[i]=bus[i];}
    auto f=SPERM::encode(a);auto p=OVUM::encode(b);
    u64 count=0;
    for(usize k=0;k<5;++k)if(mask&(1ULL<<k))++count;
    else if constexpr(Up){for(usize j=0;j<SPERM::limb;++j)f.byte[k*SPERM::limb+j]=0xa5;}
    else{for(usize j=0;j<OVUM::limb;++j)p.byte[k*OVUM::limb+j]=0xa5;}
    u8 out[60]{};for(usize i=0;i<60;++i)out[i]=0x69;
    const auto s=Up?convert(0,gate.data(),32,f.byte,60,mask,out,55):
                    convert(1,gate.data(),32,p.byte,55,mask,out,60);
    if(s!=(count>=3?Status::PASS:Status::HOLD))return false;
    for(usize i=0;i<60;++i){
        u8 want=0x69;
        if(count>=3){if constexpr(Up){if(i<55)want=p.byte[i];}else want=f.byte[i];}
        if(out[i]!=want)return false;
    }
    return true;
}
template<u64 M> struct CHECK:CHECK<M-1>{
    static_assert(fixture<true>(M));static_assert(fixture<false>(M));
};
template<> struct CHECK<0>{static_assert(fixture<true>(0));static_assert(fixture<false>(0));};
static_assert(sizeof(CHECK<31>)>0);
constexpr bool negative_and_overlap() noexcept {
    L::Gate g{},stale{};L::Bus bus{};
    if(!L::encode_gate({region,17},g)||!L::encode_gate({region,18},stale)||
       !L::encode_bus({region,17},bus))return false;
    SPERM::BASE b{};for(usize i=0;i<32;++i)b.byte[i]=bus[i];
    const auto f=SPERM::encode(b);auto bad=f;bad.byte[0]^=1;
    u8 out[60]{};
    if(convert(0,g.data(),32,bad.byte,60,7,out,55)!=Status::REJECTED||
       convert(0,stale.data(),32,f.byte,60,31,out,55)!=Status::REJECTED||
       convert(0,g.data(),32,f.byte,55,31,out,55)!=Status::REJECTED||
       convert(0,g.data(),32,f.byte,60,32,out,55)!=Status::REJECTED||
       convert(2,g.data(),32,f.byte,60,31,out,55)!=Status::REJECTED)return false;
    for(usize i=0;i<60;++i)if(out[i])return false;
    for(usize i=0;i<60;++i)out[i]=f.byte[i];
    if(convert(0,g.data(),32,out,60,28,out,55)!=Status::PASS||
       convert(1,g.data(),32,out,55,19,out,60)!=Status::PASS)return false;
    for(usize i=0;i<60;++i)if(out[i]!=f.byte[i])return false;
    return true;
}
static_assert(negative_and_overlap());
} // namespace pxor::nutmeg::biofizz_osi
