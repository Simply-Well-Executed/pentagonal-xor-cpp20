// SPDX-License-Identifier: 0BSD
#include "NUTMEG_BIOFIZZ_OSI.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error BIOFIZZ OSI R01 requires native AMD64 MSVC
#endif
extern "C" pxor::u64 nutmeg_biofizz_osi_convert(pxor::u64 route,
    const pxor::u8* gate,pxor::usize gn,const pxor::u8* src,pxor::usize n,
    pxor::u64 present,pxor::u8* dst,pxor::usize cap) noexcept {
    return static_cast<pxor::u64>(pxor::nutmeg::biofizz_osi::convert(
        route,gate,gn,src,n,present,dst,cap));
}
