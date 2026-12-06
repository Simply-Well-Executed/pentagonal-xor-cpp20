/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace PRINTEXAS::NOREAD {
using U64=unsigned long long;
enum class WALL:unsigned char{FRONT_OUTER,FRONT_INNER,REAR_INNER,REAR_OUTER};
enum class STATE:unsigned char{UNESTABLISHED,FORWARD,QUARANTINE,CONTRADICTION};
enum class CHECK:unsigned char{UNKNOWN,PASS,FAIL};
struct SEGMENT{U64 identity{},source_receipt{},revision{},protocol{},offset{},length{};};
struct EVIDENCE{SEGMENT original{};U64 review_receipt{},policy_revision{},reviewer{};CHECK format{},bounds{},integrity{},active_content{},resource{},presentation{};};
struct GUARD{WALL wall{};U64 identity{},policy_revision{},maximum_segment{};};
struct WITNESS{GUARD guard{};EVIDENCE evidence{};STATE state{};};
constexpr bool SAME(SEGMENT a,SEGMENT b)noexcept{return a.identity==b.identity&&a.source_receipt==b.source_receipt&&a.revision==b.revision&&a.protocol==b.protocol&&a.offset==b.offset&&a.length==b.length;}
constexpr WITNESS BOUNCE(GUARD g,EVIDENCE e)noexcept{
 WITNESS w{g,e};const auto s=e.original;
 if(static_cast<unsigned>(g.wall)>=4){w.state=STATE::CONTRADICTION;return w;}
 if(!g.identity||!g.policy_revision||!g.maximum_segment||!s.identity||!s.source_receipt||!s.revision||!s.protocol||!s.length||!e.review_receipt||!e.reviewer)return w;
 if(g.policy_revision!=e.policy_revision||s.length>g.maximum_segment||s.length>~U64{0}-s.offset){w.state=STATE::CONTRADICTION;return w;}
 const CHECK checks[]{e.format,e.bounds,e.integrity,e.active_content,e.resource,e.presentation};
 bool unknown=false;for(auto c:checks){if(c==CHECK::FAIL){w.state=STATE::QUARANTINE;return w;}if(c!=CHECK::PASS)unknown=true;}
 if(!unknown)w.state=STATE::FORWARD;return w;
}
// Each direction requires its own two distinct guards and reviewers; no XOR vote bypass.
constexpr bool PAIR_REVIEWABLE(const WITNESS& a,const WITNESS& b,bool rear)noexcept{
 return BOUNCE(a.guard,a.evidence).state==STATE::FORWARD&&BOUNCE(b.guard,b.evidence).state==STATE::FORWARD&&
 a.guard.wall==(rear?WALL::REAR_INNER:WALL::FRONT_OUTER)&&b.guard.wall==(rear?WALL::REAR_OUTER:WALL::FRONT_INNER)&&
 a.guard.identity!=b.guard.identity&&a.evidence.reviewer!=b.evidence.reviewer&&a.evidence.review_receipt!=b.evidence.review_receipt&&SAME(a.evidence.original,b.evidence.original);
}
inline constexpr unsigned GUARD_COUNT=4,PROTECTED_RX_COUNT=1;
inline constexpr bool PAYLOAD_EXECUTION_AUTHORIZED=false,DIRECT_CORE_ACCESS_AUTHORIZED=false,AUTOMATIC_PLAYBACK_AUTHORIZED=false,PHYSICAL_ISOLATION_ESTABLISHED=false;
static_assert(BOUNCE({},{}).state==STATE::UNESTABLISHED);
}
