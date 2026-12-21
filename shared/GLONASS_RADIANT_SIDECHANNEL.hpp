// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_SIDECHANNEL.hpp"
#include "GLONASS_RADIANT_MULTIPLEX.hpp"
namespace GLONASS::RADIANT::SIDECHANNEL {
namespace SC=::GLONASS::SIDECHANNEL;
namespace M=MULTIPLEX;
namespace H=HERTZMARK;
using U=SC::U;
using State=CALCI::State;
// Diagnostic exact logical schedule; no clock synchronization authority.
struct Window {U main{},syn{},ack{},deadline{};CALCI::Seconds duration{};};
constexpr bool window(SC::Q local,SC::Q peer,U main,Window& out) noexcept {
 if(!SC::valid(local)||!SC::same(local,peer)||
 SC::phase(main)!=SC::PHASE::MAIN||main>~U{0}-3)return false;
 SC::PERIOD period{};Window v{};
 if(!SC::third(local,period)||
 CALCI::R::make(false,period.numerator,period.denominator,v.duration.value)!=State::EXACT)return false;
 v.main=main;v.syn=main+1;v.ack=main+2;v.deadline=main+3;
 out=v;return true;
}
// Map modeled elapsed seconds to exact logical tick by flooring 3*h*t.
// Separate from HERTZMARK scheduler counts, RF sample rate and physical time.
constexpr State logical_tick(SC::Q q,CALCI::Seconds elapsed,U& out) noexcept {
 namespace R=CALCI::R;
 if(!SC::valid(q)||!CALCI::nonnegative(elapsed.value))return State::UNDEFINED;
 R::RATIONAL<4> t{},rate{},v{};R::NAT<4> n{},rem{};
 if(R::resize(elapsed.value,t)!=State::EXACT||
 R::make(false,3ULL*q.hz,1,rate)!=State::EXACT||
 R::product(t,rate,v)!=State::EXACT||
 !R::divmod(v.numerator,v.denominator,n,rem))return State::HOLD;
 if(n.limb[2]||n.limb[3])return State::HOLD;
 out=U(n.limb[0])|(U(n.limb[1])<<32);return State::EXACT;
}
// Offline candidate comparison only. Caller supplies independent expected
// symbols and plan; no serialization or binding to a PENTIBIT page implied.
constexpr State compare(const M::Plan& expected,const M::Composite& input,
 const M::S::Block& oracle,bool& out) noexcept {
 for(const auto& x:oracle.value)if(!M::Q::valid(x))return State::UNDEFINED;
 M::Decoded decoded{};auto s=M::decode(expected,input,decoded);
 if(s!=State::EXACT)return s;
 bool same=true;
 for(unsigned k=0;k<M::LANES;++k){
  const auto& a=decoded.bins.value[k];const auto& b=oracle.value[k];
  if(!SOLIDSTAR::equal_exact(a.i.amplitude,b.i.amplitude)||
     !SOLIDSTAR::equal_exact(a.q.amplitude,b.q.amplitude))same=false;
 }
 out=same;return State::EXACT;
}
// No CHANNEL mutation wrapper: SC01 retains exclusive transition semantics.
inline constexpr bool NATIVE_QUALIFIED=false,AUTHENTICATED=false,
 TIMING_ESTABLISHED=false,LIVE_IO=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
