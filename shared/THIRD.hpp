// SPDX-License-Identifier: 0BSD
#pragma once

namespace swe::proportion {
using U64 = unsigned long long;
static_assert(~U64{0} == 18446744073709551615ULL);

// Exact value: whole + remainder / denominator. The denominator is
// deliberately retained as the original geometric subdivision count.
struct RATIONAL final {
    U64 whole;
    U64 remainder;
    U64 denominator;
};

template<unsigned K, unsigned D>
[[nodiscard]] constexpr RATIONAL PROPORTION(U64 length) noexcept {
    static_assert(D == 3 || D == 6);
    static_assert(K <= D);
    const U64 q = length / D;
    const U64 r = length % D;
    // q*K <= length, r*K <= 30; the final whole part <= length.
    return {q*K + (r*K)/D, (r*K)%D, D};
}

[[nodiscard]] constexpr RATIONAL THIRD(U64 length) noexcept {
    return PROPORTION<1, 3>(length);
}

// ARTISM: two-head construction, top-to-bottom coordinates.
// Ears/hair ornaments excluded. Equal body segments each occupy 1/6
// of total height. This is an art convention, not anatomical evidence.
struct CHIBI_GUIDE final {
    RATIONAL top, chin, waist, lower, feet, body_segment;
};

[[nodiscard]] constexpr CHIBI_GUIDE CHIBI(U64 height) noexcept {
    return {PROPORTION<0,6>(height), PROPORTION<3,6>(height),
            PROPORTION<4,6>(height), PROPORTION<5,6>(height),
            PROPORTION<6,6>(height), PROPORTION<1,6>(height)};
}

// A geometric three-way split is distinct from COREAO XOR/OR.
// No rounding, normalization, I/O, allocation or standard library.
}
