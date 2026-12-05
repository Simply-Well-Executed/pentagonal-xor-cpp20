// SPDX-License-Identifier: 0BSD
#pragma once
#include "KEYED_UNIVERSAL_CODEC.hpp"

// COMPRESSED C++20
// Named composition of the complete KEYED_UNIVERSAL_CODEC pipeline.
//
// "COMPRESSED" means the project model is represented through one compact,
// deterministic receipt per selected PRIMAGON state. It does NOT claim
// lossless/lossy byte compression, entropy coding, or a reduced file size.
namespace COMPRESSED {

using U64=KEYED_UNIVERSAL_CODEC::U64;
using SALT=KEYED_UNIVERSAL_CODEC::SALT;
using SHARED_SECRET=KEYED_UNIVERSAL_CODEC::SHARED_SECRET;
using RECEIPT=KEYED_UNIVERSAL_CODEC::RECEIPT;

constexpr RECEIPT APPLY(unsigned ordinal,
                        UNIVERSAL_CODEC::DECODE decode,
                        UNIVERSAL_CODEC::ENCODE encode,
                        SALT salt,
                        SHARED_SECRET secret) noexcept {
    return KEYED_UNIVERSAL_CODEC::APPLY(
        ordinal,decode,encode,salt,secret);
}

struct MODEL {
    constexpr RECEIPT operator()(unsigned ordinal,
                                 UNIVERSAL_CODEC::DECODE decode,
                                 UNIVERSAL_CODEC::ENCODE encode,
                                 SALT salt,
                                 SHARED_SECRET secret) const noexcept {
        return APPLY(ordinal,decode,encode,salt,secret);
    }
};

inline constexpr MODEL CXX20{};

constexpr bool REGRESSION() noexcept {
    constexpr auto p=UNIVERSAL_CODEC::MEASUREMENT::PASS;
    constexpr UNIVERSAL_CODEC::DECODE d{{{p,p,p,p,p}}};
    constexpr UNIVERSAL_CODEC::ENCODE e{{{p,p,p,p,p}}};
    constexpr SALT salt{0x53414C54ULL};
    constexpr SHARED_SECRET secret{0x534543524554ULL};
    const auto first=CXX20(0u,d,e,salt,secret);
    const auto last=CXX20(65535u,d,e,salt,secret);
    return first.ordinal==0u&&last.ordinal==65535u&&
           first.pipi_restored&&last.pipi_restored&&
           first.base_transpose&&last.base_transpose;
}

static_assert(PRIMAGON_FIELD_65536::FIELD_STATES==65536u);
static_assert(KEYED_UNIVERSAL_CODEC::CHECKERBOARD_CONTRACT());
static_assert(REGRESSION());

inline constexpr bool IS_KEYED_UNIVERSAL_CODEC_COMPOSITION=true;
inline constexpr bool PRESERVES_65536_STATE_FIELD=true;
inline constexpr bool PRESERVES_PIPI_RESTORATION=true;
inline constexpr bool CLAIMS_DATA_SIZE_COMPRESSION=false;
inline constexpr bool CLAIMS_ENTROPY_COMPRESSION=false;
inline constexpr bool IMPLEMENTS_TLS=false;
inline constexpr bool IMPLEMENTS_HTTPS=false;
inline constexpr bool PROVIDES_CONFIDENTIALITY=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace COMPRESSED
