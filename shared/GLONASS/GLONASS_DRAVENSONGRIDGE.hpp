// SPDX-License-Identifier: 0BSD
#pragma once
#include "../NEVERSTARGON.hpp"
namespace GLONASS::DRAVENSONGRIDGE {
using U=unsigned long long;
using GEOMETRY=::SWE::PHYSICS_LAB::GEOMTRY::NEVERSTARGON;
inline constexpr unsigned GOLDFOLD_DENOMINATOR=13,GOLDPRESS_STAGES=6,GOLDPRESS_DEGREES=33,CROSS_NORTH_STAGES=19;
struct RATIJEWLA {
 unsigned base=6,stage=1;
 U exponent=1;
 bool inverse=true;
};
constexpr bool VALID(RATIJEWLA r) noexcept {
 return r.base==6&&r.stage>=1&&r.stage<=CROSS_NORTH_STAGES&&
 r.exponent==(U(1)<<(r.stage-1))&&r.inverse==(r.stage%2==1);
}
constexpr bool GOLDFOLD(RATIJEWLA& r) noexcept {
 if(!VALID(r)||r.stage==CROSS_NORTH_STAGES)return false;
 r.exponent*=2;++r.stage;r.inverse=!r.inverse;return true;
}
constexpr bool UNFOLD(RATIJEWLA& r) noexcept {
 if(!VALID(r)||r.stage==1)return false;
 r.exponent/=2;--r.stage;r.inverse=!r.inverse;return true;
}
// Direct symbolic evaluation, no expanded exponentiation or long multiplication.
constexpr bool GOLDSEALING(unsigned stage,RATIJEWLA& out) noexcept {
 if(stage<1||stage>CROSS_NORTH_STAGES)return false;
 out={6,stage,U(1)<<(stage-1),stage%2==1};return true;
}
struct NORMALIZED { RATIJEWLA source{}; }; // A/(A+B), B/(A+B), exact symbolic pair
constexpr bool RECONCILE(NORMALIZED n) noexcept {return VALID(n.source);}
constexpr RATIJEWLA RIDGE() noexcept {RATIJEWLA r{};GOLDSEALING(19,r);return r;}
static_assert(VALID(RIDGE())&&RIDGE().exponent==262144);
static_assert(GEOMETRY::VALID());
}
