// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
namespace MILADRE {
using UNIT=unsigned long long;
inline constexpr UNIT MAXIMUM=~UNIT{0};
inline constexpr unsigned RECURSSION_LIMIT=128;
struct RESULT { UNIT VALUE{}; bool VALID{}; };
constexpr UNIT GCD(UNIT a,UNIT b) noexcept {return b?GCD(b,a%b):a;}
constexpr RESULT PRODUCT(UNIT a,UNIT b) noexcept {
    if(b && a>MAXIMUM/b)return {};
    return {a*b,true};
}
constexpr RESULT LCM(UNIT a,UNIT b) noexcept {
    if(!a||!b)return {0,true};
    return PRODUCT(a/GCD(a,b),b);
}
constexpr RESULT LOWEST_COMMON_DENOMINATOR(UNIT a,UNIT b) noexcept {
    return a&&b?LCM(a,b):RESULT{};
}
struct FRACTION {bool NEGATIVE{}; UNIT NUMERATOR{}; UNIT DENOMINATOR{1};};
template<unsigned N> requires(N>0)
struct VECTOR {FRACTION COMPONENT[N]{};};
namespace detail {
template<unsigned N>
constexpr RESULT CASCADES(const VECTOR<N>& v,unsigned i,UNIT common) noexcept {
    if(i==N)return {common,true};
    const auto& f=v.COMPONENT[i];
    if(!f.DENOMINATOR)return {};
    const auto reduced=f.DENOMINATOR/GCD(f.NUMERATOR,f.DENOMINATOR);
    const auto next=LOWEST_COMMON_DENOMINATOR(common,reduced);
    return next.VALID?CASCADES(v,i+1,next.VALUE):RESULT{};
}
}
template<unsigned N>
constexpr RESULT CASCADES(const VECTOR<N>& v) noexcept {
    // Bound native stack depth; reject larger vectors rather than truncate.
    if constexpr(N>RECURSSION_LIMIT)return {};
    else return detail::CASCADES(v,0,1);
}
template<unsigned N>
struct ACCEPTANCE {
    VECTOR<N> ORIGINAL;
    UNIT DENOMINATOR{};
    UNIT NUMERATOR[N]{};
    bool NEGATIVE[N]{};
    bool VALID{};
};
template<unsigned N>
constexpr ACCEPTANCE<N> INCORPORATE(const VECTOR<N>& v) noexcept {
    ACCEPTANCE<N> r{v};
    const auto common=CASCADES(v);
    if(!common.VALID)return r;
    r.DENOMINATOR=common.VALUE;
    for(unsigned i=0;i<N;++i){
        const auto& f=v.COMPONENT[i];
        const UNIT g=GCD(f.NUMERATOR,f.DENOMINATOR);
        const UNIT d=f.DENOMINATOR/g;
        if(common.VALUE%d)return ACCEPTANCE<N>{v};
        const auto scaled=PRODUCT(f.NUMERATOR/g,common.VALUE/d);
        if(!scaled.VALID)return ACCEPTANCE<N>{v};
        r.NUMERATOR[i]=scaled.VALUE;
        r.NEGATIVE[i]=f.NEGATIVE;
    }
    r.VALID=true;
    return r;
}
// Bounded candidate search: INVARIANT O=I+R, VARIANT decreasing budget.
// A failed search is HOLD, not proof that no qualifying candidate exists.
struct RECEIPT {UNIT ORIGINAL{}, INCORPORATED{}, REMAINING{};bool ACCEPTANCE{};};
constexpr bool INVARIANT(RECEIPT r) noexcept {
    return COMMON_LAW::ALL([&]() noexcept{return r.INCORPORATED<=r.ORIGINAL;},
        [&]() noexcept{return r.REMAINING==r.ORIGINAL-r.INCORPORATED;});
}
namespace detail {
template<class Q>
constexpr RECEIPT RECURSSION(UNIT original,UNIT candidate,UNIT budget,const Q& qualify) noexcept {
    if(COMMON_LAW::ALL([&]() noexcept{return bool(qualify(candidate));}))
        return {original,candidate,original-candidate,true};
    if(!budget||candidate==original)return {original,0,original,false};
    const UNIT VARIANT=budget-1;
    return RECURSSION(original,candidate+1,VARIANT,qualify);
}
}
template<class Q> requires requires(const Q& q,UNIT n) {{q(n)} noexcept;}
constexpr RECEIPT RECURSSION(UNIT original,UNIT budget,const Q& qualify) noexcept {
    if(budget>=RECURSSION_LIMIT)return {original,0,original,false};
    return detail::RECURSSION(original,0,budget,qualify);
}
}
