// SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_units.hpp"

// ISOLATED_PIPI C++20
// Pi is an isolated involution over a two-pole source. PiPi must restore SOURCE.
// This is project-local Pi notation, not multiplication by the mathematical constant pi.
namespace ISOLATED_PIPI {

using CROSS=CULTURES::CROSS_PRODUCT_MULTIPLY;
using MEASUREMENT=CULTURES::MEASUREMENT;
using ALARM=CULTURES::ALARM;

struct SOURCE {
    unsigned long long a;
    unsigned long long b;
    CROSS::POLE evidence;
};

constexpr SOURCE PI(SOURCE x) noexcept {
    const auto a=x.a;
    x.a=x.b;
    x.b=a;
    return x;
}

constexpr bool SAME_SOURCE(const SOURCE& a,const SOURCE& b) noexcept {
    if(a.a!=b.a||a.b!=b.b)return false;
    for(unsigned i=0;i<CROSS::WIDTH;++i)
        if(a.evidence.AXIS[i]!=b.evidence.AXIS[i])return false;
    return true;
}

struct RECEIPT {
    SOURCE source;
    SOURCE pi;
    SOURCE pipi;
    CROSS::PRODUCT pi_x_pipi;
    CROSS::PRODUCT pipi_x_pi;
    bool isolated;
    bool restored;
    bool transpose;
    ALARM evidence_status;
};

constexpr RECEIPT OBSERVE(SOURCE source) noexcept {
    const auto once=PI(source);
    const auto twice=PI(once);
    const auto pxpp=CROSS::CAST(once.evidence,twice.evidence);
    const auto ppxp=CROSS::CAST(twice.evidence,once.evidence);
    const bool transpose=CROSS::VERIFY_TRANSPOSE(pxpp,ppxp);
    const bool restored=SAME_SOURCE(source,twice);
    return {source,once,twice,pxpp,ppxp,true,restored,transpose,
            transpose?CROSS::EVALUATE(pxpp):ALARM::CORRECTION_REQUIRED};
}

constexpr auto P=MEASUREMENT::PASS;
constexpr SOURCE EXAMPLE{17,29,{{P,P,P,P,P}}};
constexpr auto EXAMPLE_RECEIPT=OBSERVE(EXAMPLE);
static_assert(EXAMPLE_RECEIPT.isolated);
static_assert(EXAMPLE_RECEIPT.restored);
static_assert(EXAMPLE_RECEIPT.transpose);
static_assert(EXAMPLE_RECEIPT.evidence_status==ALARM::CALIBRATED);

inline constexpr bool PI_IS_MATHEMATICAL_CONSTANT=false;
inline constexpr bool PIPI_BORROWS_BIDI_STATE=false;
inline constexpr bool CROSS_PRODUCT_IS_PIPI=false;
inline constexpr bool SECOND_PI_MUST_RESTORE_SOURCE=true;

} // namespace ISOLATED_PIPI
