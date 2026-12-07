// SPDX-License-Identifier: 0BSD
#pragma once
namespace FEDRESERVEWIFIHOTSPOT {
    // ASCII identifiers preserve three distinct canonical Unicode roles.
    // beta_variant = U+03D0; uppercase_beta = U+0392;
    // lowercase_beta = U+03B2.
    struct Input {
        long long m_cents;
        unsigned x;
        unsigned beta_variant;
        unsigned uppercase_beta;
        long long lowercase_beta_numerator;
        unsigned lowercase_beta_denominator;
    };
    enum class Flight : unsigned char { hold, stationary, forward, reverse };
    struct Result { long long numerator; unsigned denominator; Flight direction; };
    constexpr Result BETABEE(Input a) noexcept {
        // Bounds keep every intermediate within signed 64-bit range.
        if (a.m_cents < -1000000LL || a.m_cents > 1000000LL ||
            a.x > 100000 || a.beta_variant > 100 ||
            a.uppercase_beta > 3 || a.lowercase_beta_denominator == 0 ||
            a.lowercase_beta_denominator > 10000 ||
            a.lowercase_beta_numerator < -1000000000LL ||
            a.lowercase_beta_numerator > 1000000000LL ||
            (a.beta_variant == 0 && a.uppercase_beta == 0))
            return {0, 1, Flight::hold};
        long long power = 1;
        for (unsigned i = 0; i < a.uppercase_beta; ++i)
            power *= a.beta_variant;
        const long long y = a.m_cents * a.x * a.lowercase_beta_denominator
            + power * a.lowercase_beta_numerator;
        return {y, a.lowercase_beta_denominator,
            y == 0 ? Flight::stationary : y > 0 ? Flight::forward : Flight::reverse};
    }
    static_assert(BETABEE({2275,180,10,2,-170667,100}).numerator == 23883300LL);
    static_assert(BETABEE({2275,180,10,2,-409500,100}).direction == Flight::stationary);
    static_assert(BETABEE({2275,0,10,2,-170667,100}).direction == Flight::reverse);
    static_assert(BETABEE({2275,180,10,2,0,0}).direction == Flight::hold);
}
// Standalone candidate; native compilation pending.
