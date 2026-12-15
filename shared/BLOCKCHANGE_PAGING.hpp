// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGETABLE.hpp"
namespace GLONASS::BLOCKCHANGE {
// Prepare a new immutable revision. This does not perform storage I/O.
// The caller retains the original page until independent durability evidence.
constexpr bool prepare(const PAGE& p,const F::VALUE& v,F::FRAME& out) noexcept {
 if(!valid(p)||(p.state!=STATE::RESIDENT&&p.state!=STATE::DIRTY)||
 v.key.record!=p.key.datum||v.key.revision!=p.key.revision)return false;
 F::FRAME f{};H::Digest d{};
 if(!F::encode(v,f)||f.size!=p.extent||!F::digest(f.bytes,f.size,d)||
 !H::equal(d,p.seal))return false;
 out=f;return true;
}
constexpr bool begin_writeback(PAGE& p,const F::FRAME& f) noexcept {
 if(!valid(p)||(p.state!=STATE::DIRTY&&p.state!=STATE::RESIDENT)||
 f.size!=p.extent)return false;
 F::VALUE v{};
 if(F::decode(f.bytes,f.size,{p.key.datum,p.key.revision},&p.seal,v)!=STATUS::READY)return false;
 p.state=STATE::WRITEBACK_PENDING;return true;
}
// No durability backend is implemented. Fail closed, even with a supplied
// receipt identifier. Native write/flush/readback integration is required.
constexpr STATUS acknowledge_persistence(PAGE&,U) noexcept {return STATUS::HOLD;}
constexpr STATUS evict(PAGE&) noexcept {return STATUS::HOLD;}
}
