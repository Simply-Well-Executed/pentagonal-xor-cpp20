// SPDX-License-Identifier: 0BSD
#pragma once
#include "MODEL_MODEL.hpp"
namespace ULTIMATE_VARIANCE {
// Exact discrete unitary evolution: U=(3I-4iX)/5.
// Two synthetic economic outcomes, not physical quantum states.
// Each tick is a chosen scenario year; H proportional to Pauli X.
// Bounded 15 ticks: amplitudes <=5^15; probability squares exceed U64
// after tick 13, so preserve amplitude denominator separately.
struct Complex { long long re,im; };
struct State { Complex a,b; unsigned long long denominator; unsigned tick; bool valid; };
constexpr State initial() noexcept {return {{1,0},{0,0},1,0,true};}
constexpr State evolve(State s) noexcept {
 if(!s.valid||s.tick>=15)return {};
 // Reject fabricated state outside the recurrence bounds.
 unsigned long long d=1;for(unsigned i=0;i<s.tick;++i)d*=5;
 if(s.denominator!=d)return {};
 const auto m=static_cast<long long>(d);
 if(s.a.re< -m||s.a.re>m||s.a.im< -m||s.a.im>m||
 s.b.re< -m||s.b.re>m||s.b.im< -m||s.b.im>m)return {};
 return {{3*s.a.re+4*s.b.im,3*s.a.im-4*s.b.re},
 {3*s.b.re+4*s.a.im,3*s.b.im-4*s.a.re},d*5,s.tick+1,true};
}
constexpr State scenario(unsigned year) noexcept {
 if(year>15)return {};
 auto s=initial();for(unsigned i=0;i<year;++i)s=evolve(s);return s;
}
// Exact factorized probabilities: (re^2+im^2)/denominator^2.
// Synthetic path has one nonzero component per amplitude.
struct Probability { unsigned long long magnitude,denominator; bool valid; };
constexpr Probability stress(unsigned year) noexcept {
 const auto s=scenario(year);
 if(!s.valid||s.b.re!=0)return {};
 return {static_cast<unsigned long long>(s.b.im<0?-s.b.im:s.b.im),s.denominator,true};
}
static_assert(scenario(1).a.re==3&&scenario(1).b.im==-4);
static_assert(scenario(2).a.re==-7&&scenario(2).b.im==-24);
static_assert(stress(1).magnitude==4&&stress(1).denominator==5);
static_assert(!scenario(16).valid);
static_assert(MODEL_MODEL::window(MODEL_MODEL::Channel::quadratic,2026).last==2041);
// For outcomes r0,r1 and stress probability p:
// mean=r0+(r1-r0)*p; variance=(r1-r0)^2*p*(1-p).
// Exact factored representation avoids integer overflow; no forecast claim.
}
