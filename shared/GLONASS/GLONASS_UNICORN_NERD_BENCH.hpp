// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_JUGGLER.hpp"
#include "GLONASS_UNICORN_GUARDBAND.hpp"
#include "GLONASS_UNICORN_OC7.hpp"
namespace GLONASS::UNICORN::NERD_BENCH {
using U=unsigned long long;
struct SAMPLE {U record{},clock_source{},begin_ns{},end_ns{},payload_bytes{},memory_bytes{},wire_bytes{};bool observed{};};
struct RATE {U bytes{},nanoseconds{};}; // exact bytes/ns; multiply by 1e9 for B/s
struct RECEIPT {U record{},clock_source{};RATE payload{},memory{},wire{};};
constexpr bool measure(const SAMPLE& s,RECEIPT& out) noexcept {
 if(!s.observed||!s.record||!s.clock_source||s.end_ns<=s.begin_ns)return false;
 U n=s.end_ns-s.begin_ns;
 out={s.record,s.clock_source,{s.payload_bytes,n},{s.memory_bytes,n},{s.wire_bytes,n}};return true;
}
constexpr bool meets(RATE r,U target,bool& out) noexcept {
 if(!r.nanoseconds||r.bytes>~U{0}/1000000000ULL||
 (target&&r.nanoseconds>~U{0}/target))return false;
 out=r.bytes*1000000000ULL>=target*r.nanoseconds;return true;
}
constexpr bool regression() noexcept {
 RECEIPT r{};bool pass=false;
 return !measure({},r)&&measure({1,2,10,1000000010,1000000000,2000000000,45360000,true},r)&&
 meets(r.payload,OC7::LOCAL_TARGET,pass)&&pass&&meets(r.wire,OC7::LOCAL_TARGET,pass)&&!pass;
}
static_assert(regression());
// Synthetic fixture above is not a measured observation.
// Host must compile and run this entrypoint with MSVC and record receipts.
inline bool SILVERHAND() noexcept {
 return SHADERS::regression()&&JUGGLER::regression()&&
 HAODA::regression()&&HAODA::FIVE_LANES::regression()&&HAODA::TORNRADAM::regression()&&
 HAODA::MEMORYGON::regression()&&ECOPTIC::regression()&&ENDLESS_COREAO::regression()&&
 GUARDBAND::regression()&&OC7::regression()&&regression();
}
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,RELEASE_HOLD=true;
}
