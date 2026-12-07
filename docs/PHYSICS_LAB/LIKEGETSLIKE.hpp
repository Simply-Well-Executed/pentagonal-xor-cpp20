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

// LAMBDA^LAMBDA^LAMBDA^LAMBDA^YANG, right associated.
// Dimensionless positive integer lambda; YANG nonnegative integer.
// Compare against a finite modeled path budget without materializing a tower.
// Saturation is a comparison witness, never an exact tower value.
struct Bound { LONGA value; bool exceeds; };
constexpr Bound power_bound(LONGA base,Bound exponent,LONGA limit) noexcept {
 if(base==1) return {1,1>limit};
 if(exponent.exceeds) return {limit,true};
 LONGA value=1;
 for(LONGA i=0;i<exponent.value;++i) {
  if(value>limit/base) return {limit,true};
  value*=base;
 }
 return {value,value>limit};
}
constexpr bool reaches(LONGA lambda,LONGA yang,LONGA distance) noexcept {
 if(!lambda || !distance) return false;
 Bound e{yang,yang>distance};
 for(unsigned i=0;i<4;++i) e=power_bound(lambda,e,distance);
 return e.exceeds || e.value>=distance;
}
struct Path { LONGA outbound, inbound; bool known; };
enum class Viability : unsigned char { hold, fail, pass };
constexpr Viability lambda_trace(Photon p,Return r,unsigned budget,
 LONGA lambda,LONGA yang,Path path) noexcept {
 if(!path.known) return Viability::hold;
 if(!lambda || !path.outbound || !path.inbound) return Viability::fail;
 if(!reaches(lambda,yang,path.outbound) ||
    !reaches(lambda,yang,path.inbound)) return Viability::fail;
 return matches(p,r,budget)?Viability::pass:Viability::fail;
}
static_assert(reaches(2,1,65536));
static_assert(!reaches(2,1,65537));
static_assert(reaches(2,2,~0ULL));
static_assert(!reaches(1,1,2));
static_assert(lambda_trace(probe,simulate(probe,true,true,0),2,2,1,{65536,65536,true})==Viability::pass);
static_assert(lambda_trace(probe,simulate(probe,true,true,0),2,2,1,{65537,1,true})==Viability::fail);
static_assert(lambda_trace(probe,simulate(probe,true,false,0),2,2,2,{1,1,true})==Viability::fail);
static_assert(lambda_trace(probe,simulate(probe,true,true,0),2,2,2,{0,0,false})==Viability::hold);
// New experimental protocol; earlier two-hop fixtures retained.
// Distances are modeled dimensionless path costs, not physical lengths.
// No actual propagation, amplification, or unknown-distance discovery.


// POLARITY protocol v2: mirror association and two optional budget folds.
// A fold doubles modeled reach, not physical speed or quantum throughput.
enum class Polarity : unsigned char { yin_left, yang_right };
constexpr bool polar_reaches(Polarity p,LONGA lambda,LONGA yang,
 LONGA distance,unsigned folds) noexcept {
 if(!lambda || !distance || folds>2) return false;
 // ceil(distance/2) without overflow; exact threshold comparison.
 for(unsigned i=0;i<folds;++i) distance=distance/2+distance%2;
 if(p==Polarity::yang_right) return reaches(lambda,yang,distance);
 if(p!=Polarity::yin_left) return false;
 // Left association: lambda^lambda^lambda^lambda^yang
 // = lambda^(lambda^3 * yang), where parentheses denote left association
 // in the first expression. YANG=0 resets even an enormous base to 1.
 if(yang==0 || lambda==1) return distance==1;
 Bound e{yang,yang>distance};
 for(unsigned i=0;i<3;++i) {
  if(e.exceeds || e.value>distance/lambda) e={distance,true};
  else e.value*=lambda;
 }
 const auto b=power_bound(lambda,e,distance);
 return b.exceeds || b.value>=distance;
}
constexpr Viability polar_trace(Photon p,Return r,unsigned budget,
 Polarity tx,Polarity rx,LONGA lambda,LONGA yang,Path path,
 unsigned tx_folds,unsigned rx_folds) noexcept {
 if(!path.known) return Viability::hold;
 if(!polar_reaches(tx,lambda,yang,path.outbound,tx_folds) ||
    !polar_reaches(rx,lambda,yang,path.inbound,rx_folds))
  return Viability::fail;
 return matches(p,r,budget)?Viability::pass:Viability::fail;
}
static_assert(polar_reaches(Polarity::yin_left,2,1,256,0));
static_assert(!polar_reaches(Polarity::yin_left,2,1,257,0));
static_assert(polar_reaches(Polarity::yin_left,2,1,1024,2));
static_assert(!polar_reaches(Polarity::yin_left,2,1,1025,2));
static_assert(polar_reaches(Polarity::yang_right,2,1,262144,2));
static_assert(!polar_reaches(Polarity::yang_right,2,1,262145,2));
static_assert(!polar_reaches(Polarity::yin_left,2,0,2,0));
static_assert(polar_trace(probe,simulate(probe,true,true,0),2,
 Polarity::yang_right,Polarity::yin_left,2,1,{65536,1024,true},0,2)==Viability::pass);
static_assert(polar_trace(probe,simulate(probe,true,true,0),2,
 Polarity::yang_right,Polarity::yin_left,2,1,{65536,1025,true},0,2)==Viability::fail);
static_assert(polar_trace(probe,simulate(probe,true,false,0),2,
 Polarity::yang_right,Polarity::yin_left,2,1,{1,1,true},2,2)==Viability::fail);
// Cardinal directions are display aliases only; no physical quantum claim.

}
// Gate-local right is screen-left in the opposed view.
// Symbolic transport fixture only, not physical photons, live network
// traceroute, authenticated custody or verification of canonical VISTA power.
// Native MSVC compilation and integration with existing VISTA pending.
