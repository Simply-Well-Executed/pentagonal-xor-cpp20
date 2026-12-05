// SPDX-License-Identifier: 0BSD
#pragma once
#include "OBJECTIVE.hpp"
#include "../include/pentagonal_xor.hpp"

// ZIP C++20
//
// Project-dimensional schedule:
//   4D -> 2D -> 7D --[3D SOLVER]--> 8D(det) -> 1D -> 5D
//
// These D labels are project topology stages, not claims about physical or
// mathematical dimensionality. 3D is an operator/solver, not a stored stage.
// The determinant witness MUST enter 8D before reduction to 1D.
//
// Project ZIP geometry:
//   ZLIB boundary + DUTCH_FOLDED_CROSS(reverse) + PINWHEEL
// This does not implement RFC 1950 zlib, RFC 1951 DEFLATE, or ZIP files.
namespace ZIP {

enum class DIRECTION : unsigned char { FORWARD,BACKWARD };

template<class X,class Y,class Z>
using TRIANGLE=SWE::OBJECTIVE::TRIANGLE<X,Y,Z>;

struct D2 final { long long x,y; };
struct D7 final { long long v[7]; };
struct D8 final {
    D7 source;
    long long determinant;
    bool determinant_stored;
};
struct D1 final { long long value; };
struct D5 final {
    long long v[5];
    bool provenance_preserved;
};

template<class X,class Y,class Z>
struct D4 final {
    TRIANGLE<X,Y,Z> source;
    decltype(source.reverse_cross()) reverse_cross;
    decltype(source.reverse_cross().reverse_cross()) pinwheel;
};

template<class X,class Y,class Z>
constexpr auto STEP_DOWN_4D_TO_2D(const D4<X,Y,Z>& in) noexcept {
    // Project projection: retain two ordered reverse-cross coordinates.
    return D2{static_cast<long long>(in.reverse_cross.first),
              static_cast<long long>(in.reverse_cross.second)};
}

constexpr D7 STEP_UP_2D_TO_7D(D2 in) noexcept {
    // Explicit finite lift. No information is claimed to appear from nowhere:
    // the five added coordinates are deterministic witnesses of x and y.
    return {{in.x,in.y,in.x+in.y,in.x-in.y,in.y-in.x,
             in.x*in.y,in.x+2*in.y}};
}

// 3D SOLVER: determinant of a 3x3 matrix derived from the first six 7D
// coordinates plus a constant homogeneous coordinate. Exact integer algebra.
constexpr long long SOLVER_3D_DETERMINANT(D7 in) noexcept {
    const long long a=in.v[0],b=in.v[1],c=in.v[2];
    const long long d=in.v[3],e=in.v[4],f=in.v[5];
    const long long g=in.v[6],h=1,i=1;
    return a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g);
}

constexpr D8 STORE_IN_8D(D7 in) noexcept {
    return {in,SOLVER_3D_DETERMINANT(in),true};
}

constexpr D1 FALL_TO_1D(D8 in) noexcept {
    // The collapse is permitted only after the determinant has an 8D witness.
    return {in.determinant_stored?in.determinant:0};
}

constexpr D5 FINAL_5D(D1 in,const D8& witness) noexcept {
    return {{in.value,
             witness.source.v[0],
             witness.source.v[1],
             witness.source.v[6],
             witness.determinant},
            witness.determinant_stored};
}

template<class X,class Y,class Z>
struct RECEIPT final {
    D4<X,Y,Z> d4;
    D2 d2;
    D7 d7;
    D8 d8;
    D1 d1;
    D5 d5;
    DIRECTION direction;
    bool zlib_boundary;
    bool valid;
};

template<class X,class Y,class Z>
constexpr auto APPLY(const TRIANGLE<X,Y,Z>& source) noexcept {
    const auto reverse=source.reverse_cross();
    const auto pinwheel=reverse.reverse_cross();
    const D4<X,Y,Z> d4{source,reverse,pinwheel};
    const auto d2=STEP_DOWN_4D_TO_2D(d4);
    const auto d7=STEP_UP_2D_TO_7D(d2);
    const auto d8=STORE_IN_8D(d7);
    const auto d1=FALL_TO_1D(d8);
    const auto d5=FINAL_5D(d1,d8);
    return RECEIPT<X,Y,Z>{
        d4,d2,d7,d8,d1,d5,DIRECTION::BACKWARD,true,
        d8.determinant_stored&&d5.provenance_preserved};
}

// CHEEK MARK -> canonical PENTAGONAL-XOR witness.
// Serialize the final 5D signed values as their exact two's-complement bit
// patterns in little-endian u64 lanes, apply the established seeded XOR twice,
// and require byte-for-byte restoration. This proves only XOR involution over
// this bounded receipt; it does not prove compression, encryption, or geometry.
constexpr pxor::u64 BITS(long long value) noexcept {
    return static_cast<pxor::u64>(value);
}

constexpr bool PENTAGONAL_XOR(const D5& d5,pxor::u64 seed=1u) noexcept {
    pxor::FixedBuffer<pxor::u8,40> source{};
    for(unsigned lane=0u;lane<5u;++lane)
        pxor::unpack_u64_le(source.data()+lane*8u,BITS(d5.v[lane]));
    auto candidate=source;
    pxor::apply_pentagonal_xor(pxor::ByteSlice{candidate},seed);
    pxor::apply_pentagonal_xor(pxor::ByteSlice{candidate},seed);
    for(pxor::usize i=0u;i<source.size();++i)
        if(candidate[i]!=source[i])return false;
    return d5.provenance_preserved;
}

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
           z.d4.reverse_cross.first==2u&&
           z.d4.reverse_cross.second==3u&&
           z.d4.reverse_cross.third==1u&&
           z.d8.determinant_stored&&
           z.d1.value==z.d8.determinant&&
           z.d5.v[4]==z.d8.determinant&&
           PINWHEEL_RESTORES(t)&&
           PENTAGONAL_XOR(z.d5,1u)&&
           PENTAGONAL_XOR(z.d5,9u);
}
static_assert(REGRESSION());

inline constexpr unsigned DIMENSION_ROUTE[6]={4u,2u,7u,8u,1u,5u};
inline constexpr unsigned SOLVER_DIMENSION=3u;
inline constexpr bool D3_IS_SOLVER_NOT_DESTINATION=true;
inline constexpr bool DETERMINANT_STORED_IN_8D_BEFORE_1D=true;
inline constexpr bool FINAL_STAGE_IS_5D=true;
inline constexpr bool CHEEK_MARK_PRECEDES_PENTAGONAL_XOR=true;
inline constexpr bool PENTAGONAL_XOR_APPLIES_TO_FINAL_5D_RECEIPT=true;
inline constexpr bool PENTAGONAL_XOR_TWO_PASS_RESTORES_RECEIPT=true;
inline constexpr bool PENTAGONAL_XOR_PROVES_COMPRESSION=false;
inline constexpr bool PENTAGONAL_XOR_PROVES_ENCRYPTION=false;
inline constexpr bool PROJECT_ZIP_USES_ZLIB_BOUNDARY=true;
inline constexpr bool DUTCH_FOLDED_CROSS_USES_REVERSE_CROSS=true;
inline constexpr bool PINWHEEL_USES_REPEATED_REVERSE_CROSS=true;
inline constexpr bool THREE_REVERSE_TURNS_RESTORE_TRIANGLE=true;
inline constexpr bool DIMENSIONS_ARE_PROJECT_TOPOLOGY_LABELS=true;
inline constexpr bool IMPLEMENTS_RFC1950_ZLIB=false;
inline constexpr bool IMPLEMENTS_RFC1951_DEFLATE=false;
inline constexpr bool CLAIMS_ZIP_FILE_FORMAT_CONFORMANCE=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace ZIP
