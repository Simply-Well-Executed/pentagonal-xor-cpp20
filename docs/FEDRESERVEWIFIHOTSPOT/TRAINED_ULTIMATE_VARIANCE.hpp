// SPDX-License-Identifier: 0BSD
#pragma once
#include "ULTIMATE_VARIANCE.hpp"
namespace TRAINED_ULTIMATE_VARIANCE {
using U=unsigned long long;
enum class Mode { Conservative,Liberal };
struct Probability { U numerator,denominator; bool valid; };
struct Sample { U id,time; unsigned bucket; bool event; };
struct Training { U domain,protocol,cutoff,receipt; U count[16],events[16]; bool valid; };
// Empirical frequency calibration by caller-defined bucket, no silent smoothing.
constexpr Training train(const Sample* s,unsigned n,U domain,U protocol,U cutoff,U receipt) noexcept {
 Training t{domain,protocol,cutoff,receipt,{},{},false};
 if(!s||!n||n>1000000||!domain||!protocol||!cutoff||!receipt)return t;
 for(unsigned i=0;i<n;++i){auto x=s[i];if(!x.id||!x.time||x.time>=cutoff||x.bucket>=16||(i&&(x.id<=s[i-1].id||x.time<s[i-1].time)))return t;
 ++t.count[x.bucket];if(x.event)++t.events[x.bucket];}t.valid=true;return t;
}
struct Selection { Mode mode{Mode::Conservative}; Training training{}; U domain{},protocol{},asof{}; unsigned minimum{30}; };
constexpr Probability select(unsigned bucket,Selection s={}) noexcept {
 if(bucket>=16)return {};
 if(s.mode==Mode::Conservative){auto p=ULTIMATE_VARIANCE::stress(bucket);if(!p.valid||p.denominator>4294967295ULL)return {};return {p.magnitude*p.magnitude,p.denominator*p.denominator,true};}
 if(s.mode!=Mode::Liberal||!s.training.valid||!s.domain||!s.protocol||!s.training.receipt||!s.training.cutoff||s.training.domain!=s.domain||s.training.protocol!=s.protocol||s.training.cutoff>s.asof||!s.minimum)return {};
 U n=s.training.count[bucket],e=s.training.events[bucket];if(n<s.minimum||n>1000000||e>n)return {};return {e,n,true};
}
struct FactoredVariance { U p,q,d; bool valid; }; // Bernoulli variance p*q/d^2, no overflowing product
constexpr FactoredVariance variance(Probability p) noexcept {return p.valid&&p.denominator&&p.numerator<=p.denominator?FactoredVariance{p.numerator,p.denominator-p.numerator,p.denominator,true}:FactoredVariance{};}
constexpr bool test() noexcept {
 const Sample a[]{{1,1,1,true},{2,2,1,false},{3,3,1,true}};
 auto t=train(a,3,1,1,4,1);Selection s{Mode::Liberal,t,1,1,4,3};
 auto p=select(1,s);return p.valid&&p.numerator==2&&p.denominator==3&&select(1).numerator==16&&select(1).denominator==25&&!select(2,s).valid&&!select(1,{Mode::Liberal}).valid;
}
static_assert(test());
// Structural calibration only; dataset authenticity and out-of-sample skill unverified.
// Original amplitude API remains authoritative for all 16 conservative ticks;
// squared scalar representation above HOLDs when U64 capacity is insufficient.
}
