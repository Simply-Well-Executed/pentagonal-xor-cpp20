/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "../OCEANSTREAM_DREAM_RESUMABLE.hpp"
namespace PRINTEXAS::DREAM_PERSISTENT {
namespace C=::OCEANSTREAM::STREAM_COUNTER;using U64=unsigned long long;
struct DIGEST{unsigned char bytes[32]{};};
constexpr bool SAME(const DIGEST& a,const DIGEST& b)noexcept{unsigned d=0;for(unsigned i=0;i<32;++i)d|=a.bytes[i]^b.bytes[i];return d==0;}
struct TRANSACTION{U64 session{},identity{},source_receipt{},revision{},protocol{},destination{},epoch{};C::COUNTER offset{};unsigned length{};DIGEST payload{};};
constexpr bool VALID(const TRANSACTION& t)noexcept{return t.session&&t.identity&&t.source_receipt&&t.revision&&t.protocol&&t.destination&&t.epoch&&t.offset.WIDTH()&&t.length;}
constexpr bool SAME(const TRANSACTION& a,const TRANSACTION& b)noexcept{return a.session==b.session&&a.identity==b.identity&&a.source_receipt==b.source_receipt&&a.revision==b.revision&&a.protocol==b.protocol&&a.destination==b.destination&&a.epoch==b.epoch&&C::SAME(a.offset,b.offset)&&a.length==b.length&&SAME(a.payload,b.payload);}
enum class DESTINATION_STATE:unsigned char{UNKNOWN,ABSENT,COMMITTED,CONFLICT};
enum class ACTION:unsigned char{OBSERVE,RETRY_SAME_TRANSACTION,RECONCILE,RESTORE,QUARANTINE};
struct CHECKPOINT{TRANSACTION original{};C::COUNTER accepted{};U64 journal_receipt{},checkpoint_receipt{},generation{};bool independently_verified{};};
struct DESTINATION_WITNESS{TRANSACTION original{};unsigned accepted_prefix{};DIGEST accepted_payload{};U64 destination_receipt{};DESTINATION_STATE state{};bool independently_verified{};};
struct PREFIX_WITNESS{TRANSACTION original{};unsigned length{};DIGEST digest{};U64 source_review_receipt{};bool independently_verified{};};
struct RECOVERY{CHECKPOINT original{};DESTINATION_WITNESS destination{};C::COUNTER candidate{};ACTION action{};};
// Pure candidate evaluation; durable store and independent authenticated verifier are external.
constexpr RECOVERY RECOVER(const CHECKPOINT& p,const DESTINATION_WITNESS& w,const PREFIX_WITNESS& prefix)noexcept{
 RECOVERY r{p,w,p.accepted,ACTION::OBSERVE};
 if(!VALID(p.original)||!p.journal_receipt||!p.generation||!p.independently_verified||!p.accepted.WIDTH())return r;
 if(!w.independently_verified||!w.destination_receipt||w.state==DESTINATION_STATE::UNKNOWN)return r;
 if(!SAME(p.original,w.original)||w.accepted_prefix>p.original.length){r.action=ACTION::QUARANTINE;return r;}
 if(w.state==DESTINATION_STATE::ABSENT){r.action=(!w.accepted_prefix&&!p.checkpoint_receipt&&C::SAME(p.accepted,p.original.offset))?ACTION::RETRY_SAME_TRANSACTION:ACTION::QUARANTINE;return r;}
 if(w.state!=DESTINATION_STATE::COMMITTED||!w.accepted_prefix){r.action=ACTION::QUARANTINE;return r;}
 if(!prefix.independently_verified||!prefix.source_review_receipt)return r;
 if(!SAME(prefix.original,p.original)||prefix.length!=w.accepted_prefix||!SAME(prefix.digest,w.accepted_payload)){r.action=ACTION::QUARANTINE;return r;}
 auto next=p.original.offset;if(!next.ADD(w.accepted_prefix)){r.action=ACTION::QUARANTINE;return r;}
 if(p.checkpoint_receipt){r.action=C::SAME(p.accepted,next)?ACTION::RESTORE:ACTION::QUARANTINE;return r;}
 if(!C::SAME(p.accepted,p.original.offset)){r.action=ACTION::QUARANTINE;return r;}
 r.candidate=next;r.action=ACTION::RECONCILE;return r;
}
inline constexpr bool DURABLE_STORAGE_IMPLEMENTED=false,HASH_PROVIDER_IMPLEMENTED=false,EXACTLY_ONCE_QUALIFIED=false,PUBLICATION_AUTHORIZED=false;
}
