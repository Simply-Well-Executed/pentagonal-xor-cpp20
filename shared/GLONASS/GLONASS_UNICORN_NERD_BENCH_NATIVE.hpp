// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_NERD_BENCH.hpp"
#include "GLONASS_UNICORN_OCTAPLEX_NATIVE.hpp"
namespace GLONASS::UNICORN::NERD_BENCH_NATIVE {
using U=unsigned long long;
namespace H=HAODA;
struct INTERVAL {U ticks{},frequency{},payload_bytes{},evaluations{};};
struct RECEIPT {U record{},source{};unsigned tiles{};INTERVAL reference{},optimized{};bool equivalent{};};
// Exact bytes/second = payload_bytes * frequency / ticks.
// Preserve factors separately rather than truncate or overflow.
constexpr bool interval(U begin,U end,U frequency,U tiles,U evaluations,INTERVAL& out) noexcept {
 if(!frequency||end<=begin||!tiles||tiles>~U{0}/4096)return false;
 out={end-begin,frequency,tiles*4096,evaluations};return true;
}
constexpr bool regression() noexcept {
 INTERVAL x{};
 return !interval(1,1,10,1,1,x)&&!interval(1,2,0,1,1,x)&&
 interval(10,20,100,2,512,x)&&x.ticks==10&&x.frequency==100&&
 x.payload_bytes==8192&&x.evaluations==512;
}
static_assert(regression());
inline bool tick(U& out) noexcept {
 LARGE_INTEGER q{};
 if(!QueryPerformanceCounter(&q)||q.QuadPart<0)return false;
 out=static_cast<U>(q.QuadPart);return true;
}
// Paired identical inputs; output arrays are distinct and live across timing.
// Includes raster generation and RGBA packing; excludes validation, affinity,
// allocation and transport. No hardware-memory-traffic claim.
template<unsigned N> bool compare(const SHADERS::JOB (&jobs)[N],unsigned count,
 H::PAGE (&reference)[N],H::PAGE (&optimized)[N],U record,U source,RECEIPT& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!count||count>N||!record||!source||&reference==&optimized)return false;
 LARGE_INTEGER f{};if(!QueryPerformanceFrequency(&f)||f.QuadPart<=0)return false;
 U frequency=static_cast<U>(f.QuadPart),a{},b{},c{},d{},evaluated=0;
 if(!tick(a))return false;
 for(unsigned i=0;i<count;++i){
  const auto& j=jobs[i];const auto& s=j.balloon;TILE t{};::GLONASS::UNICORN::RECEIPT r{};
  if(!raster(s.shape,j.x,j.z,s.ink,s.background,s.revision,t,r))return false;
  SHADERS::pack(t,reference[i]);
 }
 if(!tick(b)||!tick(c))return false;
 for(unsigned i=0;i<count;++i){
  const auto& j=jobs[i];TILE t{};SHADERS::WITNESS w{};
  if(!SHADERS::render(j.balloon,j.x,j.z,t,w))return false;
  SHADERS::pack(t,optimized[i]);evaluated+=w.evaluated;
 }
 if(!tick(d))return false;
 for(unsigned i=0;i<count;++i)if(!H::equal(reference[i],optimized[i]))return false;
 RECEIPT r{};r.record=record;r.source=source;r.tiles=count;r.equivalent=true;
 if(!interval(a,b,frequency,count,U(count)*1024,r.reference)||
 !interval(c,d,frequency,count,evaluated,r.optimized))return false;
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,RELEASE_HOLD=true;
}
