// SPDX-License-Identifier: 0BSD
#pragma once
namespace KINGCHARLES {
using U64 = unsigned long long;
inline constexpr char currency[32][4] = {"USD","EUR","CNY","JPY","GBP","SGD","INR","CAD","AUD","CHF","KRW","BRL","MXN","IDR","SAR","ZAR","THB","MYR","VND","PHP","NZD","SEK","NOK","PLN","DKK","AED","TRY","ILS","CLP","COP","PEN","CZK"};
inline constexpr unsigned reference[32] = {4338,2931,1228,759,744};
struct Input { U64 gdp[32]; unsigned count; unsigned blend_bp; bool verified; };
struct Basket { U64 numerator[32]; U64 denominator; bool valid; };
// GDP inputs are common exact integer units, each <= 10^9.
// No truncation: common denominator preserved.
constexpr Basket weigh(const Input& a) noexcept {
    Basket b{};
    if (!a.verified || (a.count!=16 && a.count!=24 && a.count!=32)
        || a.blend_bp>10000) return b;
    U64 sum=0;
    for(unsigned i=0;i<a.count;++i) {
        if(a.gdp[i]==0 || a.gdp[i]>1000000000ULL) return b;
        sum+=a.gdp[i];
    }
    b.denominator=sum*100000000ULL;
    for(unsigned i=0;i<a.count;++i)
        b.numerator[i]=U64(10000-a.blend_bp)*reference[i]*sum
            + U64(a.blend_bp)*10000ULL*a.gdp[i];
    b.valid=true;
    return b;
}
constexpr bool fixture(unsigned n,unsigned blend) noexcept {
    Input a{}; a.count=n; a.blend_bp=blend; a.verified=true;
    for(unsigned i=0;i<n;++i) a.gdp[i]=i+1;
    const auto b=weigh(a); U64 s=0;
    for(unsigned i=0;i<32;++i) s+=b.numerator[i];
    return b.valid && s==b.denominator;
}
static_assert(fixture(16,0)&&fixture(24,5000)&&fixture(32,10000));
static_assert(!weigh(Input{}).valid);
}
