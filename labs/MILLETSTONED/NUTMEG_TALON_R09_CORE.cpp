// SPDX-License-Identifier: 0BSD
// Native64 CROWN55 object qualification, no entry point or external I/O.
#include "NUTMEG_TALON_CROWN55.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error CROWN R09 requires native AMD64 MSVC
#endif
namespace C=pxor::nutmeg::talon_crown55;
extern "C" pxor::u64 nutmeg_crown55_encode(const pxor::u8* gate,pxor::usize gn,
    pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<pxor::u64>(C::encode(gate,gn,dst,cap));
}
extern "C" pxor::u64 nutmeg_crown55_step(const pxor::u8* gate,pxor::usize gn,
    const pxor::u8* src,pxor::usize n,pxor::u64 present,pxor::u64 permit,
    pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<pxor::u64>(C::step(gate,gn,src,n,present,permit,dst,cap));
}
extern "C" pxor::u64 nutmeg_crown55_recover(const pxor::u8* src,pxor::usize n,
    pxor::u64 present,pxor::u8* dst,pxor::usize cap) noexcept {
    namespace B=GLONASS::BIOFIZZ::CROWN_R03;
    if(!src||!dst||n!=B::wire||cap!=32||present>31)return static_cast<pxor::u64>(B::RESULT::REJECTED);
    B::FRAME f{};B::BASE b{};
    for(pxor::usize k=0;k<5;++k)if(present&(1ULL<<k))
        for(pxor::usize j=0;j<B::limb;++j)f.byte[k*B::limb+j]=src[k*B::limb+j];
    const auto r=B::recover(f,present,b);
    if(r==B::RESULT::COMPLETE||r==B::RESULT::RECOVERED)
        for(pxor::usize j=0;j<32;++j)dst[j]=b.byte[j];
    return static_cast<pxor::u64>(r);
}
