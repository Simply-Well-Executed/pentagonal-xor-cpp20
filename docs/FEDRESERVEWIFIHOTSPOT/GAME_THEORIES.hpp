// SPDX-License-Identifier: 0BSD
#pragma once
#include "../../shared/SOCIOLOGY.hpp"
#include "../../shared/RESPONSIBLE_CONSUMER.hpp"
#include "ULTIMATE_VARIANCE.hpp"
namespace GAME_THEORIES {
enum class Choice : unsigned char { cooperate, compete, exit };
struct Payoff { int a,b; };
constexpr Payoff payoff(Choice a,Choice b,bool stress) noexcept {
 if(a==Choice::exit||b==Choice::exit)return {0,0};
 if(a==Choice::cooperate&&b==Choice::cooperate)return stress?Payoff{1,1}:Payoff{4,4};
 if(a==Choice::compete&&b==Choice::compete)return stress?Payoff{-2,-2}:Payoff{1,1};
 const int gain=stress?2:5, loss=stress?-4:-1;
 return a==Choice::compete?Payoff{gain,loss}:Payoff{loss,gain};
}
struct Scenario { Payoff prosperity,stress; ULTIMATE_VARIANCE::Probability weight; bool valid; };
constexpr Scenario evaluate(Choice a,Choice b,unsigned year) noexcept {
 if(static_cast<unsigned>(a)>2||static_cast<unsigned>(b)>2)return {};
 const auto p=ULTIMATE_VARIANCE::stress(year);
 return {payoff(a,b,false),payoff(a,b,true),p,p.valid};
}
// Exact factored mean and variance: p=(m/d)^2;
// E=u0+(u1-u0)*p; Var=(u1-u0)^2*p*(1-p).
// Keep each participant's utility separate. No agency inferred from p.
template<unsigned N> constexpr auto duty_gate(const RESPONSIBLE_CONSUMER::Obligation (&o)[N],bool coverage) noexcept {
 return RESPONSIBLE_CONSUMER::evaluate(o,coverage);
}
struct SocialView { SOCIOLOGY::CoreaoWitness witness; SOCIOLOGY::EpistemicStatus status; };
constexpr SocialView preserve(SOCIOLOGY::CoreaoWitness w) noexcept {
 return {w,SOCIOLOGY::EpistemicStatus::exploratory};
}
static_assert(evaluate(Choice::cooperate,Choice::cooperate,1).weight.magnitude==4);
static_assert(payoff(Choice::compete,Choice::cooperate,true).b==-4);
static_assert(payoff(Choice::exit,Choice::compete,true).a==0);
static_assert(!evaluate(Choice::cooperate,Choice::compete,16).valid);
static_assert(duty_gate(RESPONSIBLE_CONSUMER::validation::a,true)==RESPONSIBLE_CONSUMER::Decision::hold);
static_assert(preserve(SOCIOLOGY::validation::opposing).witness.yin==SOCIOLOGY::validation::opposing.yin);
// Synthetic utilities, not money or empirical social probabilities.
// No collective blame, demographic inference, or consent substitution.
// Existing SOCIOLOGY header unchanged; native compilation pending.
// Economics consumers must separately invoke this adapter.
}
