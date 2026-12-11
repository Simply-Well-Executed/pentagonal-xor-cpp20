// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO.hpp"
namespace GLONASS::TRAFFICSTAR {
namespace C=CONCERTO;namespace R=C::R;
using U=R::U;
template<unsigned N> using Q=R::RATIONAL<N>;
inline constexpr bool RELEASE_HOLD=true;
enum class FACE:unsigned { FLOW,SPEED,OCCUPANCY,CAPACITY,INCIDENT };
struct SCOPE {U station{},direction{},protocol{},origin{};};
constexpr bool valid(SCOPE s)noexcept{return s.station&&s.direction&&s.protocol&&s.origin;}
constexpr bool same(SCOPE a,SCOPE b)noexcept{return valid(a)&&valid(b)&&a.station==b.station&&a.direction==b.direction&&a.protocol==b.protocol&&a.origin==b.origin;}
template<unsigned N> constexpr bool nonnegative(const Q<N>&q)noexcept{return R::accounting(q)&&!q.negative;}
template<unsigned N> constexpr bool compare(const Q<N>&a,const Q<N>&b,int&out)noexcept{
 if(!nonnegative(a)||!nonnegative(b))return false;
 Q<2*N>x{},y{};R::NAT<2*N>l{},r{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT||!R::mul(x.numerator,y.denominator,l)||!R::mul(y.numerator,x.denominator,r))return false;
 out=R::cmp(l,r);return true;
}
// Counts and capacities are vehicles per 300-second interval, not veh/hour.
// Flow face records upstream arrivals, not downstream detector throughput.
// Incident evidence is separate from any model-based anomaly.
template<unsigned N> struct OBSERVATION {
 SCOPE scope{};U start{},source[5]{};unsigned witnessed{};
 Q<N> arrivals{},speed_mph{},occupancy{},capacity{};bool incident{};
};
template<unsigned N> constexpr bool valid(const OBSERVATION<N>&o)noexcept{
 if(!valid(o.scope)||o.start%300||o.witnessed!=31)return false;
 for(auto s:o.source)if(!s)return false;
 Q<N>one{};int cmp=0;
 return nonnegative(o.arrivals)&&nonnegative(o.speed_mph)&&nonnegative(o.occupancy)&&nonnegative(o.capacity)&&
 R::make(false,1,1,one)==R::STATE::EXACT&&compare(o.occupancy,one,cmp)&&cmp<=0;
}
}
