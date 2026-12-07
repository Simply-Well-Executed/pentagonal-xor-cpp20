// SPDX-License-Identifier: 0BSD
#pragma once
namespace COOKBOOK_COTS {
inline constexpr unsigned stations=6, per_station=3, capabilities=18;
enum class Command : unsigned char { start, hold, report, stop };
enum class Witness : unsigned char { unknown, fail, pass };
struct Gate { Witness equipment, safety, training, measurement; };
constexpr unsigned id(unsigned s,unsigned i) noexcept {
return s<stations && i<per_station ? s*per_station+i+1 : 0;
}
constexpr bool ready(Gate g) noexcept {
return g.equipment==Witness::pass && g.safety==Witness::pass &&
g.training==Witness::pass && g.measurement==Witness::pass;
}
static_assert(stations*per_station==capabilities);
static_assert(id(0,0)==1 && id(5,2)==18 && id(6,0)==0);
static_assert(!ready({Witness::unknown,Witness::pass,Witness::pass,Witness::pass}));
}
// Native MSVC validation pending.
