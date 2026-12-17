// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_DIMEPIECE.hpp"
#include "SILVERLINE_MPEGf.hpp"
namespace GLONASS::CONCERTO::MPEGf {
namespace A=HISTORY;
namespace I=MPEGb_MPEGp;
namespace P=A::P;
namespace R=A::R;
namespace D=A::D;
namespace H=A::H;
using STATUS=A::STATUS;
using Byte=A::Byte;
// Separate CONCERTO composite protocol; existing SILVERLINE envelope unchanged.
// Index commitment binds D07/D08/D09 descriptors, not actual source availability.
inline constexpr U SCHEMA=0x43544d5047460001ULL,BODY=144,SIZE=176;
struct FRAME {Byte bytes[SIZE]{};};
struct CONTENT {
 U ledger{},chain_count{},slot{},source{},revision{},transaction{},lsn{},root_revision{},entries{};
 H::Digest root{},tip{};
};
constexpr STATUS encode(const CONTENT& x,FRAME& out) noexcept {
 if(!x.ledger||!x.chain_count||x.chain_count>4096||x.slot>=x.chain_count||
 !x.source||!x.revision||!x.transaction||!x.lsn||!x.root_revision||
 !x.entries||x.entries>I::O::COUNT||D::zero(x.root)||D::zero(x.tip))return STATUS::REJECTED;
 FRAME f{};
 const U words[]={SCHEMA,x.ledger,x.chain_count,x.slot,x.source,x.revision,x.transaction,x.lsn,x.root_revision,x.entries};
 for(unsigned i=0;i<10;++i)R::W::B::put(f.bytes+8*i,words[i]);
 for(unsigned i=0;i<32;++i){f.bytes[80+i]=x.root.bytes[i];f.bytes[112+i]=x.tip.bytes[i];}
 H::Digest seal{};if(!R::W::B::digest(f.bytes,BODY,seal))return STATUS::HOLD;
 for(unsigned i=0;i<32;++i)f.bytes[BODY+i]=seal.bytes[i];
 out=f;return STATUS::EXACT;
}
constexpr STATUS decode(const FRAME& f,CONTENT& out) noexcept {
 if(R::W::B::get(f.bytes)!=SCHEMA)return STATUS::REJECTED;
 U v[9]{};for(unsigned i=0;i<9;++i)v[i]=R::W::B::get(f.bytes+8*(i+1));
 CONTENT x{v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8]};
 for(unsigned i=0;i<32;++i){x.root.bytes[i]=f.bytes[80+i];x.tip.bytes[i]=f.bytes[112+i];}
 FRAME canonical{};const auto s=encode(x,canonical);if(s!=STATUS::EXACT)return s;
 for(U i=0;i<SIZE;++i)if(f.bytes[i]!=canonical.bytes[i])return STATUS::REJECTED;
 out=x;return STATUS::EXACT;
}
struct EVIDENCE {
 const P::RECEIPT* receipt{};const P::RECEIPT* independent{};
 const Byte* journal{};U journal_size{};
 const R::RECORD* manifest{};U manifest_count{};R::STATE initial{};
 const D::RECORD* records{};const D::CHAIN::PAYLOAD::VIEW* views{};
 U count{},ledger{},expected{},slot{};const H::Digest* tip{};
};
// ATOMIC publication means only complete in-memory result assignment.
// No claim of atomic disk write, authenticated actors, or qualified release.
constexpr STATUS materialize(const I::R::TOPOLOGY<I::O::COUNT>& topology,
 const I::O::BINDING(&areas)[I::O::COUNT],const I::ENTRY* index,U count,
 const H::Digest* index_anchor,const EVIDENCE& e,FRAME& out) noexcept {
 I::REPORT report{};const auto i=I::verify(topology,areas,index,count,index_anchor,report);
 if(i==STATUS::REJECTED)return i;
 if(!e.receipt)return STATUS::HOLD;
 A::FRAME history{};
 const auto h=A::materialize(*e.receipt,e.independent,e.journal,e.journal_size,
 e.manifest,e.manifest_count,e.initial,history);
 if(h==STATUS::REJECTED)return h;
 if(h!=STATUS::EXACT)return STATUS::HOLD;
 const auto c=A::inspect(e.records,e.views,e.count,e.ledger,e.expected,e.tip,e.slot,*e.receipt,history);
 if(c==STATUS::REJECTED)return c;
 R::PREFIX p{};const auto j=R::scan(e.journal,e.journal_size,e.manifest,e.manifest_count,e.initial,p);
 if(j==STATUS::REJECTED)return j;
 if(i!=STATUS::EXACT||c!=STATUS::EXACT||j!=STATUS::EXACT)return STATUS::HOLD;
 if(!H::equal(p.state.current.seal,report.seal))return STATUS::REJECTED;
 const auto& r=*e.receipt;
 return encode({e.ledger,e.expected,e.slot,r.source,r.revision,r.transaction,r.lsn,
 p.state.current.revision,count,report.seal,*e.tip},out);
}
constexpr STATUS verify(const FRAME& f,const H::Digest* independent,
 const I::R::TOPOLOGY<I::O::COUNT>& topology,const I::O::BINDING(&areas)[I::O::COUNT],
 const I::ENTRY* index,U count,const H::Digest* index_anchor,const EVIDENCE& e,
 CONTENT& out) noexcept {
 CONTENT x{};const auto d=decode(f,x);if(d!=STATUS::EXACT)return d;
 FRAME expected{};const auto s=materialize(topology,areas,index,count,index_anchor,e,expected);
 if(s!=STATUS::EXACT)return s;
 for(U i=0;i<SIZE;++i)if(f.bytes[i]!=expected.bytes[i])return STATUS::REJECTED;
 if(!independent)return STATUS::HOLD;
 H::Digest seal{};for(unsigned i=0;i<32;++i)seal.bytes[i]=f.bytes[BODY+i];
 if(!H::equal(seal,*independent))return STATUS::REJECTED;
 out=x;return STATUS::EXACT;
}
inline constexpr bool DURABLE=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
