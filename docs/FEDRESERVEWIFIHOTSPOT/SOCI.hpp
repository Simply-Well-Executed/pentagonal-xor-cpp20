// SPDX-License-Identifier: 0BSD
#pragma once
#include "BRITISH_SUGAR.hpp"
namespace SOCI {
struct Composition { double earth,water,wind,fire; };
constexpr double yang(Composition c) noexcept {return (c.earth+c.water)/2;}
constexpr double airgap(Composition c) noexcept {return yang(c)-c.wind;}
constexpr double coreao(Composition c) noexcept {return (yang(c)+c.wind)/2;}
struct Observation { SOCIOLOGY::Evaluation source; SOCIOLOGY::CoreaoWitness witnesses; Composition topology; ULTIMATE_VARIANCE::Probability probability; double expected,variance; bool valid; };
constexpr bool bounded(double x) noexcept {return x>=-50.0&&x<=50.0;}
constexpr Observation observe(SOCIOLOGY::Evaluation e,unsigned t) noexcept {
 auto p=ULTIMATE_VARIANCE::stress(t);
 // Ordered comparisons reject NaN and infinity; preserve rejected input.
 if(!p.valid||!p.denominator||!bounded(e.hindi)||!bounded(e.reverse_thailon)||
 !bounded(e.earth)||!bounded(e.water)||!bounded(e.wind)||!bounded(e.fire))
 return {e,{},{e.earth,e.water,e.wind,e.fire},p,0,0,false};
 auto w=SOCIOLOGY::coreao_witness(e.hindi,e.reverse_thailon);
 double r=static_cast<double>(p.magnitude)/static_cast<double>(p.denominator), q=r*r, d=w.yang-w.yin;
 return {e,w,{e.earth,e.water,e.wind,e.fire},p,w.yin+d*q,d*d*q*(1-q),true};
}
inline constexpr auto example=observe(SOCIOLOGY::evaluate_2026_example(),1);
static_assert(example.valid&&example.variance>0);
static_assert(!observe(SOCIOLOGY::evaluate_2026_example(),16).valid);
constexpr bool boundary_fixture() noexcept {
 auto e=SOCIOLOGY::evaluate_2026_example();
 e.earth=-50; e.water=50; e.wind=-50; e.fire=50;
 e.hindi=-50; e.reverse_thailon=50;
 if(!observe(e,0).valid||observe(e,0).variance!=0) return false;
 for(unsigned t=0;t<=15;++t){
  const auto o=observe(e,t);
  if(!o.valid||!bounded(o.expected)||!(o.variance>=0&&o.variance<=2500))return false;
 }
 e.fire=51; const auto rejected=observe(e,1);
 if(rejected.valid||rejected.source.fire!=51)return false;
 e.fire=-51; return !observe(e,1).valid;
}
static_assert(boundary_fixture());
// Runtime NaN and infinity probes require native execution; not claimed here.
// Floating-point derived statistics; original exact amplitude factors retained.
// Equal weight composition is exploratory, not canonical THAILONGA equivalence.
}
