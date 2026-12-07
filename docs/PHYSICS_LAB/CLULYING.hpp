// SPDX-License-Identifier: 0BSD
#pragma once
#include "QUANTUM_NIC.hpp"
namespace CLULYING {
using U=unsigned long long;
inline constexpr unsigned target_hz=300, phases=2, event_rate=600;
inline constexpr bool helium_palladium=true, helium_resistor=false, helium_battery=false, helium_gpu=false;
inline constexpr bool resonance_verified=false, circuit_qualified=false;
struct Time { U numerator; unsigned denominator; QUANTUM_NIC::Phase phase; bool valid; };
constexpr Time tick(U q) noexcept {auto w=QUANTUM_NIC::window(q);return {q,event_rate,w.phase,w.valid};}
static_assert(tick(1).denominator==600&&tick(1).phase==QUANTUM_NIC::Phase::JERK);
static_assert(tick(2).phase==QUANTUM_NIC::Phase::TWERK);
}
