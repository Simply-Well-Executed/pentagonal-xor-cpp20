// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMPRESSED.hpp"
#include "DECOMPRESSED.hpp"
#include "MEDIA_HVEC.hpp"

// MEDIA C++20
//
// UNION of four independently configurable logical media steps:
//   ENCODE -> COMPRESS -> DECOMPRESS -> DECODE
//
// Each step selects a 4-bit HVEC mask. Each HVEC type may occur at most once
// within that step, giving 16 formations per step and 16^4 == 65,536 complete
// MEDIA configurations.
//
// Project H.NUMBER is a deterministic identifier for this finite superstate.
// It is NOT an ITU-T Recommendation number and does not claim H.264/H.265/etc.
// compatibility or conformance.
namespace MEDIA {

using WORD_VECTOR=MEDIA_HVEC::WORD_VECTOR;
inline constexpr unsigned STEP_FORMATIONS=MEDIA_HVEC::FORMATIONS;
inline constexpr unsigned LOGICAL_STEPS=4u;
inline constexpr unsigned SUPERSTATE_SIZE=
    STEP_FORMATIONS*STEP_FORMATIONS*STEP_FORMATIONS*STEP_FORMATIONS;

enum class STEP : unsigned char {
    ENCODE,
    COMPRESS,
    DECOMPRESS,
    DECODE
};

struct CONFIG final {
    unsigned ordinal;
    unsigned encode_mask;
    unsigned compress_mask;
    unsigned decompress_mask;
    unsigned decode_mask;
};

constexpr CONFIG UNFOLD(unsigned ordinal) noexcept {
    const unsigned d=ordinal&0xFu; ordinal>>=4u;
    const unsigned x=ordinal&0xFu; ordinal>>=4u;
    const unsigned c=ordinal&0xFu; ordinal>>=4u;
    const unsigned e=ordinal&0xFu;
    return {(e<<12u)|(c<<8u)|(x<<4u)|d,e,c,x,d};
}

constexpr unsigned FOLD(CONFIG x) noexcept {
    return ((x.encode_mask&0xFu)<<12u)|
           ((x.compress_mask&0xFu)<<8u)|
           ((x.decompress_mask&0xFu)<<4u)|
           (x.decode_mask&0xFu);
}

struct H_NUMBER final {
    unsigned project_number;
    CONFIG configuration;
};

constexpr H_NUMBER H(unsigned ordinal) noexcept {
    const auto c=UNFOLD(ordinal&0xFFFFu);
    return {c.ordinal,c};
}

struct UNION_WITNESS final {
    H_NUMBER h;
    MEDIA_HVEC::FORMATION encode;
    MEDIA_HVEC::FORMATION compress;
    MEDIA_HVEC::FORMATION decompress;
    MEDIA_HVEC::FORMATION decode;
    bool valid;
};

constexpr UNION_WITNESS UNIONIZE(unsigned ordinal,
                                 const WORD_VECTOR& from,
                                 const WORD_VECTOR& to) noexcept {
    const auto h=H(ordinal);
    const auto e=MEDIA_HVEC::MAKE(h.configuration.encode_mask,from,to);
    const auto c=MEDIA_HVEC::MAKE(h.configuration.compress_mask,from,to);
    const auto x=MEDIA_HVEC::MAKE(h.configuration.decompress_mask,from,to);
    const auto d=MEDIA_HVEC::MAKE(h.configuration.decode_mask,from,to);
    return {h,e,c,x,d,
            FOLD(h.configuration)==h.project_number&&
            e.valid&&c.valid&&x.valid&&d.valid};
}

constexpr bool COMPLETE_SUPERSTATE() noexcept {
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};
    for(unsigned i=0u;i<SUPERSTATE_SIZE;++i) {
        const auto w=UNIONIZE(i,from,to);
        if(!w.valid||w.h.project_number!=i)return false;
    }
    return true;
}

static_assert(STEP_FORMATIONS==16u);
static_assert(SUPERSTATE_SIZE==65536u);
static_assert(H(0u).project_number==0u);
static_assert(H(264u).project_number==264u);
static_assert(H(65535u).project_number==65535u);
static_assert(COMPLETE_SUPERSTATE());

inline constexpr bool UNIONIZES_CODEC_COMPRESSOR_DECOMPRESSOR_DECODER=true;
inline constexpr bool ALL_65536_MEDIA_CONFIGURATIONS_ENUMERATED=true;
inline constexpr bool H_NUMBERS_ARE_PROJECT_LOCAL=true;
inline constexpr bool PROJECT_H264_EXISTS_AS_ORDINAL=true;
inline constexpr bool PROJECT_H264_EQUALS_ITU_H264=false;
inline constexpr bool ITU_H_SERIES_CONFORMANCE=false;
inline constexpr bool MPEG_CONFORMANCE_CLAIM=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace MEDIA
