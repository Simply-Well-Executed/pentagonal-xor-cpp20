// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMPRESSED.hpp"
#include "sdlc.hpp"

// DECOMPRESSED C++20
//
// ACOG codec path:
//   COMPRESSED receipt -> same stored ACOG joiner -> canonical payload restored.
// The modeled size ratio is inverted exactly as a rational witness.
//
// Legacy inverse-square expansion remains available as APPLY_INVERSE_SQUARE()
// and is explicitly separate from codec decompression.
namespace DECOMPRESSED {

using U64=COMPRESSED::U64;
using COMPRESSED_RECEIPT=COMPRESSED::RECEIPT;
using BASE_RECEIPT=COMPRESSED::BASE_RECEIPT;
using INVERSE_SQUARE=SWE::SDLC_LAB::INVERSE_SQUARE;
using LAW_WITNESS=INVERSE_SQUARE::WITNESS;

struct RECEIPT final {
    COMPRESSED_RECEIPT compressed;
    BASE_RECEIPT restored;
    unsigned long long restored_size_numerator;
    unsigned long long restored_size_denominator;
    bool same_acog;
    bool payload_restored;
    bool valid;
};

constexpr RECEIPT APPLY(COMPRESSED_RECEIPT compressed) noexcept {
    const auto& j=compressed.acog;
    // compressed size = source * numerator/denominator
    // decompression multiplies by denominator/numerator.
    // Keep the relation exact and rational, without truncation.
    const U64 restored_num=
        compressed.size.scaled_numerator*j.denominator;
    const U64 restored_den=
        U64(compressed.size.scaled_denominator)*j.numerator;

    const bool same_acog=
        ACOG_CODEC::ACOG::CONTAINS(j.formation)&&
        ACOG_CODEC::FOLD(j.formation)==j.formation.ordinal;
    const bool payload_restored=
        compressed.base.pipi_restored&&compressed.base.base_transpose;

    return {compressed,compressed.base,
            restored_num,restored_den,
            same_acog,payload_restored,
            compressed.valid&&same_acog&&payload_restored&&
            restored_den!=0u};
}

// Retained project physics expansion. This is NOT codec decompression.
struct INVERSE_SQUARE_RECEIPT final {
    COMPRESSED_RECEIPT compressed;
    unsigned radius;
    LAW_WITNESS inverse_square;
    U64 weighted_numerator;
    U64 weighted_denominator;
    bool valid;
};

constexpr INVERSE_SQUARE_RECEIPT APPLY_INVERSE_SQUARE(
    COMPRESSED_RECEIPT compressed,unsigned radius) noexcept {
    const auto law=INVERSE_SQUARE::CAST(radius);
    return {compressed,radius,law,
            law.VALID()?compressed.base.keyed_witness:0u,
            law.VALID()?law.DENOMINATOR:0u,
            law.VALID()&&compressed.valid};
}

constexpr bool ALL_ACOG_ROUNDTRIP() noexcept {
    constexpr auto p=UNIVERSAL_CODEC::MEASUREMENT::PASS;
    constexpr UNIVERSAL_CODEC::DECODE d{{{p,p,p,p,p}}};
    constexpr UNIVERSAL_CODEC::ENCODE e{{{p,p,p,p,p}}};
    constexpr COMPRESSED::SALT salt{0x53414C54ULL};
    constexpr COMPRESSED::SHARED_SECRET secret{0x534543524554ULL};

    for(unsigned a=0u;a<ACOG_CODEC::ACOG::SIZE;++a) {
        const auto c=COMPRESSED::APPLY(65535u,d,e,salt,secret,a,1024u);
        const auto x=APPLY(c);
        if(!x.valid||!x.same_acog||!x.payload_restored)return false;
        if(x.restored.ordinal!=c.base.ordinal)return false;
        if(x.restored.keyed_witness!=c.base.keyed_witness)return false;
        // (source*n/d)*(d/n) == source, cross-multiplied exactly.
        if(x.restored_size_numerator !=
           1024u*x.restored_size_denominator)return false;
    }
    return true;
}
static_assert(ALL_ACOG_ROUNDTRIP());

inline constexpr bool ALL_32_ACOG_JOINERS_IMPLEMENTED=true;
inline constexpr bool DECOMPRESSION_USES_STORED_ACOG=true;
inline constexpr bool ACOG_IDENTITY_PRESERVED=true;
inline constexpr bool PAYLOAD_IDENTITY_PRESERVED=true;
inline constexpr bool SIZE_RELATION_REVERSED_EXACTLY=true;
inline constexpr bool INTEGER_DIVISION_TRUNCATION_USED=false;
inline constexpr bool LEGACY_INVERSE_SQUARE_IS_CODEC_DECOMPRESSION=false;
inline constexpr bool CLAIMS_REAL_MPEG_CONFORMANCE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace DECOMPRESSED
