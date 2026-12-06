// SPDX-License-Identifier: 0BSD
#pragma once
#include "KEYED_UNIVERSAL_CODEC.hpp"
#include "ACOG_CODEC.hpp"

// COMPRESSED C++20
// Project codec composition with one of all 32 viable ACOG layer joiners.
// ACOG configuration supplies an exact modeled size ratio while preserving
// the complete keyed receipt. This is project-local, not MPEG conformance.
namespace COMPRESSED {

using U64=KEYED_UNIVERSAL_CODEC::U64;
using SALT=KEYED_UNIVERSAL_CODEC::SALT;
using SHARED_SECRET=KEYED_UNIVERSAL_CODEC::SHARED_SECRET;
using BASE_RECEIPT=KEYED_UNIVERSAL_CODEC::RECEIPT;

struct RECEIPT final {
    BASE_RECEIPT base;
    ACOG_CODEC::JOINER acog;
    ACOG_CODEC::SIZE_WITNESS size;
    bool valid;
};

constexpr RECEIPT APPLY(unsigned ordinal,
                        UNIVERSAL_CODEC::DECODE decode,
                        UNIVERSAL_CODEC::ENCODE encode,
                        SALT salt,
                        SHARED_SECRET secret,
                        unsigned acog_ordinal=0u,
                        U64 source_units=1u) noexcept {
    const auto base=KEYED_UNIVERSAL_CODEC::APPLY(
        ordinal,decode,encode,salt,secret);
    const auto acog=ACOG_CODEC::CONFIGURE(acog_ordinal);
    const auto size=ACOG_CODEC::SIZE(source_units,acog);
    return {base,acog,size,
            ACOG_CODEC::VIABLE(acog)&&
            base.pipi_restored&&base.base_transpose};
}

struct MODEL {
    constexpr RECEIPT operator()(unsigned ordinal,
                                 UNIVERSAL_CODEC::DECODE decode,
                                 UNIVERSAL_CODEC::ENCODE encode,
                                 SALT salt,
                                 SHARED_SECRET secret,
                                 unsigned acog_ordinal=0u,
                                 U64 source_units=1u) const noexcept {
        return APPLY(ordinal,decode,encode,salt,secret,acog_ordinal,source_units);
    }
};
inline constexpr MODEL CXX20{};

constexpr bool ALL_ACOG_REGRESSION() noexcept {
    constexpr auto p=UNIVERSAL_CODEC::MEASUREMENT::PASS;
    constexpr UNIVERSAL_CODEC::DECODE d{{{p,p,p,p,p}}};
    constexpr UNIVERSAL_CODEC::ENCODE e{{{p,p,p,p,p}}};
    constexpr SALT salt{0x53414C54ULL};
    constexpr SHARED_SECRET secret{0x534543524554ULL};
    for(unsigned a=0u;a<ACOG_CODEC::ACOG::SIZE;++a) {
        const auto r=CXX20(256u,d,e,salt,secret,a,1024u);
        if(!r.valid||r.acog.formation.ordinal!=a)return false;
        if(r.base.ordinal!=256u||!r.base.pipi_restored)return false;
    }
    return true;
}
static_assert(ACOG_CODEC::ALL_32_VIABLE());
static_assert(ALL_ACOG_REGRESSION());

inline constexpr bool IS_KEYED_UNIVERSAL_CODEC_COMPOSITION=true;
inline constexpr bool ALL_32_ACOG_JOINERS_IMPLEMENTED=true;
inline constexpr bool ACOG_CONFIGURATION_MODELS_SIZE_CHANGE=true;
inline constexpr bool PRESERVES_65536_STATE_FIELD=true;
inline constexpr bool PRESERVES_PIPI_RESTORATION=true;
inline constexpr bool CLAIMS_REAL_MPEG_CONFORMANCE=false;
inline constexpr bool CLAIMS_ENTROPY_OPTIMALITY=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace COMPRESSED
