// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_ECOPTIC_MAGISCALE.hpp"
namespace GLONASS::UNICORN::GUARDBAND {
using U=ECOPTIC::U;
struct EVIDENCE {U core{},source{},revision{};bool affinity{},assist{},os_headroom{};};
// Host attestation is not independent verification or native affinity.
// No hardware capabilities inferred from device or ISA names.
constexpr bool admit(const EVIDENCE& e,ECOPTIC::CORE& out) noexcept {
 if(!e.core||!e.source||!e.revision)return false;
 out={e.core,true,e.affinity,e.assist,e.os_headroom};return true;
}
constexpr bool integrated(const EVIDENCE& e) noexcept {
 return e.core&&e.source&&e.revision&&e.affinity&&e.assist&&e.os_headroom;
}
constexpr bool regression() noexcept {
 ECOPTIC::CORE c{};EVIDENCE e{1,2,3,true,true,false};
 return admit(e,c)&&!integrated(e)&&!c.guard_verified&&
 integrated({1,2,3,true,true,true})&&!admit({},c);
}
static_assert(regression());
inline constexpr bool NATIVE_AFFINITY=false,RELEASE_HOLD=true;
}
