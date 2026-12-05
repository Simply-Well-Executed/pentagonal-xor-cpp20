// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMPRESSED.hpp"
#include "sdlc.hpp"

// DECOMPRESSED C++20
// Applies the repository's exact inverse-square witness 1/r^2 to a COMPRESSED
// receipt while retaining the complete source receipt and provenance.
//
// "DECOMPRESSED" is the project name for this expansion into receipt + spatial
// inverse-square witness. It does NOT claim lossless/lossy data decompression,
// recovery of discarded information, or a physical measurement by itself.
namespace DECOMPRESSED {

using U64=COMPRESSED::U64;
using SALT=COMPRESSED::SALT;
using SHARED_SECRET=COMPRESSED::SHARED_SECRET;
using COMPRESSED_RECEIPT=COMPRESSED::RECEIPT;
using INVERSE_SQUARE=SWE::SDLC_LAB::INVERSE_SQUARE;
using LAW_WITNESS=INVERSE_SQUARE::WITNESS;

struct RECEIPT {
    COMPRESSED_RECEIPT compressed;
    unsigned radius;
    LAW_WITNESS inverse_square;
    U64 weighted_numerator;
    U64 weighted_denominator;
    bool valid;
};

constexpr RECEIPT APPLY(unsigned ordinal,
                        UNIVERSAL_CODEC::DECODE decode,
                        UNIVERSAL_CODEC::ENCODE encode,
                        SALT salt,
                        SHARED_SECRET secret,
                        unsigned radius) noexcept {
    const auto compressed=COMPRESSED::APPLY(
        ordinal,decode,encode,salt,secret);
    const auto law=INVERSE_SQUARE::CAST(radius);

    // Keep the keyed witness exact as a rational:
    // keyed_witness * (1/r^2) == keyed_witness / r^2.
    // No integer division and therefore no truncation occurs.
    return {compressed,radius,law,
            law.VALID()?compressed.keyed_witness:0u,
            law.VALID()?law.DENOMINATOR:0u,
            law.VALID()&&compressed.pipi_restored&&compressed.base_transpose};
}

struct MODEL {
    constexpr RECEIPT operator()(unsigned ordinal,
                                 UNIVERSAL_CODEC::DECODE decode,
                                 UNIVERSAL_CODEC::ENCODE encode,
                                 SALT salt,
                                 SHARED_SECRET secret,
                                 unsigned radius) const noexcept {
        return APPLY(ordinal,decode,encode,salt,secret,radius);
    }
};

inline constexpr MODEL CXX20{};

constexpr bool REGRESSION() noexcept {
    constexpr auto p=UNIVERSAL_CODEC::MEASUREMENT::PASS;
    constexpr UNIVERSAL_CODEC::DECODE d{{{p,p,p,p,p}}};
    constexpr UNIVERSAL_CODEC::ENCODE e{{{p,p,p,p,p}}};
    constexpr SALT salt{0x53414C54ULL};
    constexpr SHARED_SECRET secret{0x534543524554ULL};

    const auto r1=CXX20(0u,d,e,salt,secret,1u);
    const auto r2=CXX20(65535u,d,e,salt,secret,2u);
    const auto r9=CXX20(256u,d,e,salt,secret,9u);
    const auto r0=CXX20(0u,d,e,salt,secret,0u);

    return r1.valid&&r1.inverse_square.NUMERATOR==1u&&
           r1.inverse_square.DENOMINATOR==1u&&
           r1.weighted_numerator==r1.compressed.keyed_witness&&
           r2.valid&&r2.inverse_square.DENOMINATOR==4u&&
           r9.valid&&r9.inverse_square.DENOMINATOR==81u&&
           !r0.valid&&!r0.inverse_square.VALID()&&
           r0.weighted_denominator==0u;
}

static_assert(INVERSE_SQUARE::CAST(1u).DENOMINATOR==1u);
static_assert(INVERSE_SQUARE::CAST(2u).DENOMINATOR==4u);
static_assert(INVERSE_SQUARE::CAST(9u).DENOMINATOR==81u);
static_assert(!INVERSE_SQUARE::CAST(0u).VALID());
static_assert(REGRESSION());

inline constexpr bool EXTENDS_COMPRESSED=true;
inline constexpr bool USES_REPOSITORY_INVERSE_SQUARE=true;
inline constexpr bool INVERSE_SQUARE_IS_EXACT_RATIONAL=true;
inline constexpr bool INTEGER_DIVISION_TRUNCATION_USED=false;
inline constexpr bool PRESERVES_COMPRESSED_RECEIPT=true;
inline constexpr bool CLAIMS_DATA_DECOMPRESSION=false;
inline constexpr bool CLAIMS_INFORMATION_RECOVERY=false;
inline constexpr bool INVERSE_SQUARE_INVERTS_KEYED_CODEC=false;
inline constexpr bool IS_PHYSICAL_MEASUREMENT=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace DECOMPRESSED
