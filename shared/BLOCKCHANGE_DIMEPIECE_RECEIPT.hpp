// SPDX-License-Identifier: 0BSD
#pragma once
#include "DIMEPIECE.hpp"
#include "BLOCKCHANGE_THAIZARKEEPERS_RECEIPT.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE::CUSTODY {
namespace D=::GLONASS::DIMEPIECE;
namespace A=ARCHIVE;
// Explicit external mapping: receipt source identifies a custody record,
// not necessarily a catalog, object, actor or clock source.
struct BINDING {
 D::T::KEY key{};
 U source{},revision{},protocol{},clock_source{};
};
constexpr bool valid(const BINDING& b,const OBSERVATION& o) noexcept {
 const auto& q=o.receipt.request;
 return D::T::valid(b.key)&&b.source&&b.revision&&b.protocol&&b.clock_source&&
 b.source==q.source&&b.revision==q.revision&&b.key.revision==q.revision;
}
constexpr D::STATUS prepare(const OBSERVATION& o,const BINDING& b,
 D::RECORD& out,const D::T::WITNESS (&w)[7],D::T::FOLD fold) noexcept {
 if(!valid(b,o))return D::STATUS::CONTRADICTED;
 A::WIRE wire{};
 if(!A::encode(o,wire))return D::STATUS::CONTRADICTED;
 const auto stamp=D::T::harvest({D::T::MODE::ALL,b.protocol,b.clock_source},true,
 b.key,fold,w,&o.receipt.request.clock);
 if(stamp.status==D::T::STATUS::CONTRADICTED)return D::STATUS::CONTRADICTED;
 if(stamp.status!=D::T::STATUS::READY)return D::STATUS::HOLD;
 auto candidate=out;
 candidate.stamp=stamp.stamp;
 candidate.extent=A::SIZE;
 candidate.source_record=b.source;
 if(!D::seal(candidate,wire.bytes,A::SIZE))return D::STATUS::CONTRADICTED;
 out=candidate;return D::STATUS::INTEGRITY_READY;
}
// Review independently retained seal and preceding record; never promote
// diagnostic observation or logical time into durable/trusted evidence.
constexpr D::STATUS inspect(const OBSERVATION& o,const BINDING& b,
 const D::RECORD& record,const D::RECORD* prior,const H::Digest* independent,
 const D::T::WITNESS (&w)[7],D::T::FOLD fold) noexcept {
 if(!valid(b,o)||!D::T::same(record.stamp.key,b.key)||
 record.stamp.protocol!=b.protocol||record.stamp.clock_source!=b.clock_source||
 record.source_record!=b.source||record.extent!=A::SIZE||
 record.stamp.clock.seconds!=o.receipt.request.clock.seconds||
 record.stamp.clock.femtoseconds!=o.receipt.request.clock.femtoseconds)
 return D::STATUS::CONTRADICTED;
 A::WIRE wire{};D::T::WITNESS gates[7]{};
 if(!A::encode(o,wire)||!D::T::fold(fold,w,gates))return D::STATUS::CONTRADICTED;
 return D::inspect(record,prior,wire.bytes,A::SIZE,true,independent,gates).state;
}
inline constexpr bool RELEASE_HOLD=true;
}
