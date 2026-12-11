// SPDX-License-Identifier: 0BSD
// EULER-Q64-v5: preserved independent exact expected integer and ties-even canaries.
#include "../shared/euler_native.hpp"
static_assert(swe::euler_native::e_scaled18 == 271828182845904524ULL);
static_assert(swe::euler_native::round_nearest_even(1u, 2u) == 0u);
static_assert(swe::euler_native::round_nearest_even(3u, 2u) == 2u);
static_assert(swe::euler_native::round_nearest_even(5u, 2u) == 2u);
static_assert(swe::euler_native::round_nearest_even(7u, 2u) == 4u);
static_assert(swe::euler_native::e_q64_quotient==271828182845904523ULL);
static_assert(swe::euler_native::e_q64_remainder==9613202787723640832ULL);
static_assert(swe::euler_native::e_reduced.remainder==18335729194114ULL);
static_assert(swe::euler_native::multiply_divide(0,~0ULL,1).valid);
static_assert(swe::euler_native::multiply_divide(~0ULL,~0ULL,1ULL<<62).valid==false);
int main() {
    return swe::euler_native::e_scaled18 == 271828182845904524ULL ? 0 : 1;
}
