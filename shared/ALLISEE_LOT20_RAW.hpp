// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_WIN11_LOT20.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT20::RAW {
struct TARGET {
 const wchar_t* printer{}; // explicitly selected installed printer
 bool pdf_passthrough=false,authorized=false;
};
struct INTENT {
 REQUEST request{};unsigned lane{};unsigned long length{};
 P::H::Digest digest{};bool ready=false;
};
constexpr bool bind(const HANDOFF& h,const L::DOCUMENT& d,const P::JOB& j,INTENT& out) noexcept {
 if(!h.started||h.closed||!valid(h.request)||h.lane>=D::LANES||
 h.request.sequence!=j.request.sequence||h.request.object!=j.request.buffer_id||
 h.lane!=j.request.lane||h.length!=d.length||j.length!=d.length||
 !P::payload_matches(j,d.bytes,L::CAP))return false;
 out={h.request,h.lane,h.length,j.payload_digest,true};return true;
}
constexpr bool matches(const INTENT& i,const HANDOFF& h,const L::DOCUMENT& d) noexcept {
 P::H::Digest digest{};
 return i.ready&&h.started&&!h.closed&&same(i.request,h.request)&&i.lane==h.lane&&
 i.length==h.length&&d.length==i.length&&d.length<=L::CAP&&
 P::payload_hash(d.bytes,d.length,digest)&&P::H::equal(i.digest,digest);
}
// A consumed attempt is never automatically retried. Native durability is
// not provided by this in-memory flag; crash recovery remains LOT21.
class ATTEMPT {
 bool consumed_=false;
public:
 ATTEMPT()=default;
 ATTEMPT(const ATTEMPT&)=delete;ATTEMPT& operator=(const ATTEMPT&)=delete;
 constexpr bool claim(const TARGET& t,const INTENT& i,const HANDOFF& h,const L::DOCUMENT& d) noexcept {
  if(consumed_||!t.authorized||!t.pdf_passthrough||!t.printer||!t.printer[0]||!matches(i,h,d))return false;
  consumed_=true;return true;
 }
 constexpr bool consumed() const noexcept{return consumed_;}
};
inline constexpr bool RELEASE_HOLD=true;
}
