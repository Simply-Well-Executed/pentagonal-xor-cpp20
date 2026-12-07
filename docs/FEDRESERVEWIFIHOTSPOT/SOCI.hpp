// SPDX-License-Identifier: 0BSD
#pragma once
#include "BRITISH_SUGAR.hpp"
namespace SOCI {
struct Composition { double earth,water,wind,fire; };
constexpr double yang(Composition c) noexcept {return (c.earth+c.water)/2;}
constexpr double airgap(Composition c) noexcept {return yang(c)-c.wind;}
constexpr double coreao(Composition c) noexcept {return (yang(c)+c.wind)/2;}
struct Observation { SOCIOLOGY::Evaluation source; SOCIOLOGY::CoreaoWitness witnesses; Composition topology; ULTIMATE_VARIANCE::Probability probability; double expected,variance; bool valid; };
constexpr Observation observe(SOCIOLOGY::Evaluation e,unsigned t) noexcept {
 auto p=ULTIMATE_VARIANCE::stress(t);
 if(!p.valid||!p.denominator||!(e.hindi>=-50&&e.hindi<=50&&e.reverse_thailon>=-50&&e.reverse_thailon<=50))return {};
 auto w=SOCIOLOGY::coreao_witness(e.hindi,e.reverse_thailon);
 double r=static_cast<double>(p.magnitude)/static_cast<double>(p.denominator), q=r*r, d=w.yang-w.yin;
 return {e,w,{e.earth,e.water,e.wind,e.fire},p,w.yin+d*q,d*d*q*(1-q),true};
}
inline constexpr auto example=observe(SOCIOLOGY::evaluate_2026_example(),1);
static_assert(example.valid&&example.variance>0);
static_assert(!observe(SOCIOLOGY::evaluate_2026_example(),16).valid);
// Floating-point derived statistics; original exact amplitude factors retained.
// Equal weight composition is exploratory, not canonical THAILONGA equivalence.
}
