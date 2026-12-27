// SPDX-License-Identifier: 0BSD
// NUTMEG anena-R02: pure freestanding component, NOT the Win32 CLI or entry point.
// Reuse the canonical implementation; no OS authority or ABI emulation.
#define SWE_NUTMEG_ELF_CORE 1
#include "main.hpp"

#include "NUTMEG_ANENA.hpp"
#if !defined(__riscv) || !defined(__ELF__) || !defined(__riscv_xlen) || !defined(__BYTE_ORDER__)
#error NUTMEG WSxS requires explicit RISC-V ELF target
#endif
#if (defined(SWE_NUTMEG_LR32) + defined(SWE_NUTMEG_RTL64) + defined(SWE_NUTMEG_RV64LE_BRIDGE)) != 1
#error Select exactly one NUTMEG profile
#endif
#if defined(SWE_NUTMEG_LR32)
static_assert(__riscv_xlen==32 && sizeof(pxor::usize)==4);
static_assert(__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__);
#elif defined(SWE_NUTMEG_RTL64)
static_assert(__riscv_xlen==64 && sizeof(pxor::usize)==8);
static_assert(__BYTE_ORDER__==__ORDER_BIG_ENDIAN__);
#elif defined(SWE_NUTMEG_RV64LE_BRIDGE)
// Independent LE execution target; ALPINE wire codec stays explicitly BE64.
// This profile is NOT the RTL64 big-endian ELF target.
static_assert(__riscv_xlen==64 && sizeof(pxor::usize)==8);
static_assert(__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__);
#endif

extern "C" unsigned nutmeg_transform(pxor::u8* data,pxor::usize size) noexcept {
    if(!data && size) return 0u;
    pxor::nutmeg::fastpi::transform(data,size);
    return 1u;
}
extern "C" unsigned nutmeg_observe(const pxor::u8* data,pxor::usize size,
                                     pxor::u8 fill,pxor::u64* witness) noexcept {
    if(!witness || (!data && size)) return 0u;
    const auto r=pxor::nutmeg::fastpi::r03::observe(data,size,fill);
    *witness=r.witness;
    return r.valid?1u:0u;
}
extern "C" unsigned nutmeg_flywheel(unsigned packed,unsigned spindle,
                                      unsigned candidate) noexcept {
    using namespace pxor::nutmeg::flywheel;
    if(candidate>2u) return invalid;
    return move(packed,spindle,static_cast<Digit>(candidate));
}
extern "C" unsigned nutmeg_shortestpi(unsigned packed) noexcept {
    using namespace pxor::nutmeg::shortestpi;
    return static_cast<unsigned>(sigmasigmasigmasigmasigma(packed));
}

extern "C" unsigned nutmeg_wsxs_chorus(unsigned route,const pxor::u8* src,
        pxor::usize n,pxor::u8* dst,pxor::usize capacity) noexcept {
    using namespace pxor::nutmeg::wsxs;
    return static_cast<unsigned>(chorus(static_cast<Route>(route),src,n,dst,capacity));
}

extern "C" unsigned nutmeg_lrtrl4326(unsigned route,const pxor::u8* src,
        pxor::usize n,pxor::u8* dst,pxor::usize capacity) noexcept {
    using namespace pxor::nutmeg::lrtrl4326;
    return static_cast<unsigned>(migrate(static_cast<Route>(route),src,n,dst,capacity));
}

extern "C" unsigned nutmeg_anena_step(const pxor::u8* trusted,pxor::usize hn,
        const pxor::u8* frame,pxor::usize fn,unsigned permit,
        pxor::u8* dst,pxor::usize capacity) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::anena::maestro::step(
        trusted,hn,frame,fn,permit,dst,capacity));
}
