// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_PAGEFILE.hpp"
#include "DIMEPIECE_CHAIN_PAYLOAD.hpp"
namespace GLONASS::CONCERTO::HISTORY {
namespace P=PAGEFILE;
namespace R=P::R;
namespace D=::GLONASS::DIMEPIECE;
namespace H=D::H;
using STATUS=R::STATUS;
using Byte=H::Byte;
// Canonical diagnostic payload: 12 LE64 words and three SHA256 digests.
// Binds the journal receipt and both root identities without changing DIMEPIECE.
inline constexpr U SCHEMA=0x4354484953540001ULL,SIZE=192;
struct FRAME {Byte bytes[SIZE]{};};
constexpr STATUS encode(const P::RECEIPT& receipt,const R::ROOT& origin,
 const R::ROOT& terminal,FRAME& out) noexcept {
 if(!receipt.source||!receipt.revision||!receipt.transaction||!receipt.lsn||
 !R::valid(origin)||!R::valid(terminal)||D::zero(receipt.bytes)||
 !receipt.allocation.logical||receipt.allocation.logical%R::SIZE)return STATUS::REJECTED;
 P::PLAN plan{};
 if(P::plan(receipt.allocation.offset,receipt.allocation.logical/R::SIZE,plan)!=STATUS::EXACT||
 !P::same(plan,receipt.allocation))return STATUS::REJECTED;
 FRAME f{};
 const U words[]={SCHEMA,receipt.source,receipt.revision,receipt.transaction,receipt.lsn,
 plan.offset,plan.logical,plan.reserved,plan.pages,plan.end,origin.revision,terminal.revision};
 for(unsigned i=0;i<12;++i)R::W::B::put(f.bytes+8*i,words[i]);
 for(unsigned i=0;i<32;++i){
  f.bytes[96+i]=receipt.bytes.bytes[i];f.bytes[128+i]=origin.seal.bytes[i];
  f.bytes[160+i]=terminal.seal.bytes[i];
 }
 out=f;return STATUS::EXACT;
}
// Caller supplies independent receipt, original journal and explicit custody
// metadata. A matching receipt alone is not native persistence evidence.
constexpr STATUS materialize(const P::RECEIPT& receipt,const P::RECEIPT* independent,
 const Byte* bytes,U size,const R::RECORD* manifest,U count,
 const R::STATE& initial,FRAME& out) noexcept {
 const auto s=P::reconcile(receipt,independent,bytes,size,manifest,count,initial);
 if(s!=STATUS::EXACT)return s;
 R::PREFIX prefix{};
 const auto q=R::scan(bytes,size,manifest,count,initial,prefix);
 if(q!=STATUS::EXACT)return q;
 return encode(receipt,prefix.state.origin,prefix.state.current,out);
}
// Check the whole chain including every historical payload, then confirm
// the selected record binds the exact diagnostic frame. No actor/time inference.
constexpr STATUS inspect(const D::RECORD* records,const D::CHAIN::PAYLOAD::VIEW* views,
 U count,U ledger,U expected,const H::Digest* tip,U slot,
 const P::RECEIPT& receipt,const FRAME& frame) noexcept {
 if(slot>=expected||frame.bytes[0]!=Byte(SCHEMA)||R::W::B::get(frame.bytes)!=SCHEMA||
 R::W::B::get(frame.bytes+8)!=receipt.source||
 R::W::B::get(frame.bytes+16)!=receipt.revision||
 R::W::B::get(frame.bytes+24)!=receipt.transaction||
 R::W::B::get(frame.bytes+32)!=receipt.lsn)return STATUS::REJECTED;
 D::CHAIN::PAYLOAD::REPORT report{};
 const auto s=D::CHAIN::PAYLOAD::inspect(records,views,count,ledger,expected,tip,report);
 if(s==D::STATUS::CONTRADICTED)return STATUS::REJECTED;
 if(slot<count){
  const auto& r=records[slot];
  if(r.source_record!=receipt.source||r.stamp.key.revision!=receipt.revision||
   r.transaction!=receipt.transaction||r.extent!=SIZE||r.event!=D::EVENT::VERIFY)
   return STATUS::REJECTED;
  H::Digest digest{};
  if(!R::W::B::digest(frame.bytes,SIZE,digest)||!H::equal(digest,r.payload))
   return STATUS::REJECTED;
 }
 return s==D::STATUS::INTEGRITY_READY?STATUS::EXACT:STATUS::HOLD;
}
inline constexpr bool DURABLE=false,TRUSTED_TIMESTAMP=false,RELEASE_HOLD=true;
}
