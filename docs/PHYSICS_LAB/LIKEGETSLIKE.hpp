// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIGBANG_MODEL_MODEL.hpp"
namespace LIKEGETSLIKE {
using namespace BIGBANG_TEMPORAL;
enum class Port : unsigned char { local_left, local_right };
struct Photon { LONGA id, left, right, expected_and; unsigned level; Port port; };
struct Return { Photon launch; LONGA observed_and; unsigned hops; bool reached, returned; };
constexpr bool matches(Photon p, Return r, unsigned budget) noexcept {
 return p.id!=0 && p.level==23 && p.port==Port::local_right &&
 integrity({p.left,true}) && integrity({p.right,true}) &&
 p.expected_and==(p.left&p.right) &&
 r.reached && r.returned && r.hops==2 && r.hops<=budget &&
 r.launch.id==p.id && r.launch.left==p.left && r.launch.right==p.right &&
 r.launch.expected_and==p.expected_and && r.launch.level==p.level &&
 r.launch.port==p.port && r.observed_and==p.expected_and;
}
// Explicit simulated transport; a missing leg never implies a zero signal.
constexpr Return simulate(Photon p,bool outbound,bool inbound,LONGA observed) noexcept {
 if(!outbound) return {};
 return {p,observed,inbound?2u:1u,true,inbound};
}
constexpr bool composition(Route route,Photon p,Return r,unsigned budget) noexcept {
 return matches(p,r,budget) && p.id==route.witness_id &&
 p.left==route.left.ancestry && p.right==route.right.ancestry &&
 valid_route(route);
}
inline constexpr Photon probe{1,32,8192,0,23,Port::local_right};
static_assert(matches(probe,simulate(probe,true,true,0),2));
static_assert(composition(forward,probe,simulate(probe,true,true,0),2));
static_assert(!matches(probe,simulate(probe,false,true,0),2));
static_assert(!matches(probe,simulate(probe,true,false,0),2));
static_assert(!matches(probe,simulate(probe,true,true,1),2));
static_assert(!matches(probe,simulate(probe,true,true,0),1));
inline constexpr Photon overlap{3,32,32,32,23,Port::local_right};
static_assert(matches(overlap,simulate(overlap,true,true,32),2));
static_assert(!composition({founder(5),founder(5),founder(5),3},
 overlap,simulate(overlap,true,true,32),2));
}
// Gate-local right is screen-left in the opposed view.
// Symbolic transport fixture only, not physical photons, live network
// traceroute, authenticated custody or verification of canonical VISTA power.
// Native MSVC compilation and integration with existing VISTA pending.
