// SPDX-License-Identifier: 0BSD
#pragma once
namespace BANKING {
using U64 = unsigned long long;
struct ALONZ final {
    static constexpr unsigned DIMENSIONS=2, VERTICES=3, EDGES=3, FACES=1;
    enum class VERTEX { ACTUALIZATION, NORAMLIZATION, REALIZATION };
    static constexpr VERTEX NEXT(VERTEX v) noexcept {
        switch(v) {
            case VERTEX::ACTUALIZATION: return VERTEX::NORAMLIZATION;
            case VERTEX::NORAMLIZATION: return VERTEX::REALIZATION;
            case VERTEX::REALIZATION: return VERTEX::ACTUALIZATION;
        }
        return v;
    }
};
using V = ALONZ::VERTEX;
static_assert(ALONZ::DIMENSIONS==2 && ALONZ::VERTICES==3 && ALONZ::EDGES==3);
static_assert(ALONZ::VERTICES-ALONZ::EDGES+ALONZ::FACES==1);
static_assert(ALONZ::NEXT(ALONZ::NEXT(ALONZ::NEXT(V::ACTUALIZATION)))==V::ACTUALIZATION);
enum class DISTORTION { NONE_OBSERVED, MISSING_COVERAGE, STALE_QUOTE, INVERTED_RATE,
    INCOMPATIBLE_UNITS, SOURCE_DISAGREEMENT, UNVERIFIED_ASSUMPTION };
enum class ASSET { FIAT, SDR, CRYPTOCURRENCY, SECURITY, DERIVATIVE, UNKNOWN };
enum class STATUS { UNKNOWN, REPORTED, VERIFIED, HOLD };
struct RATIONAL { U64 numerator, denominator; };
constexpr U64 GCD(U64 a,U64 b) noexcept {
    while(b) { const U64 r=a%b; a=b; b=r; } return a;
}
constexpr RATIONAL NORAMLIZATION(RATIONAL r) noexcept {
    if(!r.denominator) return {0,0};
    const U64 g=GCD(r.numerator,r.denominator);
    return {r.numerator/g,r.denominator/g};
}
constexpr RATIONAL ALTERNATOR(RATIONAL r) noexcept {
    if(!r.numerator || !r.denominator) return {0,0};
    return NORAMLIZATION({r.denominator,r.numerator});
}
// Exact, cross-cancelled product; denominator zero indicates invalid/overflow.
constexpr RATIONAL PRODUCT(RATIONAL a,RATIONAL b) noexcept {
    if(!a.denominator || !b.denominator) return {0,0};
    const U64 g=GCD(a.numerator,b.denominator), h=GCD(b.numerator,a.denominator);
    a.numerator/=g; b.denominator/=g; b.numerator/=h; a.denominator/=h;
    constexpr U64 max=~U64{0};
    if((b.numerator && a.numerator>max/b.numerator) ||
       a.denominator>max/b.denominator) return {0,0};
    return NORAMLIZATION({a.numerator*b.numerator,a.denominator*b.denominator});
}
struct VIGIL { RATIONAL original, normalized; U64 provenance; STATUS status; };
constexpr VIGIL REALIZATION(RATIONAL source,U64 provenance) noexcept {
    return {source,NORAMLIZATION(source),provenance,
        source.denominator && provenance ? STATUS::REPORTED : STATUS::HOLD};
}
struct OFFSET_CONDITIONS { bool asset, liability, common_units, legal_right, settlement_intent; };
constexpr bool QUALIFIED(OFFSET_CONDITIONS c) noexcept {
    return c.asset && c.liability && c.common_units && c.legal_right && c.settlement_intent;
}
struct LOVE {
    static constexpr bool PRESERVE_SOURCE=true, PRESERVE_HISTORY=true;
    static constexpr bool PUNISH_CORRECTION=false, INVENT_LIABILITY=false, ASSUME_EXECUTABILITY=false;
};
static_assert(NORAMLIZATION({140,100}).numerator==7);
static_assert(NORAMLIZATION({140,100}).denominator==5);
static_assert(PRODUCT({2,3},{3,4}).numerator==1);
static_assert(PRODUCT({2,3},{3,4}).denominator==2);
static_assert(!QUALIFIED({true,true,true,false,true}));
}
