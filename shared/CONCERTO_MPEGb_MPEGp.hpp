// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_MPEGi.hpp"
#include "SILVERLINE_ROSE_ONE_LOT.hpp"
namespace GLONASS::CONCERTO::MPEGb_MPEGp {
namespace I=MPEGi;
namespace B=I::B;
namespace G=I::G;
namespace S=I::S;
namespace H=I::H;
namespace R=::GLONASS::SILVERLINE::ROSE;
namespace O=R::ONE_LOT;
using STATUS=I::STATUS;
// D08: explicit technical area and magazine/book route, not inferred
// from PR number, page count, or source identity.
struct BINDING {
 U area{},pr{},lot{},slot{};
 B::P::KEY magazine{},book{};
};
struct ROUTE {
 O::ROUTE route{};
 BINDING source{};
 I::VIEW attachment{};
 H::Digest magazine{};
};
template<unsigned M,unsigned N>constexpr STATUS route(
 const R::TOPOLOGY<O::COUNT>& topology,const O::BINDING(&areas)[O::COUNT],
 const BINDING& binding,const G::OBJECT<M>& magazine,
 const H::Digest* magazine_seal,const B::PAYLOAD::OBJECT<N>& book,
 const H::Digest* book_seal,const H::Digest* payload_seal,
 const S::SESSION& session,ROUTE& out) noexcept {
 O::ROUTE r{};
 if(!O::resolve(topology,areas,binding.pr,binding.lot,r)||r.area!=binding.area||
 !B::P::same(binding.magazine,magazine.group.key)||
 !B::P::same(binding.book,book.book.group.key)||binding.slot>M)
  return STATUS::REJECTED;
 I::VIEW v{};
 const auto s=I::attach(magazine,unsigned(binding.slot),magazine_seal,
 book,book_seal,payload_seal,session,v);
 if(s!=STATUS::EXACT)return s;
 out={r,binding,v,*magazine_seal};return STATUS::EXACT;
}
// D09 index: canonical existing ONE LOT partition order. Each partition
// may index one D08 route in this version. No new LOT registration.
struct ENTRY {
 U pr{},lot{},area{},executive{},partition{},slot{};
 B::P::KEY magazine{},book{};
 U pages{},payload_bytes{},sidecar_bytes{};
 H::Digest magazine_seal{},book_seal{},payload_seal{},catalog_seal{};
};
constexpr bool present(const H::Digest& d) noexcept {
 for(auto b:d.bytes)if(b)return true;return false;
}
constexpr ENTRY project(const ROUTE& r) noexcept {
 return {r.source.pr,r.source.lot,r.route.area,r.route.executive,
 r.route.partition,r.source.slot,r.source.magazine,r.source.book,
 r.attachment.pages,r.attachment.payload_bytes,r.attachment.sidecar_bytes,
 r.magazine,r.attachment.book,r.attachment.payload,r.attachment.catalog};
}
constexpr bool valid(const R::TOPOLOGY<O::COUNT>& topology,
 const O::BINDING(&areas)[O::COUNT],const ENTRY& e) noexcept {
 O::ROUTE r{};
 return O::resolve(topology,areas,e.pr,e.lot,r)&&r.partition==e.partition&&
 r.area==e.area&&r.executive==e.executive&&B::P::valid(e.magazine)&&
 B::P::valid(e.book)&&e.slot<4096&&e.pages&&e.pages<=4096&&
 e.sidecar_bytes>=160*e.pages&&e.sidecar_bytes<=92480*e.pages&&
 present(e.magazine_seal)&&present(e.book_seal)&&present(e.payload_seal)&&present(e.catalog_seal);
}
inline constexpr U SCHEMA=0x43544d5047500001ULL;
struct REPORT {U entries{},pages{},payload_bytes{},sidecar_bytes{};H::Digest seal{};};
// Index evidence is not evidence of native execution or underlying byte
// availability. Re-run route() against actual sources before admission.
constexpr STATUS digest(const R::TOPOLOGY<O::COUNT>& topology,
 const O::BINDING(&areas)[O::COUNT],const ENTRY* entries,U count,REPORT& out) noexcept {
 if(!entries||!count||count>O::COUNT||!O::valid(topology,areas))return STATUS::REJECTED;
 REPORT v{};H::Stream h;
 if(!B::D::word(h,SCHEMA)||!B::D::word(h,count))return STATUS::HOLD;
 for(U i=0;i<count;++i){
  const auto& e=entries[i];
  if(!valid(topology,areas,e)||(i&&entries[i-1].partition>=e.partition))return STATUS::REJECTED;
  // Prevent double counting one book through different LOT routes.
  for(U j=0;j<i;++j)if(B::P::same(entries[j].book,e.book))return STATUS::REJECTED;
  if(e.pages>~U(0)-v.pages||e.payload_bytes>~U(0)-v.payload_bytes||
     e.sidecar_bytes>~U(0)-v.sidecar_bytes)return STATUS::HOLD;
  v.pages+=e.pages;v.payload_bytes+=e.payload_bytes;v.sidecar_bytes+=e.sidecar_bytes;
  const U fields[]={e.pr,e.lot,e.area,e.executive,e.partition,e.slot,
   e.magazine.catalog,e.magazine.object,e.magazine.revision,
   e.book.catalog,e.book.object,e.book.revision,e.pages,e.payload_bytes,e.sidecar_bytes};
  for(U x:fields)if(!B::D::word(h,x))return STATUS::HOLD;
  if(!h.update(e.magazine_seal.bytes,32)||!h.update(e.book_seal.bytes,32)||
     !h.update(e.payload_seal.bytes,32)||!h.update(e.catalog_seal.bytes,32))return STATUS::HOLD;
 }
 if(!h.finish(v.seal))return STATUS::HOLD;
 v.entries=count;out=v;return STATUS::EXACT;
}
constexpr STATUS verify(const R::TOPOLOGY<O::COUNT>& topology,
 const O::BINDING(&areas)[O::COUNT],const ENTRY* entries,U count,
 const H::Digest* independent,REPORT& out) noexcept {
 REPORT r{};const auto s=digest(topology,areas,entries,count,r);
 if(s!=STATUS::EXACT)return s;
 if(!independent)return STATUS::HOLD;
 if(!H::equal(r.seal,*independent))return STATUS::REJECTED;
 out=r;return STATUS::EXACT;
}
inline constexpr bool DURABLE=false,DOMAIN_VALIDATED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
