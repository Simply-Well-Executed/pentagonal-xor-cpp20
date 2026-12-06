// SPDX-License-Identifier: 0BSD
#include "../shared/AERODYNAMICS.hpp"
#include "../shared/KIND.hpp"
#include "../diaery/pentapi.hpp"
namespace A=SWE::PHYSICS_LAB::AERODYNAMICS;
namespace P=swe::diaery::pentapi;
constexpr bool witness() {
    using E=A::EVIDENCE;
    constexpr E values[]={E::UNKNOWN,E::NO,E::YES};
    for(auto a:values) for(auto b:values) for(auto c:values) for(auto d:values) {
        const auto w=A::FLOURISH({a,b,c,d});
        if(w.source.geometry!=a||w.source.formulium!=b||
           w.source.physicals!=c||w.source.electricslides!=d)return false;
        const bool known=A::KNOWN(a)&&A::KNOWN(b)&&A::KNOWN(c)&&A::KNOWN(d);
        if(!known) { if(w.stem!=E::UNKNOWN)return false; }
        else if(w.stem!=(((a==E::YES)^(b==E::YES)^(c==E::YES)^(d==E::YES))?E::YES:E::NO))return false;
    }
    return A::PAIR(static_cast<E>(255),E::YES)==E::UNKNOWN;
}
constexpr bool navigation() {
    auto s=P::branch(P::root(P::initial(),0),0);
    if(!P::terminal_visible(s,0))return false;
    s=P::complete(s,0,true);
    return s.phase==P::Phase::Root&&s.has_completed&&s.completed==1&&
        s.last_action_succeeded&&P::invariant(s);
}
static_assert(witness());
static_assert(navigation());
static_assert(swe::diaery::access::contract());
static_assert(swe::diaery::seals::contract());
static_assert(KIND::VALIDATE(KIND::CONDITIONS{})==KIND::RANK::HOLD);
int main(){return witness()&&navigation()?0:1;}

namespace X=SWE::PHYSICS_LAB::AERODYNAMIX;
constexpr bool balist_memory() {
    X::BALISTICS::BALIST b{};
    for(unsigned i=0;i<150;++i) if(!b.REMEMBER()) return false;
    if(b.observations!=150) return false;
    b.observations=~0ULL;
    return !b.REMEMBER() && b.observations==~0ULL;
}
static_assert(balist_memory());
static_assert(X::INDEPENDENT==A::INDEPENDENT);

constexpr bool observation_deck_contract() {
    const auto d=X::ACCESSIBILITY::OBSERVATION_DECK();
    for(unsigned i=0;i<5;++i) {
        if(static_cast<unsigned>(d.rows[i].field)!=i ||
           !d.rows[i].label || !d.rows[i].label[0] ||
           d.rows[i].state!=X::OBSERVATION::UNKNOWN) return false;
    }
    return X::ACCESSIBILITY::VIEWPORT_INDEPENDENT &&
        X::ACCESSIBILITY::TEXT_EQUIVALENT &&
        X::ACCESSIBILITY::PRESERVE_UNKNOWN &&
        !X::ACCESSIBILITY::MOTION_REQUIRED &&
        !X::TARGETING::PHOTON_MARKER::PHYSICAL_EMISSION;
}
static_assert(observation_deck_contract());
static_assert(X::TARGETING::VALIDATE(0)&&X::TARGETING::VALIDATE(1));
static_assert(!X::TARGETING::VALIDATE(-1)&&!X::TARGETING::VALIDATE(2));
