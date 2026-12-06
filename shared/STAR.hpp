// SPDX-License-Identifier: 0BSD
#pragma once
#include "MEDIA.hpp"
#include "../include/pentagonal_xor.hpp"

// STAR C++20
//
// Project topology:
//        PYRAMID
//           ^
//       NULL(NULL)          initial logical AIRGAP
//           v
//    INVERSE_PYRAMID
//
// The inverse pyramid formalizes the four MEDIA stages:
// ENCODE, DECOMPRESS, DECODE, COMPRESS.
// Two complementary Pentagonal-XOR chains each apply the same bounded XOR
// transform twice. The two-pass property is an XOR involution witness only;
// it does not claim that arbitrary MEDIA transforms are invertible.
namespace STAR {

using WORD_VECTOR=MEDIA::WORD_VECTOR;

enum class STAGE : unsigned char {
    ENCODE,
    DECOMPRESS,
    DECODE,
    COMPRESS
};

struct NULL_OF_NULL final {
    bool outer_null;
    bool inner_null;
};

struct PYRAMID final {
    STAGE vertex[4];
};

struct INVERSE_PYRAMID final {
    STAGE vertex[4];
};

struct COMPLEMENTARY_PAIR final {
    STAGE first;
    STAGE second;
};

struct MODEL final {
    PYRAMID pyramid;
    NULL_OF_NULL airgap;
    INVERSE_PYRAMID inverse;
    COMPLEMENTARY_PAIR pair[2];
    bool formalized;
    bool star;
};

constexpr MODEL FORMALIZE() noexcept {
    constexpr PYRAMID p{{STAGE::ENCODE,STAGE::COMPRESS,
                         STAGE::DECOMPRESS,STAGE::DECODE}};
    constexpr NULL_OF_NULL gap{true,true};
    constexpr INVERSE_PYRAMID inverse{{
        STAGE::ENCODE,STAGE::DECOMPRESS,STAGE::DECODE,STAGE::COMPRESS}};
    constexpr COMPLEMENTARY_PAIR pairs[2]{
        {STAGE::ENCODE,STAGE::DECODE},
        {STAGE::COMPRESS,STAGE::DECOMPRESS}
    };
    return {p,gap,inverse,{pairs[0],pairs[1]},true,true};
}

template<pxor::usize N>
constexpr bool PENTAGONAL_XOR_TWO_TIME_CHAIN(
    const pxor::FixedBuffer<pxor::u8,N>& source,
    pxor::u64 seed) noexcept {
    auto candidate=source;
    pxor::apply_pentagonal_xor(pxor::ByteSlice{candidate},seed);
    pxor::apply_pentagonal_xor(pxor::ByteSlice{candidate},seed);
    for(pxor::usize i=0;i<N;++i)
        if(candidate[i]!=source[i])return false;
    return true;
}

constexpr bool REGRESSION() noexcept {
    constexpr auto star=FORMALIZE();
    if(!star.airgap.outer_null||!star.airgap.inner_null||
       !star.formalized||!star.star)return false;
    if(star.inverse.vertex[0]!=STAGE::ENCODE||
       star.inverse.vertex[1]!=STAGE::DECOMPRESS||
       star.inverse.vertex[2]!=STAGE::DECODE||
       star.inverse.vertex[3]!=STAGE::COMPRESS)return false;
    pxor::FixedBuffer<pxor::u8,4> bytes{};
    bytes[0]=1u;bytes[1]=2u;bytes[2]=3u;bytes[3]=4u;
    return PENTAGONAL_XOR_TWO_TIME_CHAIN(bytes,1u)&&
           PENTAGONAL_XOR_TWO_TIME_CHAIN(bytes,9u);
}
static_assert(REGRESSION());

inline constexpr bool PYRAMID_AND_INVERSE_PYRAMID=true;
inline constexpr bool INITIAL_AIRGAP_IS_NULL_OF_NULL=true;
inline constexpr bool MEDIA_STAGES_RETAIN_IDENTITY=true;
inline constexpr bool COMPLEMENTARY_PAIRS=2u;
inline constexpr bool PENTAGONAL_XOR_APPLIED_TWICE_PER_CHAIN=true;
inline constexpr bool TWO_PASS_XOR_RESTORES_BOUNDED_PAYLOAD=true;
inline constexpr bool TWO_PASS_XOR_PROVES_MEDIA_INVERTIBLE=false;
inline constexpr bool STAR_IS_PROJECT_GEOMETRY=true;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace STAR
