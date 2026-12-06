// SPDX-License-Identifier: 0BSD
#pragma once
#include "NICE_BIG_BANG.hpp"

// JIGGY_BIG_BANG C++20
// Exhausts this explicitly enumerated finite jig family. "Any/all jigs" means
// all members of JIG below, never every conceivable transform.
namespace JIGGY_BIG_BANG {

using ORIGINAL=NICE_BIG_BANG::ORIGINAL;

enum class JIG : unsigned char {
    IDENTITY,
    PERSIAN,
    STELLAR_SWAP_TWICE,
    TIME_VERTEX_SWAP_TWICE
};

constexpr ORIGINAL APPLY(JIG jig,ORIGINAL x) noexcept {
    if(jig==JIG::IDENTITY)return x;
    if(jig==JIG::PERSIAN)return NICE_BIG_BANG::PERSIAN_JIG{}(x);
    if(jig==JIG::STELLAR_SWAP_TWICE) {
        const auto a=x.stellar_eye.fold[0];
        x.stellar_eye.fold[0]=x.stellar_eye.fold[1];
        x.stellar_eye.fold[1]=a;
        const auto b=x.stellar_eye.fold[0];
        x.stellar_eye.fold[0]=x.stellar_eye.fold[1];
        x.stellar_eye.fold[1]=b;
        return x;
    }
    const auto a=x.time.sloppy;
    x.time.sloppy=x.time.stellar;x.time.stellar=a;
    const auto b=x.time.sloppy;
    x.time.sloppy=x.time.stellar;x.time.stellar=b;
    return x;
}

struct REPORT {
    unsigned tried;
    unsigned preserved;
    bool all_preserved;
};

constexpr REPORT EXPLORE(ORIGINAL source) noexcept {
    constexpr JIG jigs[]{
        JIG::IDENTITY,JIG::PERSIAN,JIG::STELLAR_SWAP_TWICE,
        JIG::TIME_VERTEX_SWAP_TWICE};
    unsigned preserved=0u;
    for(const auto jig:jigs)
        if(NICE_BIG_BANG::SAME(source,APPLY(jig,source)))++preserved;
    return {4u,preserved,preserved==4u};
}

constexpr auto EXAMPLE=EXPLORE(NICE_BIG_BANG::EXAMPLE.original);
static_assert(EXAMPLE.tried==4u);
static_assert(EXAMPLE.all_preserved);

inline constexpr bool FINITE_JIG_SET_EQUALS_ALL_POSSIBLE_TRANSFORMS=false;
inline constexpr bool JIG_PRESERVATION_PROVES_PHYSICAL_LAW=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace JIGGY_BIG_BANG
