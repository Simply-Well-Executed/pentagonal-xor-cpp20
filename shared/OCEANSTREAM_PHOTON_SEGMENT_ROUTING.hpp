/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_PHOTON_SEGMENT_ROUTING_HPP
#define SWE_OCEANSTREAM_PHOTON_SEGMENT_ROUTING_HPP
#include "OCEANSTREAM_ADAPTIVE_GLONASS.hpp"
#include "OCEANSTREAM_GOLGEYE_RESERVATION.hpp"
namespace OCEANSTREAM::PHOTON_ROUTING {
using U64=unsigned long long;namespace A=ADAPTIVE_GLONASS;namespace R=GOLGEYE_RESERVATION;namespace T=MOSS::TOPOLOGY;
enum class LANE:unsigned char{HOLD,CHIPS,JEWELS};
enum class INSTRUCTION:unsigned char{HOLD,RETAIN,GROW,SHRINK,SWITCH};
enum class STATE:unsigned char{HOLD,INVALID,PLANNED};
struct WORK{U64 identity{},workload{},revision{},receipt{},completion_receipt{};unsigned required_bytes{},current_bytes{};LANE current{};};
struct SEGMENT{U64 identity{},workload{},work_receipt{};A::C::NUMBER scheduling_float{},earliest_start{};LANE lane{};INSTRUCTION instruction{};R::VECTOR demand{};unsigned payload_bytes{},bus_width{};bool dependency_ready{},critical{},held{},completed{};};
template<unsigned N>struct PHOTON{U64 identity{},predecessor{},revision{},protocol{},resource_receipt{},pool_generation{};STATE state{};SEGMENT segments[N]{};unsigned count{};};
constexpr bool VALID_BUS(unsigned n) noexcept{return n==1||n==2||n==4||n==8;}
constexpr bool PREFERRED(const SEGMENT& a,const SEGMENT& b) noexcept{if(a.dependency_ready!=b.dependency_ready)return a.dependency_ready;const auto f=A::C::COMPARE(a.scheduling_float,b.scheduling_float);if(f)return f<0;const auto t=A::C::COMPARE(a.earliest_start,b.earliest_start);return t?t<0:a.identity<b.identity;}
template<unsigned N,unsigned E,unsigned P>constexpr PHOTON<N> PLAN(const T::GRAPH<N,E>& graph,const A::ESTIMATE<A::R::WORD>(&estimates)[N],const WORK(&work)[N],const R::POOL<P>& pool,U64 identity,U64 predecessor,U64 revision,U64 protocol,U64 resource_receipt,unsigned chip_limit,unsigned bus_width) noexcept{
 PHOTON<N> out{};out.identity=identity;out.predecessor=predecessor;out.revision=revision;out.protocol=protocol;out.resource_receipt=resource_receipt;out.pool_generation=pool.generation;
 if(!identity||identity<=predecessor||!revision||!protocol||!resource_receipt||!chip_limit||chip_limit>16||!VALID_BUS(bus_width)||!R::INTEGRITY(pool)){out.state=STATE::INVALID;return out;}
 const auto schedule=A::CALCULATE(graph,estimates,revision,A::WIDE{});if(schedule.state!=A::STATE::EXACT)return out;
 unsigned wi[N]{},si[N]{};
 for(unsigned i=0;i<N;++i){unsigned w=N,s=N;for(unsigned j=0;j<N;++j){if(work[j].identity==graph.identity[i]){if(w!=N){out.state=STATE::INVALID;return out;}w=j;}if(schedule.identity[j]==graph.identity[i])s=j;}if(w==N||s==N){out.state=STATE::INVALID;return out;}
 const auto& x=work[w];if(!x.workload||!x.receipt||x.revision!=revision||!x.required_bytes||x.required_bytes>16||x.current_bytes>16||x.current>LANE::JEWELS)return out;wi[i]=w;si[i]=s;}
 for(unsigned i=0;i<N;++i){const auto& w=work[wi[i]];const auto& time=schedule.window[si[i]];SEGMENT s{};s.identity=w.identity;s.workload=w.workload;s.work_receipt=w.receipt;s.bus_width=bus_width;s.completed=w.completion_receipt!=0;s.dependency_ready=true;s.critical=time.critical;
 const auto f=CHIP_JEWEL::SHRINK(time.FLOAT),t=CHIP_JEWEL::SHRINK(time.ES);if(f.state!=CHIPS::STATE::EXACT||t.state!=CHIPS::STATE::EXACT)return out;s.scheduling_float=f.value;s.earliest_start=t.value;
 for(unsigned e=0;e<graph.used;++e)if(graph.edges[e].dependent==i&&!work[wi[graph.edges[e].prerequisite]].completion_receipt)s.dependency_ready=false;
 if(s.completed&&!s.dependency_ready){out.state=STATE::INVALID;return out;}
 for(unsigned j=0;j<pool.used;++j){const auto& p=pool.ledger[j];if(p.original.island==w.identity&&p.original.workload==w.workload&&(p.phase==R::PHASE::RESERVED||p.phase==R::PHASE::ACTIVE)){if(s.completed||p.original.protocol!=protocol||p.original.route_revision!=revision){out.state=STATE::INVALID;return out;}s.held=true;}}
 out.segments[out.count++]=s;}
 for(unsigned i=0;i<N;++i)for(unsigned j=i+1;j<N;++j)if(PREFERRED(out.segments[j],out.segments[i])){const auto tmp=out.segments[i];out.segments[i]=out.segments[j];out.segments[j]=tmp;}
 auto free=pool.available;
 for(unsigned i=0;i<N;++i){auto& s=out.segments[i];if(s.completed||s.held)continue;const WORK* w=nullptr;for(const auto& x:work)if(x.identity==s.identity)w=&x;if(!w)return out;
 if(free.bus&&w->required_bytes<=chip_limit&&w->required_bytes<=free.chips){s.lane=LANE::CHIPS;s.payload_bytes=w->required_bytes;s.demand={w->required_bytes,0,1};}
 else if(free.bus&&free.jewels){s.lane=LANE::JEWELS;s.payload_bytes=16;s.demand={0,1,1};}
 if(s.lane==LANE::HOLD)continue;
 s.instruction=s.payload_bytes>w->current_bytes?INSTRUCTION::GROW:s.payload_bytes<w->current_bytes?INSTRUCTION::SHRINK:s.lane!=w->current?INSTRUCTION::SWITCH:INSTRUCTION::RETAIN;
 if(s.dependency_ready)free=R::SUBTRACT(free,s.demand);
 }
 out.state=STATE::PLANNED;return out;
}
// Recompute PLAN against the live snapshot before calling this adapter. External
// serialized owner must bind the supplied source receipts and authenticate them.
template<unsigned N,unsigned P>constexpr R::RESULT RESERVE_FIRST(const PHOTON<N>& plan,R::POOL<P>& pool,U64 reservation_id) noexcept{
 if(plan.state!=STATE::PLANNED||plan.count!=N||plan.pool_generation!=pool.generation)return R::RESULT::CONFLICT;
 for(const auto& s:plan.segments){if(s.completed||s.held)continue;if(!s.dependency_ready||s.lane==LANE::HOLD)return R::RESULT::HOLD;return R::RESERVE(pool,{reservation_id,s.identity,s.workload,plan.protocol,plan.revision,plan.resource_receipt,plan.pool_generation,s.demand});}return R::RESULT::HOLD;
}
inline constexpr bool SIGNAL_AUTHORIZES_EXECUTION=false,PLANNING_MUTATES_RESOURCE_POOL=false;
}
#endif
