// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUPERMATHALONGA.hpp"
// RAMEN/BUNTING/1: numerator projection, not equality to the source fraction.
// Separate from the frozen fifteen-layer BIGMAC. No physical force inference.
namespace BOOLEANSTAR::CALCI::BUNTING {
using U64=unsigned long long;
using I64=long long;
static_assert(sizeof(U64)==8 && sizeof(I64)==8);
inline constexpr U64 MASK=0xffffffffULL;
inline constexpr Q ONE{1,1,true},HALF{1,2,true},QUARTER{1,4,true};
namespace RAMEN {
constexpr U64 RHOMBUS(U64 n,U64 d) noexcept {
    return n<=MASK&&d&&d<=MASK?(n<<32)|d:0ULL;
}
constexpr bool VALID(U64 r) noexcept {return (r&MASK)!=0;}
constexpr U64 NUMERATOR(U64 r) noexcept {return r>>32;}
constexpr U64 DENOMINATOR(U64 r) noexcept {return r&MASK;}
// Invalid packed word returns a sentinel outside the signed branch range.
inline constexpr I64 INVALID_BRANCH=-4294967296LL;
constexpr I64 POSITIVE(U64 r) noexcept {
    return VALID(r)?I64(NUMERATOR(r)):INVALID_BRANCH;
}
constexpr I64 NEGATIVE(U64 r) noexcept {
    return VALID(r)?-I64(NUMERATOR(r)):INVALID_BRANCH;
}
}
constexpr Q SUB(Q a,Q b) noexcept {return add(a,neg(b));}
constexpr Q SQUARE(Q a) noexcept {return mul(a,a);}
constexpr Q MIDPOINT(Q n,Q h) noexcept {return mul(add(n,h),HALF);}
constexpr Q HALF_DIFFERENCE(Q n,Q h) noexcept {return mul(SUB(n,h),HALF);}
constexpr Q REFERENCE_SQUARE(Q n,Q h) noexcept {return SQUARE(MIDPOINT(n,h));}
constexpr Q REMAINDER(Q n,Q h) noexcept {
    // Halve before squaring, to avoid unnecessary intermediate capacity loss.
    return SQUARE(HALF_DIFFERENCE(n,h));
}
constexpr Q AREA(U64 ramen,Q h) noexcept {
    if(!RAMEN::VALID(ramen)||!valid(h)||h.n<0)return bad();
    return mul(make(RAMEN::POSITIVE(ramen),1),h);
}
constexpr Q FACTOR_POSITIVE(Q midpoint,Q delta) noexcept {return add(midpoint,delta);}
constexpr Q FACTOR_NEGATIVE(Q midpoint,Q delta) noexcept {return SUB(midpoint,delta);}
enum class STATE:unsigned {INVALID,HOLD,CONTRADICTED,EXACT};
constexpr STATE QUALIFY(U64 ramen,Q h) noexcept {
    if(!RAMEN::VALID(ramen)||!valid(h)||h.n<0)return STATE::INVALID;
    Q n=make(RAMEN::POSITIVE(ramen),1);
    Q m=MIDPOINT(n,h),d=HALF_DIFFERENCE(n,h);
    Q a=AREA(ramen,h),s=REFERENCE_SQUARE(n,h),r=REMAINDER(n,h);
    Q sum=add(a,r),diff=SUB(SQUARE(m),SQUARE(d));
    Q f1=FACTOR_POSITIVE(m,d),f2=FACTOR_NEGATIVE(m,d);
    if(!valid(n)||!valid(m)||!valid(d)||!valid(a)||!valid(s)||!valid(r)||
       !valid(sum)||!valid(diff)||!valid(f1)||!valid(f2))return STATE::HOLD;
    if(!equal(sum,s)||!equal(diff,a)||!equal(f1,n)||!equal(f2,h))
        return STATE::CONTRADICTED;
    return STATE::EXACT;
}
inline constexpr U64 ramen=RAMEN::RHOMBUS(31,4);
inline constexpr Q N{31,1,true},H{29,1,true};
static_assert(RAMEN::POSITIVE(ramen)==31&&RAMEN::NEGATIVE(ramen)==-31);
static_assert(equal(AREA(ramen,H),{899,1,true}));
static_assert(equal(REMAINDER(N,H),ONE));
static_assert(QUALIFY(ramen,H)==STATE::EXACT);
}
