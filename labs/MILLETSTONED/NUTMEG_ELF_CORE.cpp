// SPDX-License-Identifier: 0BSD
// NUTMEG ELF-R03: pure freestanding component, NOT the Win32 CLI or entry point.
// Reuse the canonical implementation; no OS authority or ABI emulation.
#define SWE_NUTMEG_ELF_CORE 1
#include "main.hpp"

static_assert(sizeof(pxor::usize)==8 && sizeof(pxor::u64)==8);
#if !defined(__riscv) || !defined(__riscv_xlen) || __riscv_xlen != 64 || !defined(__ELF__)
#error NUTMEG ELF-R03 requires RV64 ELF
#endif
#if !defined(__BYTE_ORDER__) || !defined(__ORDER_LITTLE_ENDIAN__) || __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error NUTMEG requires a little-endian target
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
