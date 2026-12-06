// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
#include "JURTANGALER.hpp"
namespace KEY_PAIRS {
inline constexpr unsigned LEFT=2, RIGHT=2;
inline constexpr unsigned PRODUCT=LEFT*RIGHT, SUM=LEFT+RIGHT;
inline constexpr unsigned RADICAND=PRODUCT*PRODUCT;
inline constexpr unsigned SHARED_SECRET=PRODUCT;
namespace SIGNED {
inline constexpr long long POSITIVE=PRODUCT, NEGATIVE=-static_cast<long long>(SUM);
inline constexpr long long RESIDUAL=POSITIVE+NEGATIVE;
inline constexpr bool INVARIANT=COMMON_LAW::VALIDATOR<RESIDUAL==0,RADICAND==16,SHARED_SECRET==4>::VALID;
}
namespace CERTIFICATION {
using VALIDATOR=COMMON_LAW::VALIDATOR<SIGNED::INVARIANT,SIGNED::POSITIVE==-SIGNED::NEGATIVE,
    LEFT==RIGHT,PRODUCT==SUM,RADICAND==SUM*SUM>;
inline constexpr bool VALID=VALIDATOR::VALID,HOLD=VALIDATOR::HOLD;
}
static_assert(CERTIFICATION::VALID);
}
namespace SHARED_SECRET {
inline constexpr unsigned N=JURTANGALER::POLES::SEXTENTHPOLE::N;
inline constexpr unsigned PITCH_NUMERATOR=1,PITCH_DENOMINATOR=4;
inline constexpr unsigned NUMERATOR=N*PITCH_NUMERATOR,DENOMINATOR=PITCH_DENOMINATOR;
static_assert(NUMERATOR%DENOMINATOR==0);
inline constexpr unsigned LAMBDA=NUMERATOR/DENOMINATOR;
inline constexpr unsigned char BIT8=LAMBDA;
inline constexpr unsigned short BIT16=LAMBDA;
inline constexpr unsigned int BIT32=LAMBDA;
inline constexpr unsigned long long BIT64=LAMBDA;
inline constexpr unsigned long long BIT128[2]={BIT64},BIT256[4]={BIT64},
    BIT2048[32]={BIT64},BIT4096[64]={BIT64};
static_assert(sizeof(BIT8)*8==8 && sizeof(BIT16)*8==16 && sizeof(BIT32)*8==32 &&
    sizeof(BIT64)*8==64 && sizeof(BIT128)*8==128 && sizeof(BIT256)*8==256 &&
    sizeof(BIT2048)*8==2048 && sizeof(BIT4096)*8==4096);
using VALIDATOR=COMMON_LAW::VALIDATOR<KEY_PAIRS::CERTIFICATION::VALID,LAMBDA==KEY_PAIRS::SHARED_SECRET,
    BIT8==BIT16,BIT16==BIT32,BIT32==BIT64,BIT64==BIT128[0],BIT128[0]==BIT256[0],
    BIT256[0]==BIT2048[0],BIT2048[0]==BIT4096[0]>;
static_assert(VALIDATOR::VALID);
// Mathematical witness, not cryptographic key material.
}
