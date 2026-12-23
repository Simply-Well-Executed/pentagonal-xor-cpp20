// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_ADMITTED_SOURCE.hpp"
namespace PRINTEXAS::FART_DREAM_STAGE {
namespace A=FART_ADMITTED_SOURCE;namespace R=FART_RX_DREAM;
namespace D=RX_DREAM::D;namespace C=RX_DREAM::C;namespace M=MEMORY_ADMISSION;
// One admitted source, one serialized session, existing reservation and
// credit authority. No synthesized reservation, credit, or publication.
template<unsigned N,unsigned K>
D::STATE stage(M::BUDGET& budget,A::SOURCE& source,D::SESSION<N>& session,
 const D::SEGMENT& segment,const D::R::POOL<K>& pool,
 R::U first,unsigned count) noexcept {
 M::BUDGET::LEASE scratch;
 if(!budget.reserve(sizeof(R::BATCH)+sizeof(R::CMY_SEGMENT)+4096,scratch))return D::STATE::HOLD;
 R::BATCH batch{};R::CMY_SEGMENT bytes{};
 if(!source.prepare(first,count,batch)||!R::cmy(batch,bytes))return D::STATE::HOLD;
 const auto& page=batch.page;const auto& p=segment.reservation;
 C::COUNTER offset{},total{};
 if(!offset.ADD(bytes.offset)||!total.ADD(RX_DREAM::BYTES(page))||
 p.source_receipt!=page.acquisition||p.revision!=page.revision||p.protocol!=page.protocol||
 !C::SAME(total,p.measured)||!C::SAME(offset,segment.offset))return D::STATE::CONTRADICTION;
 return D::STAGE(session,segment,pool,bytes.bytes,bytes.length);
}
inline constexpr bool RELEASE_HOLD=true;
}
