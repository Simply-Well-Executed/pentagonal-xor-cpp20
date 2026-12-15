// SPDX-License-Identifier: 0BSD
#pragma once
#include "TIMETHARVING.hpp"
#include "../include/JSTAR_Independent_SHA256.hpp"
namespace GLONASS::DIMEPIECE {
namespace T=::GLONASS::TIMETHARVING;
namespace H=::JSTAR::IndependentSHA256;
using U=T::U;
inline constexpr U PROTOCOL=0x44494d4550490001ULL;
enum class EVENT:unsigned { ACQUIRE,TRANSFER,POST,REVERSE,VERIFY };
enum class STATUS { HOLD,INTEGRITY_READY,CONTRADICTED };
struct RECORD {
 T::STAMP stamp{};
 U ledger{},sequence{},actor{},custodian{},tool{},tool_revision{},extent{};
 U clock_resolution_fs{},clock_uncertainty_fs{},clock_calibration{};
 U source_record{},transaction{},accounting_period{};
 EVENT event{};
 H::Digest payload{},previous{},seal{};
};
constexpr bool zero(const H::Digest& d) noexcept {
 for(auto b:d.bytes)if(b)return false;return true;
}
constexpr bool valid(const RECORD& r) noexcept {
 return r.stamp.present&&T::valid(r.stamp.key)&&r.stamp.protocol&&r.stamp.clock_source&&
 T::T::VALID(r.stamp.clock)&&r.ledger&&r.sequence&&r.actor&&r.custodian&&r.tool&&r.tool_revision&&
 r.clock_resolution_fs&&r.clock_uncertainty_fs>=r.clock_resolution_fs&&r.clock_calibration&&
 r.source_record&&unsigned(r.event)<=unsigned(EVENT::VERIFY)&&
 (r.event!=EVENT::POST&&r.event!=EVENT::REVERSE||(r.transaction&&r.accounting_period))&&
 (r.sequence==1?zero(r.previous):!zero(r.previous));
}
constexpr bool word(H::Stream& h,U x) noexcept {
 H::Byte bytes[8]{};for(unsigned i=0;i<8;++i)bytes[i]=H::Byte(x>>(8*i));
 return h.update(bytes,8);
}
// Canonical LE64 metadata plus SHA256 payload and previous-record digests.
// Source time is preserved; clock calibration and uncertainty are references,
// not proof of UTC traceability. No native padding enters the digest.
constexpr bool digest(const RECORD& r,H::Digest& out) noexcept {
 if(!valid(r))return false;
 const auto k=r.stamp.key;
 const U fields[]={PROTOCOL,k.catalog,k.object,k.revision,k.datum,r.stamp.protocol,
 r.stamp.clock_source,r.stamp.clock.seconds,r.stamp.clock.femtoseconds,r.ledger,
 r.sequence,r.actor,r.custodian,r.tool,r.tool_revision,r.extent,r.clock_resolution_fs,
 r.clock_uncertainty_fs,r.clock_calibration,r.source_record,r.transaction,r.accounting_period,U(r.event)};
 H::Stream h;
 for(U v:fields)if(!word(h,v))return false;
 return h.update(r.payload.bytes,32)&&h.update(r.previous.bytes,32)&&h.finish(out);
}
constexpr bool seal(RECORD& r,const H::Byte* bytes,U length) noexcept {
 if(length!=r.extent)return false;
 RECORD candidate=r;H::Stream h;
 if(!h.update(bytes,length)||!h.finish(candidate.payload)||!digest(candidate,candidate.seal))return false;
 r=candidate;return true;
}
constexpr bool verify_seal(const RECORD& r) noexcept {
 H::Digest expected{};return digest(r,expected)&&H::equal(expected,r.seal);
}
// Ten checks: inherited five P/two Q, plus payload, custody chain,
// and independently retained seal. All must be present and true.
struct REPORT {STATUS state=STATUS::HOLD;T::WITNESS gates[10]{};};
constexpr REPORT inspect(const RECORD& r,const RECORD* prior,
 const H::Byte* bytes,U length,bool payload_available,
 const H::Digest* independently_retained_seal,const T::WITNESS (&w)[7]) noexcept {
 REPORT out{};
 for(unsigned i=0;i<7;++i)out.gates[i]=w[i];
 if(!verify_seal(r)){out.state=STATUS::CONTRADICTED;return out;}
 H::Digest observed{};H::Stream h;
 out.gates[7]={payload_available,payload_available&&length==r.extent&&
 h.update(bytes,length)&&h.finish(observed)&&H::equal(observed,r.payload)};
 out.gates[8]={r.sequence==1||prior!=nullptr,r.sequence==1?
 prior==nullptr&&zero(r.previous):
 prior&&verify_seal(*prior)&&prior->ledger==r.ledger&&prior->sequence!=~U(0)&&
 prior->sequence+1==r.sequence&&H::equal(prior->seal,r.previous)};
 out.gates[9]={independently_retained_seal!=nullptr,
 independently_retained_seal&&H::equal(*independently_retained_seal,r.seal)};
 bool missing=false;
 for(auto g:out.gates){if(g.present&&!g.value){out.state=STATUS::CONTRADICTED;return out;}missing|=!g.present;}
 if(!missing)out.state=STATUS::INTEGRITY_READY;
 return out;
}
// Hash chains alone do not authenticate actors or prove a trustworthy time.
// External signatures/TSA tokens, durable custody and audit controls remain separate.
inline constexpr bool TRUSTED_TIMESTAMP=false,FORENSIC_CERTIFICATION=false,RELEASE_HOLD=true;
}
