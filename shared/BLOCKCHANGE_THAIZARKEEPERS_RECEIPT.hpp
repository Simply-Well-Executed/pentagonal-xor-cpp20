// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_THAIZARKEEPERS_OBSERVE.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE::ARCHIVE {
// Canonical little-endian diagnostic receipt, not a durability certificate.
// 18 words followed by SHA-256 of those words.
inline constexpr U SCHEMA=0x4243544b52430001ULL,BODY=144,SIZE=176;
struct WIRE {F::Byte bytes[SIZE]{};};
constexpr bool valid(const OBSERVATION& o) noexcept {
 const auto& r=o.receipt;const auto& l=o.ledger;const auto& a=l.account;
 if(reconcile(r.request,nullptr)==STATUS::CONTRADICTED||
    !a.conserved()||a.observed>r.request.expected||
    r.observed!=a.accepted||r.prefix!=l.verified_prefix||
    r.prefix>r.observed||r.reserved>W::PAGE_COUNT||
    l.reserved_bytes!=r.reserved*W::PAGE_BYTES)return false;
 if(r.inventory!=SCAN::HOLD&&r.inventory!=SCAN::RECONCILE&&
    r.inventory!=SCAN::CONTRADICTED&&r.inventory!=SCAN::CONSISTENT)return false;
 if(l.complete!=(r.inventory==SCAN::CONSISTENT))return false;
 if(r.inventory==SCAN::CONSISTENT&&
    (a.observed!=r.request.expected||a.accepted!=a.observed))return false;
 if(r.inventory==SCAN::HOLD&&(a.observed||r.reserved))return false;
 return o.qualification==reconcile(r.request,&r);
}
constexpr bool encode(const OBSERVATION& o,WIRE& out) noexcept {
 if(!valid(o))return false;
 const auto& r=o.receipt;const auto& q=r.request;const auto& l=o.ledger;
 const auto& a=l.account;
 const U words[]={SCHEMA,q.source,q.revision,q.clock.seconds,q.clock.femtoseconds,
 q.expected,r.observed,r.prefix,r.reserved,U(r.inventory),a.observed,a.accepted,
 a.quarentines,a.quagmires,a.quandries,l.reserved_bytes,U(l.complete),U(o.qualification)};
 WIRE w{};for(unsigned j=0;j<18;++j)F::put(w.bytes+8*j,words[j]);
 H::Digest d{};if(!F::digest(w.bytes,BODY,d))return false;
 for(unsigned j=0;j<32;++j)w.bytes[BODY+j]=d.bytes[j];
 out=w;return true;
}
constexpr bool decode(const WIRE& w,OBSERVATION& out) noexcept {
 H::Digest d{},seal{};
 for(unsigned j=0;j<32;++j)seal.bytes[j]=w.bytes[BODY+j];
 if(!F::digest(w.bytes,BODY,d)||!H::equal(d,seal)||F::get(w.bytes)!=SCHEMA)return false;
 U v[18]{};for(unsigned j=0;j<18;++j)v[j]=F::get(w.bytes+8*j);
 if(v[9]>U(SCAN::CONSISTENT)||v[16]>1||v[17]>U(STATUS::CONTRADICTED))return false;
 OBSERVATION o{};
 o.receipt={{v[1],v[2],{v[3],v[4]},v[5]},v[6],v[7],v[8],SCAN(v[9])};
 o.ledger={{v[10],v[11],v[12],v[13],v[14]},v[15],v[7],v[16]!=0};
 o.qualification=STATUS(v[17]);
 if(!valid(o))return false;
 out=o;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
