// SPDX-License-Identifier: 0BSD
#pragma once
#include "STAR.hpp"

// PLAY C++20
//
// PLAY traverses the established STAR topology over a selected MEDIA
// configuration. It is a deterministic project simulation, not a media-player
// implementation and not MPEG/ITU conformance.
namespace PLAY {

using WORD_VECTOR=MEDIA::WORD_VECTOR;

struct RECEIPT final {
    STAR::MODEL star;
    MEDIA::UNION_WITNESS media;
    bool complementary_pairs_present;
    bool airgap_preserved;
    bool played;
};

constexpr RECEIPT APPLY(unsigned media_ordinal,
                        const WORD_VECTOR& from,
                        const WORD_VECTOR& to) noexcept {
    const auto star=STAR::FORMALIZE();
    const auto media=MEDIA::UNIONIZE(media_ordinal,from,to);
    const bool pairs=
        star.pair[0].first==STAR::STAGE::ENCODE&&
        star.pair[0].second==STAR::STAGE::DECODE&&
        star.pair[1].first==STAR::STAGE::COMPRESS&&
        star.pair[1].second==STAR::STAGE::DECOMPRESS;
    const bool gap=star.airgap.outer_null&&star.airgap.inner_null;
    return {star,media,pairs,gap,
            star.star&&media.valid&&pairs&&gap};
}

constexpr bool REGRESSION() noexcept {
    constexpr WORD_VECTOR from{{1u,2u,3u,4u,5u,6u}};
    constexpr WORD_VECTOR to{{6u,5u,4u,3u,2u,1u}};
    const auto first=APPLY(0u,from,to);
    const auto h264=APPLY(264u,from,to);
    const auto last=APPLY(65535u,from,to);
    return first.played&&h264.played&&last.played&&
           first.media.h.project_number==0u&&
           h264.media.h.project_number==264u&&
           last.media.h.project_number==65535u;
}
static_assert(REGRESSION());

inline constexpr bool USES_STAR=true;
inline constexpr bool USES_MEDIA_SUPERSTATE=true;
inline constexpr bool PRESERVES_NULL_OF_NULL_AIRGAP=true;
inline constexpr bool PRESERVES_COMPLEMENTARY_PAIRS=true;
inline constexpr bool IS_REAL_MEDIA_PLAYER=false;
inline constexpr bool MPEG_CONFORMANCE_CLAIM=false;
inline constexpr bool ITU_H_SERIES_CONFORMANCE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace PLAY
