// SPDX-License-Identifier: 0BSD
#pragma once
#include "ROUTE.hpp"
#include "UNKNOWN_PRESERVED.hpp"

namespace SWE::lasagna {
namespace R=swe::routing;
namespace V=SWE::VECTORING::LONGAS;
namespace J=SWE::justice;
namespace P=SWE::policework;
namespace T=SWE::unknown_preserved;
using U=J::U;
using ROUTE=R::ROUTE;
using VECTOR=R::UNIT_TYPE;
using WORD_VECTOR=R::WORD_VECTOR;

// This is a local evidence receipt, not a network router or identity tracker.
// Payload lanes are logical records, not attributes of people.
enum LANE : unsigned { CASE_ID, CLAIM_ID, OBSERVATION_ID, PROVENANCE_ID, PROTOCOL_ID, CUSTODY_ID, COUNT };
static_assert(static_cast<unsigned>(COUNT)==static_cast<unsigned>(SWE::VECTORING::COUNT));

struct ROUTE_LAYER {
    U route_id;
    WORD_VECTOR from,to;
    V::SLIDING_VECTOR packed_from,packed_to;
    R::VECTOR_ROUTE_TRACE carried;
};
constexpr bool SAME(R::ROUTE_TRACE a,R::ROUTE_TRACE b) noexcept {
    return a.start==b.start&&a.first==b.first&&a.uturn==b.uturn&&a.hit==b.hit&&
        a.reversed==b.reversed&&a.uturned==b.uturned&&a.hit_a==b.hit_a;
}
constexpr bool CANONICAL(R::ROUTE_TRACE t) noexcept {
    if(static_cast<unsigned>(t.start)>static_cast<unsigned>(R::ROUTE_NODE::A))return false;
    return SAME(t,R::GO_FORWARD(t.start))||SAME(t,R::REVERSE_I_UTURN_A());
}
constexpr ROUTE_LAYER CARRY(U route_id,R::ROUTE_TRACE route,
                           WORD_VECTOR from,WORD_VECTOR to) noexcept {
    // STRINGYTOOLONG pattern: original + reversible tagged views.
    return {route_id,from,to,V::PACK(from),V::PACK(to),R::CARRY(route,from,to)};
}
constexpr bool VERIFY(const ROUTE_LAYER& r) noexcept {
    if(!r.route_id||!CANONICAL(r.carried.route)||!R::VALID(r.carried)||
       !R::VERIFY_UNIT(r.from,r.to,r.carried.unit)||
       !V::VERIFY(r.from,r.packed_from)||!V::VERIFY(r.to,r.packed_to))return false;
    for(unsigned i=0;i<COUNT;++i) {
        if(!r.from.lane[i]||!r.to.lane[i])return false;
        if(i!=CUSTODY_ID&&r.from.lane[i]!=r.to.lane[i])return false;
    }
    return r.from.lane[CUSTODY_ID]!=r.to.lane[CUSTODY_ID];
}
// Closing the logical controller does not erase, release or qualify evidence.
constexpr bool SEAL_ROUTE(ROUTE& control,const ROUTE_LAYER& r) noexcept {
    return VERIFY(r)&&control.TERMINATE();
}
struct LASAGNA {
    J::JUSTICE justice;
    P::POLICEWORK policework;
    ROUTE_LAYER route;
    T::TRIAL_BRIDGE trial;
};
enum class STATUS : unsigned char { HOLD, UNKNOWN, CONFLICT, REVIEWABLE };
struct RECEIPT {
    LASAGNA original;
    T::WITNESS trial;
    bool justice_reviewable,policework_reviewable,route_verified,binding_verified;
    STATUS status;
};
constexpr bool BOUND(const LASAGNA& l) noexcept {
    const auto& v=l.route.from.lane;
    return v[CASE_ID]==l.trial.case_id&&v[CLAIM_ID]==l.trial.claim_id&&
           v[CLAIM_ID]==l.policework.claim_id&&v[CLAIM_ID]==l.justice.nuance.theory.claim_id&&
           v[OBSERVATION_ID]==l.policework.wing.observation_id&&
           v[PROVENANCE_ID]==l.policework.wing.provenance_id&&
           v[PROTOCOL_ID]==l.trial.protocol_id&&v[PROTOCOL_ID]==l.policework.protocol_id&&
           v[PROTOCOL_ID]==l.justice.nuance.theory.protocol_id;
}
constexpr RECEIPT REVIEW(const LASAGNA& l) noexcept {
    const auto t=T::PRESERVE(l.trial);
    RECEIPT r{l,t,J::REVIEW(l.justice),
       P::REVIEW(l.policework)==P::STATUS::REVIEWABLE,VERIFY(l.route),BOUND(l),STATUS::HOLD};
    if(l.trial.evidence.proves_yes&&l.trial.evidence.proves_no){r.status=STATUS::CONFLICT;return r;}
    if(t.answer==HUMAN_QUESTION::ANSWER::UNKNOWN){r.status=STATUS::UNKNOWN;return r;}
    if(r.justice_reviewable&&r.policework_reviewable&&r.route_verified&&r.binding_verified&&
       t.status==T::STATUS::REVIEWABLE)r.status=STATUS::REVIEWABLE;
    return r;
}
inline constexpr bool ROUTE_EQUALS_AUTHORITY=false;
inline constexpr bool VECTOR_EQUALS_GUILT=false;
inline constexpr bool AUTOMATED_VERDICT_AUTHORIZED=false;
inline constexpr bool RELEASE_AUTHORIZED=false;
}
