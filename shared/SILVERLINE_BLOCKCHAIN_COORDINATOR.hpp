// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_BLOCKCHAIN_ENVELOPE.hpp"
#include "DIMEPIECE_CHAIN_PAYLOAD.hpp"
namespace GLONASS::SILVERLINE::BLOCKCHAIN::COORDINATOR {
namespace E=ENVELOPE;
namespace X=COMPARTMENTS;
namespace Y=D::CHAIN::PAYLOAD;
struct ANCHORS {
 const C::H::Digest* magazine{};
 const C::H::Digest* compartments{};
 const C::H::Digest* tip{};
 const C::H::Digest* composite{};
 const C::H::Digest* envelope{};
 U ledger{},chain_count{};
};
struct REPORT {
 BLOCKCHAIN::REPORT composite{};
 X::REPORT compartments{};
 Y::REPORT history{};
 E::CONTENT envelope{};
};
// Caller-owned stable observations and fresh scratch scan required.
// Rebuild scan from the same rows used to prove compartment membership.
template<unsigned N,unsigned K> C::STATUS inspect(
 const R::TOPOLOGY<O::COUNT>& topology,const O::BINDING (&areas)[O::COUNT],
 const BINDING& binding,const C::MP::OBJECT<N>& magazine,
 const C::MP::BP::OBJECT<K> (&books)[N+1],const X::ROW* rows,U count,
 const P::OBSERVATION& observation,bool complete,
 const D::RECORD* records,const Y::VIEW* views,U record_count,
 const D::T::WITNESS (&w)[7],D::T::FOLD fold,
 const ANCHORS& anchors,const E::FRAME& envelope,
 C::PAGEFILE::BATCH_SCAN& scratch,REPORT& out) noexcept {
 REPORT r{};
 const auto p=X::inspect(magazine,books,anchors.magazine,rows,count,
 anchors.compartments,r.compartments);
 if(p==C::STATUS::CONTRADICTED)return p;
 const auto y=Y::inspect(records,views,record_count,anchors.ledger,
 anchors.chain_count,anchors.tip,r.history);
 if(y==D::STATUS::CONTRADICTED)return C::STATUS::CONTRADICTED;
 E::CONTENT decoded{};
 if(!E::decode(envelope,decoded))return C::STATUS::CONTRADICTED;
 if(p!=C::STATUS::READY||y!=D::STATUS::INTEGRITY_READY||!complete)
  return C::STATUS::HOLD;
 if(scratch.seen||scratch.key_count||scratch.reserved.count||
 scratch.verified||scratch.prefix||scratch.uncertain||scratch.conflict)
  return C::STATUS::CONTRADICTED;
 for(U j=0;j<C::PAGEFILE::BITMAP_WORDS;++j)
  if(scratch.reserved.occupied[j])return C::STATUS::CONTRADICTED;
 for(U j=0;j<count;++j)
  scratch.observe(j+1,rows[j].intent,rows[j].commit,rows[j].block);
 if(scratch.result(true)!=C::PAGEFILE::SCAN::CONSISTENT||
 observation.receipt.request.expected!=count||
 observation.receipt.inventory!=C::PAGEFILE::SCAN::CONSISTENT)
  return C::STATUS::CONTRADICTED;
 const auto& tip=records[record_count-1];
 const auto s=BLOCKCHAIN::inspect<N,K>(topology,areas,binding,magazine,
 anchors.magazine,observation,scratch,true,tip,
 record_count>1?records+record_count-2:nullptr,anchors.tip,w,fold,
 anchors.composite,r.composite);
 if(s!=C::STATUS::READY)return s;
 const auto e=E::verify(envelope,anchors.envelope,&r.composite.commitment,
 &r.compartments,&r.history.chain,r.envelope);
 if(e!=C::STATUS::READY)return e;
 out=r;return C::STATUS::READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
