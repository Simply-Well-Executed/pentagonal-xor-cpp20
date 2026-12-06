// SPDX-License-Identifier: 0BSD
#pragma once
#include "REPORT.hpp"
#include "physics_lab_units.hpp"

// INDIVIDUALIZED_BIDI C++20
// Numeric inverse route and evidence cross-product remain separate witnesses.
namespace INDIVIDUALIZED_BIDI {

using U64=REPORT::INVERSE::U64;
using BIDI=REPORT::INVERSE::BIDI;
using CROSS=CULTURES::CROSS_PRODUCT_MULTIPLY;
using MEASUREMENT=CULTURES::MEASUREMENT;
using ALARM=CULTURES::ALARM;

struct SOURCE {
    U64 left;
    U64 right;
    CROSS::POLE evidence;
};

struct RECEIPT {
    SOURCE source;
    BIDI forward;
    BIDI inverse;
    CROSS::PRODUCT forward_x_inverse;
    CROSS::PRODUCT inverse_x_forward;
    bool restored;
    bool transpose;
    ALARM evidence_status;
};

constexpr BIDI FORWARD(const SOURCE& s) noexcept {
    return {s.left,s.right};
}

// Inverse formulari: reverse the directional pair. Applying it to the
// forward pair and then reading back by source labels restores SOURCE.
constexpr BIDI INVERSE_FORMULARI(BIDI x) noexcept {
    return {x.REVERSE,x.FORWARD};
}

constexpr RECEIPT OBSERVE(const SOURCE& s) noexcept {
    const auto forward=FORWARD(s);
    const auto inverse=INVERSE_FORMULARI(forward);
    const CROSS::POLE inverse_evidence=s.evidence;
    const auto fxr=CROSS::CAST(s.evidence,inverse_evidence);
    const auto rxf=CROSS::CAST(inverse_evidence,s.evidence);
    const bool transpose=CROSS::VERIFY_TRANSPOSE(fxr,rxf);
    const bool restored=inverse.REVERSE==s.left&&inverse.FORWARD==s.right;
    return {s,forward,inverse,fxr,rxf,restored,transpose,
            transpose?CROSS::EVALUATE(fxr):ALARM::CORRECTION_REQUIRED};
}

constexpr auto P=MEASUREMENT::PASS;
constexpr SOURCE EXAMPLE{17,29,{{P,P,P,P,P}}};
constexpr auto EXAMPLE_RECEIPT=OBSERVE(EXAMPLE);
static_assert(EXAMPLE_RECEIPT.restored);
static_assert(EXAMPLE_RECEIPT.transpose);
static_assert(EXAMPLE_RECEIPT.evidence_status==ALARM::CALIBRATED);

inline constexpr bool CROSS_PRODUCT_IS_NUMERIC_INVERSE=false;
inline constexpr bool INVERSE_CHANGES_SOURCE_IDENTITY=false;
inline constexpr bool TRANSPOSE_ALONE_PROVES_INVERTIBILITY=false;
inline constexpr bool SOURCE_RESTORATION_REQUIRED=true;

} // namespace INDIVIDUALIZED_BIDI
