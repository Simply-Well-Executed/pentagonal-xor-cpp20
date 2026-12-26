// SPDX-License-Identifier: 0BSD
// NUTMEG TALON-R07: pure freestanding component, NOT the Win32 CLI or entry point.
// Reuse the canonical implementation; no OS authority or ABI emulation.
#define SWE_NUTMEG_ELF_CORE 1
#include "main.hpp"

#include "NUTMEG_TALON162.hpp"
// Active profiles: native AMD64 MSVC or experimental RV64LE object.
// Older LR32 and RTL64 protocols are preserved at their pinned snapshots.
#if defined(_MSC_VER) && defined(_M_X64) && !defined(__clang__)
static_assert(sizeof(pxor::usize)==8 && sizeof(void*)==8);
#elif defined(__riscv) && defined(__ELF__) && defined(SWE_NUTMEG_LRTRL4326)
static_assert(__riscv_xlen==64 && sizeof(pxor::usize)==8);
static_assert(__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__);
#else
#error TALON R07 requires MSVC AMD64 or experimental LRTRL4326 RV64LE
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

extern "C" unsigned nutmeg_talon(unsigned route,const pxor::u8* trusted,pxor::usize hn,
        const pxor::u8* src,pxor::usize n,unsigned permit,pxor::u8* dst,pxor::usize cap) noexcept {
    using namespace pxor::nutmeg::talon;
    return static_cast<unsigned>(convert(static_cast<Route>(route),trusted,hn,src,n,permit,dst,cap));
}
extern "C" unsigned nutmeg_talon_checkpoint(const pxor::u8* src,pxor::usize n,
        pxor::u64 stream,pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon::checkpoint(src,n,stream,dst,cap));
}

extern "C" unsigned nutmeg_talon_verify(const pxor::u8* observed,pxor::usize n,
        const pxor::u8* expected,pxor::usize en,pxor::u64 stream,unsigned packed) noexcept {
    namespace J=GLONASS::J3W5LA;
    if(packed>=243u) return static_cast<unsigned>(J::STATUS::REJECTED);
    J::EVIDENCE e{};
    for(unsigned i=0;i<5;++i) {
        e.lane[i]=static_cast<J::WITNESS>(packed%3u);packed/=3u;
    }
    return static_cast<unsigned>(pxor::nutmeg::talon::verify(observed,n,expected,en,stream,e));
}

extern "C" unsigned nutmeg_talon32_head(const pxor::u8* trusted,pxor::usize n,
        pxor::u8* dst,pxor::usize cap) noexcept {
    namespace T=pxor::nutmeg::talon32;
    T::A::head::State h{}; T::Base b{};
    if(!dst||cap!=T::base_bytes||!T::A::head::decode(trusted,n,h)||!T::encode(h,b))
        return static_cast<unsigned>(T::Status::REJECTED);
    for(unsigned i=0;i<T::base_bytes;++i) dst[i]=b[i];
    return static_cast<unsigned>(T::Status::PASS);
}
extern "C" unsigned nutmeg_talon32(unsigned route,const pxor::u8* trusted,pxor::usize tn,
        const pxor::u8* src,pxor::usize n,unsigned permit,pxor::u8* dst,pxor::usize cap) noexcept {
    using namespace pxor::nutmeg::talon32;
    return static_cast<unsigned>(convert(static_cast<Route>(route),trusted,tn,src,n,permit,dst,cap));
}
extern "C" unsigned nutmeg_talon32_checkpoint(const pxor::u8* src,pxor::usize n,
        pxor::u64 stream,pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon32::checkpoint(src,n,stream,dst,cap));
}
extern "C" unsigned nutmeg_talon32_verify(const pxor::u8* observed,pxor::usize n,
        const pxor::u8* expected,pxor::usize en,pxor::u64 stream,unsigned packed) noexcept {
    namespace J=GLONASS::J3W5LA;
    if(packed>=243u) return static_cast<unsigned>(J::STATUS::REJECTED);
    J::EVIDENCE e{};
    for(unsigned i=0;i<5;++i) {
        e.lane[i]=static_cast<J::WITNESS>(packed%3u);packed/=3u;
    }
    return static_cast<unsigned>(pxor::nutmeg::talon32::verify(observed,n,expected,en,stream,e));
}

extern "C" unsigned nutmeg_alpine_head(const pxor::u8* trusted,pxor::usize n,
        pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon_alpine::head::orient(trusted,n,dst,cap));
}
extern "C" unsigned nutmeg_alpine_maestro(const pxor::u8* trusted,pxor::usize tn,
        const pxor::u8* src,pxor::usize n,unsigned permit,pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon_alpine::maestro::step(trusted,tn,src,n,permit,dst,cap));
}

// Historical v4 compatibility exports; active 162-byte API below.
// Historical R04/R05 export nutmeg_supine_bus remains in its pinned adapter.
extern "C" unsigned nutmeg_sapphire_bus(const pxor::u8* legacy,pxor::usize n,
        pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon_lace::from_legacy(legacy,n,dst,cap));
}
extern "C" unsigned nutmeg_alpine_gate(const pxor::u8* bus,pxor::usize n,
        pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon_lace::view(bus,n,dst,cap));
}
extern "C" unsigned nutmeg_prism_step(const pxor::u8* expected,pxor::usize en,
        const pxor::u8* bus,pxor::usize n,unsigned permit,pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon_sapphire::step(expected,en,bus,n,permit,dst,cap));
}

extern "C" unsigned nutmeg_sapphire_prove(const pxor::u8* expected,pxor::usize en,
        const pxor::u8* bus,pxor::usize n,unsigned budget) noexcept {
    return static_cast<unsigned>(pxor::nutmeg::talon_sapphire::prove(expected,en,bus,n,budget).state);
}

extern "C" pxor::u64 nutmeg_sapphire162_encode(const pxor::u8* gate,pxor::usize gn,
        pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<pxor::u64>(pxor::nutmeg::talon162::encode(gate,gn,dst,cap));
}
extern "C" pxor::u64 nutmeg_sapphire162_prove(const pxor::u8* gate,pxor::usize gn,
        const pxor::u8* bus,pxor::usize n,pxor::u64 budget) noexcept {
    return static_cast<pxor::u64>(pxor::nutmeg::talon162::prove(gate,gn,bus,n,budget).state);
}
extern "C" pxor::u64 nutmeg_sapphire162_step(const pxor::u8* gate,pxor::usize gn,
        const pxor::u8* bus,pxor::usize n,pxor::u64 permit,pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<pxor::u64>(pxor::nutmeg::talon162::step(gate,gn,bus,n,permit,dst,cap));
}
