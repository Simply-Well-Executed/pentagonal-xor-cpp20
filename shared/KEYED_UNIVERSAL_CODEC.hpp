// SPDX-License-Identifier: 0BSD
#pragma once
#include "UNIVERSAL_CODEC.hpp"
#include "PRIMAGON_FIELD_65536.hpp"

// KEYED_UNIVERSAL_CODEC C++20
//
// Extends UNIVERSAL_CODEC with three deliberately separate concepts:
//  1. SALT: public auxiliary input. In real cryptography a salt is random,
//     normally unique, and not a shared secret.
//  2. DIFFERING: project transform inspired by video frame/block differencing.
//     Here it compares neighboring 8-bit coordinates and alternates orientation
//     on a 256x256 checkerboard.
//  3. SHARED_SECRET: secret input supplied by both endpoints.
//
// SECURITY BOUNDARY:
// This file is a deterministic project model and audit seam. Its mixer is NOT
// a cryptographic hash, KDF, TLS key schedule, cipher, MAC, or HTTPS implementation.
// Do not use it to protect passwords, credentials, network traffic, or secrets.
namespace KEYED_UNIVERSAL_CODEC {

using U64=unsigned long long;
using BASE=UNIVERSAL_CODEC::WITNESS;
using MEASUREMENT=UNIVERSAL_CODEC::MEASUREMENT;
using ALARM=UNIVERSAL_CODEC::ALARM;

struct SALT { U64 value; };
struct SHARED_SECRET { U64 value; };
struct KEY { U64 value; };

constexpr U64 ROTL(U64 x,unsigned r) noexcept {
    r&=63u;
    return r==0u?x:(x<<r)|(x>>(64u-r));
}

// Non-cryptographic deterministic mixer for model/test use only.
constexpr U64 MODEL_MIX(U64 x) noexcept {
    x^=x>>30u;x*=0xBF58476D1CE4E5B9ULL;
    x^=x>>27u;x*=0x94D049BB133111EBULL;
    return x^(x>>31u);
}

constexpr KEY CONCEIVE(SALT salt,SHARED_SECRET secret) noexcept {
    return {MODEL_MIX(salt.value^ROTL(secret.value,17u))};
}

struct DIFFERENCE {
    unsigned a;
    unsigned b;
    unsigned delta;
    bool checkerboard_flip;
};

constexpr DIFFERENCE DIFFERING(unsigned ordinal) noexcept {
    const auto now=PRIMAGON_FIELD_65536::UNFOLD(ordinal);
    const auto prior=PRIMAGON_FIELD_65536::UNFOLD(
        ordinal==0u?PRIMAGON_FIELD_65536::FIELD_STATES-1u:ordinal-1u);
    const bool flip=((now.a^now.b)&1u)!=0u;
    // XOR is the project-local discrete difference witness. Alternating cells
    // reverse the operand presentation; XOR itself remains symmetric.
    const unsigned forward=(now.a^prior.a)<<8u|(now.b^prior.b);
    const unsigned reverse=(now.b^prior.b)<<8u|(now.a^prior.a);
    return {now.a,now.b,flip?reverse:forward,flip};
}

struct RECEIPT {
    unsigned ordinal;
    PRIMAGON_FIELD_65536::STATE state;
    DIFFERENCE difference;
    KEY session_model_key;
    U64 keyed_witness;
    bool pipi_restored;
    bool base_transpose;
    ALARM base_status;
};

constexpr U64 KEY_WITNESS(KEY key,SALT salt,DIFFERENCE d) noexcept {
    return MODEL_MIX(key.value^ROTL(salt.value,7u)^
                     U64(d.delta)^ROTL(U64(d.a),23u)^ROTL(U64(d.b),41u));
}

constexpr RECEIPT APPLY(unsigned ordinal,
                        UNIVERSAL_CODEC::DECODE decode,
                        UNIVERSAL_CODEC::ENCODE encode,
                        SALT salt,
                        SHARED_SECRET secret) noexcept {
    const auto state=PRIMAGON_FIELD_65536::LIST(ordinal);
    const auto diff=DIFFERING(ordinal);
    const auto key=CONCEIVE(salt,secret);
    const auto base=UNIVERSAL_CODEC::MARRY(decode,encode);
    return {ordinal,state,diff,key,KEY_WITNESS(key,salt,diff),
            PRIMAGON_FIELD_65536::PIPI_RESTORES(state),
            base.transpose,base.status};
}

constexpr bool CHECKERBOARD_CONTRACT() noexcept {
    for(unsigned i=0u;i<PRIMAGON_FIELD_65536::FIELD_STATES;++i) {
        const auto x=DIFFERING(i);
        if(x.a>=256u||x.b>=256u)return false;
        if(x.checkerboard_flip!=(((x.a^x.b)&1u)!=0u))return false;
    }
    return true;
}

constexpr bool REGRESSION() noexcept {
    constexpr auto p=MEASUREMENT::PASS;
    constexpr UNIVERSAL_CODEC::DECODE d{{{p,p,p,p,p}}};
    constexpr UNIVERSAL_CODEC::ENCODE e{{{p,p,p,p,p}}};
    constexpr SALT salt{0x53414C54ULL};
    constexpr SHARED_SECRET secret{0x534543524554ULL};
    const auto first=APPLY(0u,d,e,salt,secret);
    const auto last=APPLY(65535u,d,e,salt,secret);
    return first.ordinal==0u&&last.ordinal==65535u&&
           first.pipi_restored&&last.pipi_restored&&
           first.base_transpose&&last.base_transpose&&
           first.base_status==ALARM::CALIBRATED&&
           last.base_status==ALARM::CALIBRATED&&
           first.keyed_witness!=last.keyed_witness;
}

static_assert(PRIMAGON_FIELD_65536::FIELD_STATES==65536u);
static_assert(CHECKERBOARD_CONTRACT());
static_assert(REGRESSION());

inline constexpr bool EXTENDS_UNIVERSAL_CODEC=true;
inline constexpr bool USES_ALL_65536_PRIMAGON_STATES=true;
inline constexpr bool SALT_IS_SECRET=false;
inline constexpr bool SHARED_SECRET_IS_SALT=false;
inline constexpr bool DIFFERING_IS_LITERAL_VIDEO_ANALYSIS=false;
inline constexpr bool MODEL_MIX_IS_CRYPTOGRAPHIC_HASH=false;
inline constexpr bool CONCEIVE_IS_STANDARD_KDF=false;
inline constexpr bool KEY_IS_TLS_SESSION_KEY=false;
inline constexpr bool IMPLEMENTS_TLS=false;
inline constexpr bool IMPLEMENTS_HTTPS=false;
inline constexpr bool PROVIDES_CONFIDENTIALITY=false;
inline constexpr bool PROVIDES_AUTHENTICATION=false;
inline constexpr bool PROVIDES_INTEGRITY_SECURITY=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace KEYED_UNIVERSAL_CODEC
