// SPDX-License-Identifier: 0BSD
#pragma once
namespace MODEL_MODEL {
enum class Channel : unsigned char { quadratic=2, cubic=3, ninth=9 };
enum class Evidence : unsigned char { missing, historical, current, scenario };
struct Window { int first,last; bool valid; };
constexpr Window window(Channel c,int anchor) noexcept {
 if(anchor<1905 || anchor>9984) return {};
 switch(c) {
 case Channel::cubic: return {anchor-5,anchor,true};
 case Channel::ninth: return {anchor,anchor,true};
 case Channel::quadratic: return {anchor,anchor+15,true};
 }
 return {};
}
struct Point { int year; long long numerator; unsigned denominator; Evidence evidence; };
constexpr bool accepts(Channel c,int anchor,Point p) noexcept {
 const auto w=window(c,anchor);
 if(!w.valid || !p.denominator || p.year<w.first || p.year>w.last) return false;
 switch(c) {
 case Channel::cubic: return p.year<anchor && p.evidence==Evidence::historical;
 case Channel::ninth: return p.year==anchor && p.evidence==Evidence::current;
 case Channel::quadratic: return p.evidence==Evidence::scenario;
 }
 return false;
}
// Exact quadratic scenario in integer years: a*t*t+b*t+c.
// Coefficients share the supplied denominator; bounds prevent overflow.
constexpr Point forecast(int anchor,int year,long long a,long long b,long long c,unsigned d) noexcept {
 const auto w=window(Channel::quadratic,anchor);
 if(!w.valid || year<anchor || year>w.last || !d ||
 a< -1000000000000LL || a>1000000000000LL ||
 b< -1000000000000LL || b>1000000000000LL ||
 c< -1000000000000LL || c>1000000000000LL)
 return {year,0,0,Evidence::missing};
 const long long t=year-anchor;
 return {year,a*t*t+b*t+c,d,Evidence::scenario};
}
static_assert(window(Channel::cubic,2026).first==2021);
static_assert(window(Channel::quadratic,2026).last==2041);
static_assert(accepts(Channel::ninth,2026,{2026,1,1,Evidence::current}));
static_assert(!accepts(Channel::ninth,2026,forecast(2026,2026,1,2,3,1)));
static_assert(forecast(2026,2041,1,2,3,1).numerator==258);
}
// Temporal conventions, not empirical predictive guarantees.
