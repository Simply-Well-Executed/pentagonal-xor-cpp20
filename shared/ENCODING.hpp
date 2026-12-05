// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLAY.hpp"

// ENCODING C++20
//
// Two reversible ZIPPERS are joined through lowercase little-endian i.
// i is byte-order/index metadata for self-describing decode, not capital I,
// anatomy, or the mathematical imaginary unit.
namespace ENCODING {

enum class MODE : unsigned char { ABAB,BABA,AABB,BBAA };
inline constexpr unsigned MODES=4u;

template<unsigned N>
struct LANES final { unsigned value[N]; };

template<unsigned N>
struct ZIPPER final {
    unsigned zipped[2u*N];
    MODE mode;
};

template<unsigned N>
constexpr ZIPPER<N> ZIP(LANES<N> a,LANES<N> b,MODE mode) noexcept {
    ZIPPER<N> out{{},mode};
    for(unsigned i=0u;i<N;++i) {
        switch(mode) {
            case MODE::ABAB:
                out.zipped[2u*i]=a.value[i]; out.zipped[2u*i+1u]=b.value[i]; break;
            case MODE::BABA:
                out.zipped[2u*i]=b.value[i]; out.zipped[2u*i+1u]=a.value[i]; break;
            case MODE::AABB: {
                const unsigned p=(i/2u)*4u,w=i%2u;
                out.zipped[p+w]=a.value[i]; out.zipped[p+2u+w]=b.value[i]; break;
            }
            case MODE::BBAA: {
                const unsigned p=(i/2u)*4u,w=i%2u;
                out.zipped[p+w]=b.value[i]; out.zipped[p+2u+w]=a.value[i]; break;
            }
        }
    }
    return out;
}

template<unsigned N>
struct UNZIPPED final { LANES<N> a; LANES<N> b; };

template<unsigned N>
constexpr UNZIPPED<N> UNZIP(const ZIPPER<N>& z) noexcept {
    UNZIPPED<N> out{};
    for(unsigned i=0u;i<N;++i) {
        switch(z.mode) {
            case MODE::ABAB:
                out.a.value[i]=z.zipped[2u*i]; out.b.value[i]=z.zipped[2u*i+1u]; break;
            case MODE::BABA:
                out.b.value[i]=z.zipped[2u*i]; out.a.value[i]=z.zipped[2u*i+1u]; break;
            case MODE::AABB: {
                const unsigned p=(i/2u)*4u,w=i%2u;
                out.a.value[i]=z.zipped[p+w]; out.b.value[i]=z.zipped[p+2u+w]; break;
            }
            case MODE::BBAA: {
                const unsigned p=(i/2u)*4u,w=i%2u;
                out.b.value[i]=z.zipped[p+w]; out.a.value[i]=z.zipped[p+2u+w]; break;
            }
        }
    }
    return out;
}

// lowercase i: compact little-endian join descriptor.
// byte[0] = left zipper mode, byte[1] = right zipper mode.
struct little_endian_i final {
    unsigned char byte[2];
};

constexpr little_endian_i MAKE_i(MODE left,MODE right) noexcept {
    return {{static_cast<unsigned char>(left),
             static_cast<unsigned char>(right)}};
}
constexpr MODE LEFT(little_endian_i i) noexcept {
    return static_cast<MODE>(i.byte[0]);
}
constexpr MODE RIGHT(little_endian_i i) noexcept {
    return static_cast<MODE>(i.byte[1]);
}
constexpr bool VALID(little_endian_i i) noexcept {
    return i.byte[0]<MODES&&i.byte[1]<MODES;
}

// TYPE_cASE is the explicit case/type boundary between lowercase little-endian
// i and an uppercase presentation of the same two mode values.
// Conversion is chosen by calling TYPE_cASE; it is never implicit.
struct I final {
    MODE left_mode;
    MODE right_mode;
};

constexpr I TYPE_cASE(little_endian_i i) noexcept {
    return {LEFT(i),RIGHT(i)};
}
constexpr little_endian_i TYPE_cASE(I upper) noexcept {
    return MAKE_i(upper.left_mode,upper.right_mode);
}
constexpr bool TYPE_cASE_ROUNDTRIP(little_endian_i i) noexcept {
    const auto restored=TYPE_cASE(TYPE_cASE(i));
    return restored.byte[0]==i.byte[0]&&restored.byte[1]==i.byte[1];
}

template<unsigned N>
struct ENCODED final {
    unsigned joined[4u*N];
    little_endian_i i;
};

template<unsigned N>
constexpr ENCODED<N> ENCODE(LANES<N> a,LANES<N> b,
                            LANES<N> c,LANES<N> d,
                            MODE left_mode,MODE right_mode) noexcept {
    const auto left=ZIP(a,b,left_mode);
    const auto right=ZIP(c,d,right_mode);
    ENCODED<N> out{{},MAKE_i(left_mode,right_mode)};
    for(unsigned n=0u;n<2u*N;++n) {
        out.joined[2u*n]=left.zipped[n];
        out.joined[2u*n+1u]=right.zipped[n];
    }
    return out;
}

template<unsigned N>
struct DECODED final {
    UNZIPPED<N> left;
    UNZIPPED<N> right;
    little_endian_i i;
    bool valid;
};

template<unsigned N>
constexpr DECODED<N> DECODE(const ENCODED<N>& encoded) noexcept {
    if(!VALID(encoded.i))return {{},{},encoded.i,false};
    ZIPPER<N> left{{},LEFT(encoded.i)};
    ZIPPER<N> right{{},RIGHT(encoded.i)};
    for(unsigned n=0u;n<2u*N;++n) {
        left.zipped[n]=encoded.joined[2u*n];
        right.zipped[n]=encoded.joined[2u*n+1u];
    }
    return {UNZIP(left),UNZIP(right),encoded.i,true};
}

template<unsigned N>
constexpr bool SAME(LANES<N> a,LANES<N> b) noexcept {
    for(unsigned i=0u;i<N;++i)if(a.value[i]!=b.value[i])return false;
    return true;
}

constexpr bool REGRESSION() noexcept {
    constexpr LANES<4> a{{1u,2u,3u,4u}},b{{5u,6u,7u,8u}};
    constexpr LANES<4> c{{9u,10u,11u,12u}},d{{13u,14u,15u,16u}};
    for(unsigned lm=0u;lm<MODES;++lm)
        for(unsigned rm=0u;rm<MODES;++rm) {
            const auto e=ENCODE(a,b,c,d,static_cast<MODE>(lm),static_cast<MODE>(rm));
            const auto x=DECODE(e);
            if(!x.valid||LEFT(x.i)!=static_cast<MODE>(lm)||
               RIGHT(x.i)!=static_cast<MODE>(rm)||
               !SAME(x.left.a,a)||!SAME(x.left.b,b)||
               !SAME(x.right.a,c)||!SAME(x.right.b,d))return false;
        }
    return true;
}
static_assert(REGRESSION());
static_assert(TYPE_cASE_ROUNDTRIP(MAKE_i(MODE::ABAB,MODE::BBAA)));

inline constexpr unsigned TWO_ZIPPER_FORMATIONS=MODES*MODES;
inline constexpr bool JOIN_DESCRIPTOR_IS_LOWERCASE_i=true;
inline constexpr bool i_IS_LITTLE_ENDIAN=true;
inline constexpr bool CAPITAL_I_IS_JOIN_DESCRIPTOR=false;
inline constexpr bool CAPITAL_I_IS_TYPE_CASE_PRESENTATION=true;
inline constexpr bool TYPE_cASE_IS_EXPLICIT=true;
inline constexpr bool TYPE_cASE_IS_IMPLICIT=false;
inline constexpr bool TYPE_cASE_PRESERVES_MODE_VALUES=true;
inline constexpr bool i_IS_ANATOMY=false;
inline constexpr bool i_IS_MATHEMATICAL_IMAGINARY_UNIT=false;
inline constexpr bool DECODE_OPERATES_FROM_ENCODED_RECEIPT_ALONE=true;
inline constexpr bool ALL_16_TWO_ZIPPER_MODE_PAIRS_TESTED=true;
inline constexpr bool ENCODE_DECODE_PRESERVES_LANES=true;
inline constexpr bool JOIN_MERGES_IDENTITIES=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace ENCODING
