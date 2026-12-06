/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_AIRGAP_HPP
#define SWE_OCEANSTREAM_AIRGAP_HPP
#include "OCEANSTREAM_PHOTON_SEGMENT_ROUTING.hpp"
namespace OCEANSTREAM::ACCESSABLE_ADAPTIVE_GLONASS {
using U64=unsigned long long;static_assert(sizeof(U64)==8);namespace P=PHOTON_ROUTING;namespace R=GOLGEYE_RESERVATION;
// Fixed-width value contract, not an authenticated receipt or wire ABI.
struct SIGNAL_REVIEW { U64 workload{},protocol{},source_receipt{},cell_record{},signal_record{}; bool reviewable{}; };
enum class STATE:unsigned char{HOLD,PREVIEW,REVIEWABLE,CONFLICT};
template<unsigned N>struct HEAD_RECEIPT{P::PHOTON<N> original{};U64 island{},reservation{},event_record{};STATE state{};bool attestation_requested{};SIGNAL_REVIEW signal{};};
template<unsigned N,unsigned M>constexpr HEAD_RECEIPT<N> HEAD(const P::PHOTON<N>& plan,const R::POOL<M>& pool,U64 reservation,const SIGNAL_REVIEW& signal,U64 event_record,bool request_attestation) noexcept{
 HEAD_RECEIPT<N> out{};out.original=plan;out.reservation=reservation;out.signal=signal;
 if(plan.state!=P::STATE::PLANNED||plan.count!=N||!event_record||!reservation||!R::INTEGRITY(pool))return out;
 const R::ENTRY* entry=nullptr;for(unsigned i=0;i<pool.used;++i)if(pool.ledger[i].original.photon==reservation)entry=&pool.ledger[i];
 if(!entry||entry->phase!=R::PHASE::RESERVED)return out;
 const auto& r=entry->original;out.island=r.island;
 const P::SEGMENT* segment=nullptr;for(const auto& s:plan.segments)if(s.identity==r.island){if(segment){out.state=STATE::CONFLICT;return out;}segment=&s;}
 if(!segment||!segment->dependency_ready||segment->completed||segment->held||segment->lane==P::LANE::HOLD||
 r.workload!=segment->workload||r.protocol!=plan.protocol||r.route_revision!=plan.revision||r.resource_receipt!=plan.resource_receipt||r.expected_generation!=plan.pool_generation||
 r.demand.chips!=segment->demand.chips||r.demand.jewels!=segment->demand.jewels||r.demand.bus!=segment->demand.bus){out.state=STATE::CONFLICT;return out;}
 if(signal.workload!=r.workload||signal.protocol!=r.protocol||signal.source_receipt!=segment->work_receipt){out.state=STATE::CONFLICT;return out;}
 if(!signal.reviewable||!signal.cell_record||!signal.signal_record||signal.signal_record!=signal.source_receipt)return out;
 out.event_record=event_record;out.attestation_requested=request_attestation;out.state=STATE::REVIEWABLE;return out;
}
// HEAD is review only, not durable publication or queue admission.
// The trusted external adapter must establish the signal review; the POD alone is not proof.
// TAIL caller must independently verify completion and release through R::TRANSITION.
template<unsigned N,unsigned E,unsigned M>constexpr P::PHOTON<N> TAIL_PREVIEW(const HEAD_RECEIPT<N>& head,const MOSS::TOPOLOGY::GRAPH<N,E>& graph,const ADAPTIVE_GLONASS::ESTIMATE<WIDE_RATIO::WORD>(&estimates)[N],const P::WORK(&work)[N],const R::POOL<M>& pool,U64 identity,U64 revision,U64 resource_receipt,unsigned chip_limit,unsigned bus_width) noexcept{
 if(head.state!=STATE::REVIEWABLE||identity<=head.original.identity||!revision||!resource_receipt||resource_receipt==head.original.resource_receipt||pool.generation<=head.original.pool_generation)return {};
 bool released=false;U64 completion=0;
 for(unsigned i=0;i<pool.used;++i){const auto& e=pool.ledger[i];if(e.original.photon==head.reservation&&e.original.island==head.island&&e.phase==R::PHASE::RELEASED){released=true;completion=e.completion_receipt;}}
 if(!released||!completion)return {};
 bool matched=false;for(const auto& w:work)if(w.identity==head.island&&w.completion_receipt==completion)matched=true;
 if(!matched)return {};
 return P::PLAN(graph,estimates,work,pool,identity,head.original.identity,revision,head.original.protocol,resource_receipt,chip_limit,bus_width);
}
inline constexpr bool PHYSICAL_PHOTON_IO_IMPLEMENTED=false,TPM_HARDWARE_IO_IMPLEMENTED=false,SIGNAL_AUTHORIZES_EXECUTION=false,RELEASE_AUTHORIZED=false;
}
#endif
