/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_DREAM_PERSISTENT.hpp"
#include "PRINTEXAS_Z_WALKER.hpp"
namespace PRINTEXAS::DREAM_WINKLE {
namespace D=DREAM_PERSISTENT;namespace C=::OCEANSTREAM::STREAM_COUNTER;
using U64=unsigned long long;
enum class STATE:unsigned char{ASCEND,CREST,CRESTFALL,LAND,WINKLE,QUARANTINE};
struct COORDINATE{U64 x{},y{},z{};};
struct LANDING{D::TRANSACTION transaction{};C::COUNTER previous{},candidate{};unsigned accepted_prefix{};U64 destination_receipt{},checkpoint_receipt{},prior_generation{},generation{};STATE state{};};
// Recompute recovery from original inputs rather than trusting a mutable RECOVERY label.
constexpr LANDING LAND(const D::CHECKPOINT& p,const D::DESTINATION_WITNESS& d,const D::PREFIX_WITNESS& prefix)noexcept{
 const auto r=D::RECOVER(p,d,prefix);LANDING w{};w.transaction=p.original;w.previous=p.accepted;w.candidate=p.accepted;w.prior_generation=p.generation;
 if(r.action==D::ACTION::QUARANTINE){w.state=STATE::QUARANTINE;return w;}
 if(r.action!=D::ACTION::RECONCILE)return w;
 w.candidate=r.candidate;w.accepted_prefix=d.accepted_prefix;w.destination_receipt=d.destination_receipt;w.state=STATE::LAND;return w;
}
struct DURABLE_WITNESS{D::TRANSACTION transaction{};C::COUNTER stored_coordinate{};U64 checkpoint_receipt{},destination_receipt{},generation{},predecessor_generation{};bool independently_verified{};};
constexpr LANDING RETAIN(LANDING w,const DURABLE_WITNESS& e)noexcept{
 if(w.state!=STATE::LAND||!e.independently_verified)return w;
 auto next=w.previous;
 if(!D::VALID(w.transaction)||!w.destination_receipt||!w.accepted_prefix||w.accepted_prefix>w.transaction.length||!C::SAME(w.previous,w.transaction.offset)||!next.ADD(w.accepted_prefix)||!C::SAME(next,w.candidate)||!e.checkpoint_receipt||!w.prior_generation||w.prior_generation==~U64{0}||e.predecessor_generation!=w.prior_generation||e.generation!=w.prior_generation+1||!D::SAME(w.transaction,e.transaction)||w.destination_receipt!=e.destination_receipt||!C::SAME(w.candidate,e.stored_coordinate)){w.state=STATE::QUARANTINE;return w;}
 w.checkpoint_receipt=e.checkpoint_receipt;w.generation=e.generation;w.state=STATE::WINKLE;return w;
}
inline constexpr bool STORAGE_IMPLEMENTED=false,NATIVE_QUALIFIED=false,PUBLICATION_AUTHORIZED=false;
}
