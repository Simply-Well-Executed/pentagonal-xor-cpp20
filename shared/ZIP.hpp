// SPDX-License-Identifier: 0BSD
#pragma once
#include "OBJECTIVE.hpp"

// ZIP C++20
//
// Project definition:
//   ZIP = ZLIB boundary + DUTCH_FOLDED_CROSS(reverse) + PINWHEEL
//
// Standards boundary:
// RFC 1950 zlib is a lossless wrapper/stream format using DEFLATE.
// RFC 1951 DEFLATE uses LZ77 + Huffman coding.
// This header does NOT implement or claim conformance with either format.
// DUTCH_FOLDED_CROSS and PINWHEEL are project-local geometry.
//
// Repo-native geometry is reused:
// OBJECTIVE::TRIANGLE::reverse_cross() supplies backwards cross traversal.
// Repeated reverse_cross() supplies the pinwheel cycle.
namespace ZIP {

enum class DIRECTION : unsigned char { FORWARD, BACKWARD };

template<class X,class Y,class Z>
using TRIANGLE=SWE::OBJECTIVE::TRIANGLE<X,Y,Z>;

template<class X,class Y,class Z>
struct RECEIPT final {
    TRIANGLE<X,Y,Z> source;
    decltype(source.reverse_cross()) dutch_folded_cross;
    decltype(source.reverse_cross().reverse_cross()) pinwheel;
    DIRECTION direction;
    unsigned turns;
    bool zlib_boundary;
    bool valid;
};

template<class X,class Y,class Z>
constexpr auto APPLY(const TRIANGLE<X,Y,Z>& source) noexcept {
    const auto reverse=source.reverse_cross();
    const auto pinwheel=reverse.reverse_cross();
    return RECEIPT<X,Y,Z>{
        source,reverse,pinwheel,DIRECTION::BACKWARD,2u,true,true};
}

// Three reverse-cross turns close the triangular pinwheel and restore the
// original ordering. This is a project topology invariant, not compression.
template<class X,class Y,class Z>
constexpr bool PINWHEEL_RESTORES(const TRIANGLE<X,Y,Z>& source) noexcept {
    const auto a=source.reverse_cross();
    const auto b=a.reverse_cross();
    const auto c=b.reverse_cross();
    return c.first==source.first&&c.second==source.second&&c.third==source.third;
}

constexpr bool REGRESSION() noexcept {
    constexpr TRIANGLE<unsigned,unsigned,unsigned> t{1u,2u,3u};
    const auto z=APPLY(t);
    return z.valid&&z.zlib_boundary&&
           z.direction==DIRECTION::BACKWARD&&
           z.dutch_folded_cross.first==2u&&
           z.dutch_folded_cross.second==3u&&
           z.dutch_folded_cross.third==1u&&
           PINWHEEL_RESTORES(t);
}
static_assert(REGRESSION());

inline constexpr bool PROJECT_ZIP_USES_ZLIB_BOUNDARY=true;
inline constexpr bool DUTCH_FOLDED_CROSS_USES_REVERSE_CROSS=true;
inline constexpr bool PINWHEEL_USES_REPEATED_REVERSE_CROSS=true;
inline constexpr bool THREE_REVERSE_TURNS_RESTORE_TRIANGLE=true;
inline constexpr bool IMPLEMENTS_RFC1950_ZLIB=false;
inline constexpr bool IMPLEMENTS_RFC1951_DEFLATE=false;
inline constexpr bool CLAIMS_ZIP_FILE_FORMAT_CONFORMANCE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace ZIP
