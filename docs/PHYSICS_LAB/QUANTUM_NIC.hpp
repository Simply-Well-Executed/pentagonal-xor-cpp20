// SPDX-License-Identifier: 0BSD
#pragma once
#include "TWERK.hpp"
namespace QUANTUM_NIC {
using namespace GOLDENFOLD;
namespace Q=SWE::NETWORK_PRIME::QUANTUM;
enum class Stream: unsigned char { command, geometry, framebuffer, witness };
enum class Phase: unsigned char { TWERK, JERK };
struct Window { U half_tick; Phase phase; bool valid; };
constexpr Window window(U q) noexcept {return {q,(q&1)?Phase::JERK:Phase::TWERK,q!=0};}
struct GraphicsWord { TJALONGA_INIT::Packet packet; Stream stream; U half_tick; unsigned index; bool valid; };
constexpr GraphicsWord transmit(Plan p,NI::Port port,Stream s,U q,unsigned index,U word) noexcept {
 if(!p.valid||!q||static_cast<unsigned>(s)>3)return {};
 auto packet=TJALONGA_INIT::send(p,port,word);
 return {packet,s,q,index,packet.valid};
}
constexpr TJALONGA_INIT::Result receive(Plan p,NI::Port port,GraphicsWord w,Stream s,U q,unsigned index) noexcept {
 if(!w.valid||!q||static_cast<unsigned>(s)>3||w.stream!=s||w.half_tick!=q||w.index!=index)return {};
 return TJALONGA_INIT::receive(p,port,w.packet);
}
constexpr bool state_valid(Q::QUBIT q) noexcept {return Q::PING(q);}
constexpr Q::QUBIT state_flip(Q::QUBIT q) noexcept {return Q::FLIP(q);}
constexpr bool practum() noexcept {
 const Mode modes[]{Mode::quad16,Mode::octo24,Mode::hexa32};
 for(auto m:modes){auto p=theory(m,fixture,2,1);for(unsigned s=0;s<4;++s){auto stream=static_cast<Stream>(s);auto w=transmit(p,NI::Port::north,stream,1,7,mask(p.p));auto r=receive(p,NI::Port::south,w,stream,1,7);if(!r.valid||r.value!=mask(p.p)||receive(p,NI::Port::south,w,stream,2,7).valid||receive(p,NI::Port::south,w,stream,1,8).valid)return false;}}
 return state_valid(Q::Q)&&state_valid(state_flip(Q::Q))&&window(1).phase==Phase::JERK&&window(2).phase==Phase::TWERK;
}
static_assert(practum());
inline constexpr unsigned reference_hz=300, combined_events_per_second=600;
inline constexpr bool physical_quantum=false, hardware_qualified=false;
// Classical graphics transport model; not a PCIe controller, GPU driver,
// quantum network, authenticated link, or measured display refresh rate.
}
