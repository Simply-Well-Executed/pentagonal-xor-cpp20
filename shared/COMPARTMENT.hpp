// SPDX-License-Identifier: 0BSD
#pragma once
#include "PARTITION_OBJECT.hpp"
#include "TIMETHARVING.hpp"
#include "../include/JSTAR_Independent_SHA256.hpp"
namespace GLONASS::COMPARTMENT {
namespace P=::GLONASS::PARTITION::OBJECTS;
namespace T=::GLONASS::TIMETHARVING;
namespace H=::JSTAR::IndependentSHA256;
using U=T::U;
// The existing datum key is the canonical compartment key, not a second ID.
using KEY=T::KEY;
struct RECORD {
 KEY key{};
 U begin{},extent{};
 H::Digest payload{};
 bool bound=false;
};
template<unsigned N> constexpr bool locate(const P::OBJECT<N>& o,unsigned slot,RECORD& out) noexcept {
 if(!P::valid(o)||slot>N)return false;
 const auto k=o.key;const auto p=o.map.part[slot];
 out={{k.catalog,k.object,k.revision,o.member[slot]},p.begin,p.length,{},false};
 return true;
}
constexpr bool bind(RECORD& r,const H::Byte* bytes,U length) noexcept {
 if(!T::valid(r.key)||r.bound||length!=r.extent)return false;
 H::Stream h;H::Digest d{};
 if(!h.update(bytes,length)||!h.finish(d))return false;
 r.payload=d;r.bound=true;return true;
}
enum class STATUS { HOLD,READY,CONTRADICTED };
constexpr STATUS inspect(const RECORD& r,const H::Byte* bytes,U length,bool available,
 const H::Digest* independent) noexcept {
 if(!T::valid(r.key))return STATUS::CONTRADICTED;
 if(!r.bound)return STATUS::HOLD;
 if(independent&&!H::equal(*independent,r.payload))return STATUS::CONTRADICTED;
 if(!available)return STATUS::HOLD;
 H::Stream h;H::Digest d{};
 if(length!=r.extent||!h.update(bytes,length)||!h.finish(d)||!H::equal(d,r.payload))
  return STATUS::CONTRADICTED;
 return independent?STATUS::READY:STATUS::HOLD;
}
// A compartment is a datum custody unit, not a security clearance or ACL.
inline constexpr bool RELEASE_HOLD=true;
}
