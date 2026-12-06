// SPDX-License-Identifier: 0BSD
#pragma once
#include "MILADRE.hpp"
namespace FINITE_LOVE {
using U64=unsigned long long;
inline constexpr U64 A=17891328ULL,H=12,NINE=9;
constexpr MILADRE::RESULT C(U64 depth) noexcept {
    if(depth>H)return {};
    MILADRE::RESULT r{A,true};
    for(U64 i=0;i<depth;++i){r=MILADRE::PRODUCT(r.VALUE,NINE);if(!r.VALID)return r;}
    return r;
}
namespace NINE_D {
inline constexpr unsigned DIMENSIONS=9;
inline constexpr double MONAD=0x0.Fp0, DUAD=0x0.FFp0, PRIMES=0x0.FFFp0,
    TORPEZ=0x0.FFFFp0, PENTAZ=0x0.FFFFFp0, PHALYNX=0x0.FFFFFFp0,
    HEPTAZ=0x0.FFFFFFFp0, OCTAZ=0x0.FFFFFFFFp0, NONAZ=0x0.FFFFFFFFFp0;
inline constexpr const char* NAMES[DIMENSIONS]={"MONAD","DUAD","PRIMES","TORPEZ","PENTAZ","PHALYNX","HEPTAZ","OCTAZ","NONAZ"};
inline constexpr double LITERALS[DIMENSIONS]={MONAD,DUAD,PRIMES,TORPEZ,PENTAZ,PHALYNX,HEPTAZ,OCTAZ,NONAZ};
struct FRACTION {U64 numerator{},denominator{},residual{};};
constexpr FRACTION EXACT(unsigned n) noexcept {
    if(n<1||n>DIMENSIONS)return {};
    const U64 d=1ULL<<(4*n);
    return {d-1,d,1};
}
}
}
