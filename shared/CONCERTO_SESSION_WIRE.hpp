// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_WIRE_STREAM.hpp"
namespace GLONASS::CONCERTO::SESSION_WIRE {
namespace S=WIRE_STREAM;
namespace M=S::M;
namespace K=S::K;
namespace W=S::W;
namespace H=S::H;
using Byte=S::Byte;
using STATUS=S::STATUS;
// Canonical SESSION transport: existing catalog bytes followed by sidecars.
// No additional header, no physical BANKED/BACKCAP archive serialization.
struct PLAN {U catalog{},sidecars{},total{};};
constexpr STATUS plan(const S::SESSION& s,PLAN& out) noexcept {
 S::VIEW v{};const auto q=S::inspect(s,v);if(q!=STATUS::EXACT)return q;
 const U c=M::extent(s.count);
 if(!c||v.consumed>~U(0)-c)return STATUS::HOLD;
 out={c,v.consumed,c+v.consumed};return STATUS::EXACT;
}
// Caller provides disjoint output and immutable input for entire operation.
// No partial output on validation failure; no allocation.
constexpr STATUS encode(const S::SESSION& s,Byte* dst,U capacity,U& written) noexcept {
 PLAN p{};const auto q=plan(s,p);if(q!=STATUS::EXACT)return q;
 if(!dst||capacity<p.total)return STATUS::HOLD;
 W::B::put(dst,K::SCHEMA);W::B::put(dst+8,s.count);
 for(U i=0;i<s.count;++i)M::put(dst+M::HEADER+i*M::DESCRIPTOR,s.entries[i]);
 for(U i=0;i<p.sidecars;++i)dst[p.catalog+i]=s.stream.bytes[i];
 written=p.total;return STATUS::EXACT;
}
// Caller owns immutable transport bytes and disjoint descriptor output.
// Validate catalog and all sidecars before publishing either output.
template<unsigned N>constexpr STATUS decode(S::SALMON wire,const H::Digest* anchor,
 K::ENTRY(&entries)[N],S::SALMON& stream) noexcept {
 static_assert(N>=1&&N<=W::K::MAX);
 const U c=M::extent(N);
 if(!wire.bytes||wire.size<c)return STATUS::REJECTED;
 K::ENTRY candidate[N]{};
 const auto q=M::decode(wire.bytes,c,anchor,candidate);if(q!=STATUS::EXACT)return q;
 S::SALMON body{wire.bytes+c,wire.size-c};
 S::VIEW v{};const auto t=S::inspect(candidate,N,anchor,body,v);if(t!=STATUS::EXACT)return t;
 for(U i=0;i<N;++i)entries[i]=candidate[i];
 stream=body;return STATUS::EXACT;
}
inline constexpr bool DURABLE=false,DOMAIN_VALIDATED=false,RELEASE_HOLD=true;
}
