// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLAY.hpp"

// ENCODING C++20
//
// Two independent reversible ZIPPERS are joined by a third project-local
// join token I. I identifies the composite zipper and carries the two zipper
// modes required for self-describing decode. It is not anatomy and is not
// automatically the mathematical imaginary unit.
//
// ENCODE stores only joined data + I metadata. DECODE reconstructs the four
// original lanes from that encoded receipt alone.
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
                out.zipped[2u*i]=a.value[i];
                out.zipped[2u*i+1u]=b.value[i];
                break;
            case MODE::BABA:
                out.zipped[2u*i]=b.value[i];
                out.zipped[2u*i+1u]=a.value[i];
                break;
            case MODE::AABB: {
                const unsigned pair=(i/2u)*4u,within=i%2u;
                out.zipped[pair+within]=a.value[i];
                out.zipped[pair+2u+within]=b.value[i];
                break;
            }
            case MODE::BBAA: {
                const unsigned pair=(i/2u)*4u,within=i%2u;
                out.zipped[pair+within]=b.value[i];
                out.zipped[pair+2u+within]=a.value[i];
                break;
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
                out.a.value[i]=z.zipped[2u*i];
                out.b.value[i]=z.zipped[2u*i+1u];
                break;
            case MODE::BABA:
                out.b.value[i]=z.zipped[2u*i];
                out.a.value[i]=z.zipped[2u*i+1u];
                break;
            case MODE::AABB: {
                const unsigned pair=(i/2u)*4u,within=i%2u;
                out.a.value[i]=z.zipped[pair+within];
                out.b.value[i]=z.zipped[pair+2u+within];
                break;
            }
            case MODE::BBAA: {
                const unsigned pair=(i/2u)*4u,within=i%2u;
                out.b.value[i]=z.zipped[pair+within];
                out.a.value[i]=z.zipped[pair+2u+within];
                break;
            }
        }
    }
    return out;
}

// I is the self-description of the third zipper.
struct I final {
    MODE left_mode;
    MODE right_mode;
    bool provenance_preserved;
};

template<unsigned N>
struct ENCODED final {
    unsigned joined[4u*N];
    I i;
};

template<unsigned N>
constexpr ENCODED<N> ENCODE(LANES<N> a,LANES<N> b,
                            LANES<N> c,LANES<N> d,
                            MODE left_mode,MODE right_mode) noexcept {
    const auto left=ZIP(a,b,left_mode);
    const auto right=ZIP(c,d,right_mode);
    ENCODED<N> out{{},{left_mode,right_mode,true}};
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
    I i;
    bool valid;
};

template<unsigned N>
constexpr DECODED<N> DECODE(const ENCODED<N>& encoded) noexcept {
    ZIPPER<N> left{{},encoded.i.left_mode};
    ZIPPER<N> right{{},encoded.i.right_mode};
    for(unsigned n=0u;n<2u*N;++n) {
        left.zipped[n]=encoded.joined[2u*n];
        right.zipped[n]=encoded.joined[2u*n+1u];
    }
    return {UNZIP(left),UNZIP(right),encoded.i,
            encoded.i.provenance_preserved};
}

template<unsigned N>
constexpr bool SAME(LANES<N> a,LANES<N> b) noexcept {
    for(unsigned i=0u;i<N;++i)if(a.value[i]!=b.value[i])return false;
    return true;
}

constexpr bool REGRESSION() noexcept {
    constexpr LANES<4> a{{1u,2u,3u,4u}};
    constexpr LANES<4> b{{5u,6u,7u,8u}};
    constexpr LANES<4> c{{9u,10u,11u,12u}};
    constexpr LANES<4> d{{13u,14u,15u,16u}};
    for(unsigned lm=0u;lm<MODES;++lm)
        for(unsigned rm=0u;rm<MODES;++rm) {
            const auto encoded=ENCODE(
                a,b,c,d,static_cast<MODE>(lm),static_cast<MODE>(rm));
            const auto decoded=DECODE(encoded);
            if(!decoded.valid||
               !SAME(decoded.left.a,a)||!SAME(decoded.left.b,b)||
               !SAME(decoded.right.a,c)||!SAME(decoded.right.b,d))
                return false;
        }
    return true;
}
static_assert(REGRESSION());

inline constexpr unsigned TWO_ZIPPER_FORMATIONS=MODES*MODES;
inline constexpr bool THIRD_ZIPPER_TOKEN_IS_I=true;
inline constexpr bool I_IS_SELF_DESCRIBING_JOIN_METADATA=true;
inline constexpr bool I_IS_ANATOMY=false;
inline constexpr bool I_IS_MATHEMATICAL_IMAGINARY_UNIT=false;
inline constexpr bool DECODE_REQUIRES_ORIGINAL_ZIPPER_OBJECTS=false;
inline constexpr bool DECODE_OPERATES_FROM_ENCODED_RECEIPT_ALONE=true;
inline constexpr bool ALL_16_TWO_ZIPPER_MODE_PAIRS_TESTED=true;
inline constexpr bool ENCODE_DECODE_PRESERVES_LANES=true;
inline constexpr bool JOIN_MERGES_IDENTITIES=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace ENCODING
