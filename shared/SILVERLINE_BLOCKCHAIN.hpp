// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_HIERARCHY_ROUTE.hpp"
#include "BLOCKCHANGE_COREAO.hpp"
namespace GLONASS::SILVERLINE::BLOCKCHAIN {
namespace R=::GLONASS::SILVERLINE::ROSE;
namespace J=R::HIERARCHY;
namespace O=R::ONE_LOT;
namespace C=::GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE::PERSISTENCE;
namespace D=P::CUSTODY::D;
using U=C::U;
// D07 x D08 x D09 x THAIZARKEEPERS x DIMEPIECE.
// Composite commitment; existing wire protocols remain unchanged.
struct BINDING {
 J::BINDING hierarchy{};
 P::CUSTODY::BINDING custody{};
};
struct REPORT {
 J::REPORT hierarchy{};
 P::COREAO::REPORT persistence{};
 C::H::Digest commitment{};
};
template<unsigned N,unsigned K> constexpr C::STATUS inspect(
 const R::TOPOLOGY<O::COUNT>& topology,const O::BINDING (&areas)[O::COUNT],
 const BINDING& binding,const C::MP::OBJECT<N>& magazine,
 const C::H::Digest* magazine_seal,const P::OBSERVATION& observation,
 const C::PAGEFILE::BATCH_SCAN& scan,bool complete,
 const D::RECORD& record,const D::RECORD* prior,const C::H::Digest* custody_seal,
 const D::T::WITNESS (&w)[7],D::T::FOLD fold,
 const C::H::Digest* independent_composite,REPORT& out) noexcept {
 REPORT r{};
 const auto s=J::inspect<N,K>(topology,areas,binding.hierarchy,magazine,magazine_seal,r.hierarchy);
 if(s!=C::STATUS::READY)return s;
 const auto& b=binding.hierarchy;
 const auto& k=binding.custody.key;
 if(k.catalog!=b.catalog||k.object!=b.object||k.revision!=b.revision||
 !P::CUSTODY::valid(binding.custody,observation))return C::STATUS::CONTRADICTED;
 r.persistence=P::COREAO::review(observation,scan,complete,binding.custody,
 record,prior,custody_seal,w,fold);
 if(r.persistence.state==C::STATUS::CONTRADICTED)return C::STATUS::CONTRADICTED;
 if(!r.persistence.accounting||!r.persistence.custody)return C::STATUS::HOLD;
 C::H::Stream h;
 const U words[]={0x534c424348000001ULL,b.pr,b.lot,b.catalog,b.object,b.revision,
 r.hierarchy.route.executive,r.hierarchy.route.area,r.hierarchy.route.partition,
 r.hierarchy.bytes.payload.value,r.hierarchy.bytes.book_archives.value,
 r.hierarchy.bytes.magazine_manifest.value,r.hierarchy.bytes.subtotal.value};
 for(U v:words)if(!D::word(h,v))return C::STATUS::CONTRADICTED;
 if(!h.update(magazine_seal->bytes,32)||!h.update(record.seal.bytes,32)||
 !h.finish(r.commitment))return C::STATUS::CONTRADICTED;
 if(!independent_composite)return C::STATUS::HOLD;
 if(!C::H::equal(*independent_composite,r.commitment))return C::STATUS::CONTRADICTED;
 out=r;return C::STATUS::READY;
}
// READY means detached commitment agreement, not durable or distributed consensus.
inline constexpr bool RELEASE_HOLD=true;
}
