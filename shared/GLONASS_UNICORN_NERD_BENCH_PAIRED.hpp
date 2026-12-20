// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_NERD_BENCH_NATIVE.hpp"
#include "GLONASS_UNICORN_OCTAPLEX_GUARDED.hpp"
namespace GLONASS::UNICORN::NERD_BENCH_PAIRED {
namespace B=NERD_BENCH_NATIVE;
namespace G=OCTAPLEX_GUARDED;
namespace H=HAODA;
using U=B::U;
inline constexpr unsigned MAX_PAIRS=8;
// Exact speedup ratio, reference elapsed / optimized elapsed, same frequency.
struct RATIO {U numerator{},denominator{};};
struct PAIR {B::RECEIPT timing{};G::REPORT affinity{};};
struct SERIES {PAIR pairs[MAX_PAIRS]{};unsigned count{};U source{},last_record{},frequency{};};
constexpr bool valid(const B::RECEIPT& r) noexcept {
 return r.record&&r.source&&r.tiles&&r.tiles<=64&&r.equivalent&&
 r.reference.frequency&&r.reference.frequency==r.optimized.frequency&&
 r.reference.ticks&&r.optimized.ticks&&
 r.reference.payload_bytes==U(r.tiles)*4096&&r.optimized.payload_bytes==r.reference.payload_bytes&&
 r.reference.evaluations==U(r.tiles)*1024&&r.optimized.evaluations<=r.reference.evaluations;
}
constexpr bool speedup(const B::RECEIPT& r,RATIO& out) noexcept {
 if(!valid(r))return false;
 out={r.reference.ticks,r.optimized.ticks};return true;
}
constexpr bool append(SERIES& s,const PAIR& p) noexcept {
 const auto& r=p.timing;
 if(s.count>=MAX_PAIRS||!valid(r)||!p.affinity.restored||!p.affinity.work||
 !p.affinity.placement.observed||!p.affinity.placement.core||
 (s.count&&(s.source!=r.source||s.frequency!=r.reference.frequency||r.record<=s.last_record)))return false;
 s.pairs[s.count++]=p;s.source=r.source;s.last_record=r.record;s.frequency=r.reference.frequency;
 return true;
}
// All arrays are caller-owned scratch. No published receipt on failure.
// Same jobs, same calling logical processor, exact comparison outside timing.
// External bytes must include other allocations, stack and OS costs, excluding
// the explicitly counted arrays. No process memory measurement is implied.
template<unsigned N> G::RESULT measure(G::DISPATCH& dispatch,G::NATIVE& backend,
 OCTAPLEX_NATIVE::TARGET target,const SHADERS::JOB (&jobs)[N],unsigned count,
 H::PAGE (&reference)[N],H::PAGE (&optimized)[N],U record,U source,U external,
 PAIR& out) noexcept {
 static_assert(N>=1&&N<=64);
 constexpr U arrays=sizeof(jobs)+sizeof(reference)+sizeof(optimized);
 if(external>~U{0}-arrays-sizeof(PAIR)-sizeof(B::RECEIPT))return G::RESULT::REJECTED;
 B::RECEIPT timing{};
 auto work=[&]() noexcept {return B::compare(jobs,count,reference,optimized,record,source,timing)&&valid(timing);};
 G::REPORT affinity{};
 auto result=dispatch.run(backend,target,external+arrays+sizeof(PAIR)+sizeof(B::RECEIPT),work,affinity);
 if(result==G::RESULT::OK)out={timing,affinity};
 return result;
}
constexpr bool regression() noexcept {
 B::RECEIPT r{1,2,2,{120,1000,8192,2048},{80,1000,8192,1000},true};
 RATIO x{};if(!speedup(r,x)||x.numerator!=120||x.denominator!=80)return false;
 SERIES s{};PAIR p{r,{{1,0,0,true},true,true}};
 if(!append(s,p)||append(s,p)||s.count!=1)return false;
 ++p.timing.record;p.affinity.restored=false;if(append(s,p))return false;
 p.affinity.restored=true;p.timing.optimized.payload_bytes=1;if(append(s,p))return false;
 p.timing.optimized.payload_bytes=8192;p.timing.optimized.ticks=0;if(append(s,p))return false;
 p.timing.optimized.ticks=80;p.timing.optimized.frequency=999;if(append(s,p))return false;
 p.timing.optimized.frequency=1000;p.timing.equivalent=false;if(append(s,p))return false;
 p.timing.equivalent=true;
 for(unsigned i=1;i<MAX_PAIRS;++i){p.timing.record=i+1;if(!append(s,p))return false;}
 ++p.timing.record;return !append(s,p)&&s.count==MAX_PAIRS;
}
static_assert(regression());
// Synthetic receipts are fixtures, not measurements. Native host must supply
// exact-head build, clock and hardware provenance, warmup/order controls,
// and raw repeated observations. No speedup or throughput is asserted.
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,RELEASE_HOLD=true;
}
