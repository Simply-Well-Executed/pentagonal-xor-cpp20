// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_ACCOUNT.hpp"
namespace GLONASS::BLOCKCHANGE {
// Resolve full hierarchy before reconstructing a datum. The canonical
// compartment key retains catalog/object/revision/datum; the inner BINDER
// key is its datum/revision projection, never a substitute for full identity.
template<unsigned N,unsigned K> constexpr STATUS unpage(
 const MP::OBJECT<N>& magazine,unsigned book_slot,
 const MP::BP::OBJECT<K>& book,unsigned compartment,
 const PAGE& page,const F::FRAME& frame,const H::Digest* magazine_seal,
 F::VALUE& out) noexcept {
 if(!valid(page)||book_slot>N||compartment>K||frame.size!=page.extent)
  return STATUS::CONTRADICTED;
 const auto state=MP::inspect(magazine,book_slot,book,compartment,
 frame.bytes,frame.size,true,magazine_seal);
 if(state==::GLONASS::BOOK::STATUS::HOLD)return STATUS::HOLD;
 if(state!=::GLONASS::BOOK::STATUS::READY)return STATUS::CONTRADICTED;
 const auto& r=book.compartments[compartment];
 if(!T::same(r.key,page.key)||!H::equal(r.payload,page.seal))return STATUS::CONTRADICTED;
 return F::decode(frame.bytes,frame.size,{page.key.datum,page.key.revision},&r.payload,out);
}
}
