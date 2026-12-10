// SPDX-License-Identifier: 0BSD
#pragma once
#include "SCHEDULE_INTEGRITY_TASKMASTER.hpp"
// THYROID/1: advisory discrete controller, not physiological hormone kinetics.
// All observations are caller supplied; no dispatch, cancellation or energy creation.
// Fixed policy per instance. Strictly increasing observation ticks.
namespace BOOLEANSTAR::CALCI::THEORYGON::THYROID {
namespace T=::BOOLEANSTAR::ENGINE::SCHEDULE_INTEGRITY_TASKMASTER;
using U64=T::U64;
enum class RESPONSE:unsigned {HOLD,INCREASE,DECREASE,EQUILIBRIUM};
enum class STATE:unsigned {INVALID,STALE,EXACT,OSCILLATION};
struct POLICY {unsigned deadband{2},step{4},reversal_limit{3};};
struct CENTRIX {
    U64 tick{},demand{},free_units{},available_credits{};
    U64 units_per_task{},credits_per_task{};
    unsigned active{},target{};
    bool verified{};
};
struct LOGRUAL {
    STATE state{STATE::INVALID};
    RESPONSE response{RESPONSE::HOLD};
    unsigned ceiling{},desired{},recommendation{},reversals{};
    bool saturated{},latched{};
};
constexpr bool valid(POLICY p) noexcept {
    return p.deadband<T::ALIVE_MAX&&p.step&&p.step<=T::ALIVE_MAX&&p.reversal_limit;
}
constexpr unsigned bounded(U64 x) noexcept {return x>T::ALIVE_MAX?T::ALIVE_MAX:static_cast<unsigned>(x);}
constexpr unsigned minimum(unsigned a,unsigned b) noexcept{return a<b?a:b;}
class CONTROLLER {
    POLICY policy_;
    U64 tick_{};
    unsigned previous_{},reversals_{};
    RESPONSE direction_{RESPONSE::HOLD};
    bool seen_{},latched_{};
public:
    explicit constexpr CONTROLLER(POLICY p={}) noexcept:policy_(p){}
    constexpr LOGRUAL observe(CENTRIX c) noexcept {
        LOGRUAL r{};
        if(!valid(policy_)||!c.verified||!c.tick||!c.units_per_task||!c.credits_per_task||
           c.active>T::ALIVE_MAX||c.target>T::ALIVE_MAX)return r;
        if(seen_&&c.tick<=tick_){r.state=STATE::STALE;return r;}
        unsigned headroom=minimum(bounded(c.free_units/c.units_per_task),
                                  bounded(c.available_credits/c.credits_per_task));
        r.ceiling=c.active+minimum(T::ALIVE_MAX-c.active,headroom);
        r.desired=minimum(minimum(bounded(c.demand),c.target),r.ceiling);
        r.saturated=c.demand>r.desired;
        unsigned base=seen_?previous_:c.active;
        // Resource safety overrides slew limits and the deadband.
        unsigned next=minimum(base,r.ceiling);
        if(!latched_){
            if(r.desired>next&&r.desired-next>policy_.deadband)
                next+=minimum(policy_.step,r.desired-next);
            else if(next>r.desired&&next-r.desired>policy_.deadband)
                next-=minimum(policy_.step,next-r.desired);
        }else next=minimum(next,r.desired);
        RESPONSE movement=next>base?RESPONSE::INCREASE:
            next<base?RESPONSE::DECREASE:RESPONSE::EQUILIBRIUM;
        if(!latched_&&movement!=RESPONSE::EQUILIBRIUM){
            if(direction_!=RESPONSE::HOLD&&movement!=direction_){
                if(reversals_<policy_.reversal_limit)++reversals_;
            }
            direction_=movement;
            if(reversals_>=policy_.reversal_limit){
                latched_=true;next=minimum(minimum(base,r.ceiling),r.desired);
            }
        }
        r.recommendation=next;r.reversals=reversals_;r.latched=latched_;
        r.state=latched_?STATE::OSCILLATION:STATE::EXACT;
        r.response=next>base?RESPONSE::INCREASE:next<base?RESPONSE::DECREASE:
            latched_?RESPONSE::HOLD:RESPONSE::EQUILIBRIUM;
        tick_=c.tick;previous_=next;seen_=true;return r;
    }
    // Explicit reviewed reset; never resets resource accounting or tick history.
    constexpr bool reset(bool reviewed) noexcept {
        if(!reviewed)return false;
        latched_=false;reversals_=0;direction_=RESPONSE::HOLD;return true;
    }
};
}
