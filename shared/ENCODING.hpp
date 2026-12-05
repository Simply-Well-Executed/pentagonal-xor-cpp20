// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLAY.hpp"

// ENCODING C++20
//
// Two independent reversible ZIPPERS can be joined by a third composite
// zipper, project-locally named VAGINA. The name is a topology metaphor only;
// this model makes no anatomical or biological claim.
//
// Each zipper preserves lane identity and records its interleave mode.
// VAGINA joins the two zipper receipts without flattening provenance.
namespace ENCODING {

enum class MODE : unsigned char {
    ABAB,   // A0 B0 A1 B1 ...
    BABA,   // B0 A0 B1 A1 ...
    AABB,   // pairwise A then B
    BBAA    // pairwise B then A
};
inline constexpr unsigned MODES=4u;

template<unsigned N>
struct LANES final {
    unsigned value[N];
};

template<unsigned N>
struct ZIPPER final {
    LANES<N> a;
    LANES<N> b;
    unsigned zipped[2u*N];
    MODE mode;
    bool reversible;
};

template<unsigned N>
constexpr ZIPPER<N> ZIP(LANES<N> a,LANES<N> b,MODE mode) noexcept {
    ZIPPER<N> out{a,b,{},mode,true};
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
                const unsigned pair=(i/2u)*4u;
                const unsigned within=i%2u;
                out.zipped[pair+within]=a.value[i];
                out.zipped[pair+2u+within]=b.value[i];
                break;
            }
            case MODE::BBAA: {
                const unsigned pair=(i/2u)*4u;
                const unsigned within=i%2u;
                out.zipped[pair+within]=b.value[i];
                out.zipped[pair+2u+within]=a.value[i];
                break;
            }
        }
    }
    return out;
}

template<unsigned N>
struct UNZIPPED final {
    LANES<N> a;
    LANES<N> b;
};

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

template<unsigned N>
constexpr bool SAME(LANES<N> a,LANES<N> b) noexcept {
    for(unsigned i=0u;i<N;++i)if(a.value[i]!=b.value[i])return false;
    return true;
}

template<unsigned N>
struct VAGINA final {
    ZIPPER<N> zipper_left;
    ZIPPER<N> zipper_right;
    unsigned joined[4u*N];
    bool provenance_preserved;
};

template<unsigned N>
constexpr VAGINA<N> JOIN(ZIPPER<N> left,ZIPPER<N> right) noexcept {
    VAGINA<N> out{left,right,{},true};
    // Third zipper interleaves the already-zipped receipts.
    for(unsigned i=0u;i<2u*N;++i) {
        out.joined[2u*i]=left.zipped[i];
        out.joined[2u*i+1u]=right.zipped[i];
    }
    return out;
}

template<unsigned N>
struct DECODED final {
    UNZIPPED<N> left;
    UNZIPPED<N> right;
    bool valid;
};

template<unsigned N>
constexpr DECODED<N> DECODE(const VAGINA<N>& v) noexcept {
    auto l=v.zipper_left;
    auto r=v.zipper_right;
    // Recover both third-zipper lanes first, then unzip each original zipper.
    for(unsigned i=0u;i<2u*N;++i) {
        l.zipped[i]=v.joined[2u*i];
        r.zipped[i]=v.joined[2u*i+1u];
    }
    const auto left=UNZIP(l);
    const auto right=UNZIP(r);
    return {left,right,
            SAME(left.a,v.zipper_left.a)&&SAME(left.b,v.zipper_left.b)&&
            SAME(right.a,v.zipper_right.a)&&SAME(right.b,v.zipper_right.b)};
}

constexpr bool REGRESSION() noexcept {
    constexpr LANES<4> a{{1u,2u,3u,4u}};
    constexpr LANES<4> b{{5u,6u,7u,8u}};
    constexpr LANES<4> c{{9u,10u,11u,12u}};
    constexpr LANES<4> d{{13u,14u,15u,16u}};
    for(unsigned lm=0u;lm<MODES;++lm)
        for(unsigned rm=0u;rm<MODES;++rm) {
            const auto left=ZIP(a,b,static_cast<MODE>(lm));
            const auto right=ZIP(c,d,static_cast<MODE>(rm));
            const auto vagina=JOIN(left,right);
            const auto decoded=DECODE(vagina);
            if(!decoded.valid)return false;
        }
    return true;
}
static_assert(REGRESSION());

inline constexpr unsigned TWO_ZIPPER_FORMATIONS=MODES*MODES;
inline constexpr bool THIRD_ZIPPER_IS_VAGINA=true;
inline constexpr bool VAGINA_IS_PROJECT_TOPOLOGY_METAPHOR=true;
inline constexpr bool VAGINA_IS_ANATOMY_MODEL=false;
inline constexpr bool ALL_16_TWO_ZIPPER_MODE_PAIRS_TESTED=true;
inline constexpr bool ENCODE_DECODE_PRESERVES_LANES=true;
inline constexpr bool JOIN_MERGES_IDENTITIES=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace ENCODING
