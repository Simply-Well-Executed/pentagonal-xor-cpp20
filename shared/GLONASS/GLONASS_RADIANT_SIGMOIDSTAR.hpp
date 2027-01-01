// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_ARCSTAR.hpp"
namespace GLONASS::RADIANT::SIGMOIDSTAR {
namespace R=CALCI::R;
using State=CALCI::State;
using Exact=CALCI::Exact;
using Wide=R::RATIONAL<8>;
inline constexpr unsigned PROFILE=1,CURVES=2;
// Proposed dimensionless complementary cubic weights, not a physical
// transfer function, power allocation, BooleanSTAR bit or Q timing gate.
struct Progress {Exact value{};};
struct Weights {Exact s1{},s2{};};
constexpr bool valid(Progress x) noexcept {
 return CALCI::nonnegative(x.value)&&
 R::cmp(x.value.numerator,x.value.denominator)<=0;
}
constexpr State evaluate(Progress x,Weights& out) noexcept {
 if(!valid(x))return State::UNDEFINED;
 Wide u{},one{},two{},three{},sq{},twou{},factor{},s{},c{};
 if(R::resize(x.value,u)!=State::EXACT||
 R::make(false,1,1,one)!=State::EXACT||
 R::make(false,2,1,two)!=State::EXACT||
 R::make(false,3,1,three)!=State::EXACT||
 R::product(u,u,sq)!=State::EXACT||
 R::product(two,u,twou)!=State::EXACT||
 R::difference(three,twou,factor)!=State::EXACT||
 R::product(sq,factor,s)!=State::EXACT||
 R::difference(one,s,c)!=State::EXACT)return State::HOLD;
 Weights v{};
 if(R::resize(s,v.s1)!=State::EXACT||
 R::resize(c,v.s2)!=State::EXACT||
 !valid({v.s1})||!valid({v.s2}))return State::HOLD;
 out=v;return State::EXACT;
}
struct Report {
 unsigned profile{};
 CROWN::Identity id{};
 ARCSTAR::Report arcs{};
 Progress progress{};
 Weights weights{};
};
// Explicit supplied progress is independent of simulation time, wrapped
// phase and directional labels. Reuse ARCSTAR rather than trusting a
// caller-supplied report. No mutation of the underlying accepted trace.
constexpr State derive(const SOLIDSTAR::Trace& trace,Progress x,Report& out) noexcept {
 if(!valid(x))return State::UNDEFINED;
 Report v{};
 auto state=ARCSTAR::derive(trace,v.arcs);
 if(state!=State::EXACT)return state;
 state=evaluate(x,v.weights);
 if(state!=State::EXACT)return state;
 v.profile=PROFILE;v.id=trace.id;v.progress=x;
 if(R::normalize(v.progress.value)!=State::EXACT)return State::HOLD;
 out=v;return State::EXACT;
}
static_assert(CURVES==SOLIDSTAR::SIGMOIDS_RESERVED);
static_assert(sizeof(Report)<=4096);
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_MEASURED=false,
 PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
