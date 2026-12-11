// SPDX-License-Identifier: 0BSD
// EULER-Q64-v5: exact reduced rational recurrence; v4 rounding unchanged.
// No wide integer, limb decomposition, compiler intrinsic or floating point.
#ifndef SWE_EULER_NATIVE_HPP
#define SWE_EULER_NATIVE_HPP
namespace swe::euler_native {
using U=unsigned long long;
static_assert(sizeof(U)==8 && ~U(0)==18446744073709551615ULL);
struct DIVISION { U quotient{},remainder{};bool valid=false; };
// Multiply a by b and divide by d via prefix recurrence.
// d <= 2^62 keeps 2*r + (a%d) below 2^64.
// Quotient checked before every doubling and addition.
constexpr DIVISION multiply_divide(U a,U b,U d) noexcept {
    if(!d||d>(U(1)<<62))return {};
    const U aq=a/d,ar=a%d;
    U q=0,r=0;
    for(unsigned i=64;i>0;--i) {
        const bool bit=((b>>(i-1))&1)!=0;
        const U t=2*r+(bit?ar:0),carry=t/d;
        if(q>~U(0)/2)return {};
        q*=2;
        if(bit){if(aq>~U(0)-q)return {};q+=aq;}
        if(carry>~U(0)-q)return {};
        q+=carry;r=t%d;
    }
    return {q,r,true};
}
constexpr U round_nearest_even(U numerator,U denominator) noexcept {
    // Existing scalar API; zero denominator is outside its original contract.
    if(!denominator)return 0;
    const U q=numerator/denominator,r=numerator%denominator;
    const bool up=r>denominator-r||(r==denominator-r&&(q&1)!=0);
    return q+(up?1u:0u);
}
inline constexpr U e_q64_seed=12535862302449814170ULL;
inline constexpr U e_q64_scale=400000000000000000ULL;
inline constexpr U cancellation=U(1)<<19;
inline constexpr U reduced_scale=e_q64_scale/cancellation;
inline constexpr U reduced_denominator=U(1)<<45;
static_assert(e_q64_scale%cancellation==0&&reduced_scale*cancellation==e_q64_scale);
static_assert(reduced_denominator==(U(1)<< (64-19)));
inline constexpr DIVISION e_reduced=multiply_divide(e_q64_seed,reduced_scale,reduced_denominator);
static_assert(e_reduced.valid&&e_reduced.remainder<reduced_denominator);
inline constexpr U e_q64_quotient=e_reduced.quotient;
inline constexpr U e_q64_remainder=e_reduced.remainder*cancellation;
inline constexpr U e_scaled18=e_q64_quotient+((e_reduced.remainder>reduced_denominator-e_reduced.remainder||\n    (e_reduced.remainder==reduced_denominator-e_reduced.remainder&&(e_q64_quotient&1)))?1u:0u);
// Exact historical quotient and original-denominator remainder.
static_assert(e_q64_quotient == 271828182845904523ULL);
static_assert(e_q64_remainder == 9613202787723640832ULL);
static_assert(e_scaled18 == 271828182845904524ULL);
static_assert(round_nearest_even(5u, 2u) == 2u);
static_assert(round_nearest_even(7u, 2u) == 4u);
static_assert(round_nearest_even(9u, 2u) == 4u);
static_assert(round_nearest_even(11u, 2u) == 6u);
static_assert(round_nearest_even(5u, 4u) == 1u);
static_assert(round_nearest_even(7u, 4u) == 2u);
static_assert(multiply_divide(7,9,4).valid&&multiply_divide(7,9,4).quotient==15&&multiply_divide(7,9,4).remainder==3);
static_assert(multiply_divide(~U(0),1,1).quotient==~U(0));
static_assert(!multiply_divide(~U(0),2,1).valid);
static_assert(!multiply_divide(1,1,0).valid);
static_assert(!multiply_divide(1,1,(U(1)<<62)+1).valid);
}
#endif
