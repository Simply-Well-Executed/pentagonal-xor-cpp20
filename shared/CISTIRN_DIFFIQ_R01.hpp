// SPDX-License-Identifier: 0BSD
#pragma once
// WP09.C isolated signed-Q arithmetic. Contract decision PR454 #8058755840.
// Not CLEO time, physical charge, cryptography, or an AsDoChip wire ABI.
// Caller retains original operands and provenance; WP09.D envelope is separate.
namespace SWE::CISTIRN::DIFFIQ_R01 {
using U=unsigned int;
using S=int;
using ID=unsigned long long;
static_assert(sizeof(U)==4 && sizeof(S)==4 && sizeof(ID)==8);
inline constexpr U MAX_MAG=255u, MAX_SPAN=510u;
enum class PRESENCE:U { MISSING, PRESENT };
enum class SIGN:U { NONNEGATIVE, NEGATIVE };
struct CONTEXT { ID session{}, generation{}, protocol{}, frame{}, calibration{}, profile{}; };
struct ORIGIN { ID source{}, route{}; };
struct EXPECTED { CONTEXT context{}; ORIGIN positive{}, negative{}; };
struct ENDPOINT {
 U magnitude{};
 SIGN sign{};
 PRESENCE presence{};
 CONTEXT context{};
 ORIGIN origin{};
};
struct CODE { U span{}; S balance{}; };
struct MAGNITUDES { U p{},n{}; };
constexpr bool same(CONTEXT a,CONTEXT b) noexcept {
 return a.session==b.session && a.generation==b.generation && a.protocol==b.protocol
  && a.frame==b.frame && a.calibration==b.calibration && a.profile==b.profile;
}
constexpr bool same(ORIGIN a,ORIGIN b) noexcept {
 return a.source==b.source && a.route==b.route;
}
constexpr bool same(CODE a,CODE b) noexcept {
 return a.span==b.span && a.balance==b.balance;
}
constexpr bool same(MAGNITUDES a,MAGNITUDES b) noexcept {
 return a.p==b.p && a.n==b.n;
}
constexpr bool valid(CONTEXT c) noexcept {
 return c.session && c.generation && c.protocol && c.frame && c.calibration && c.profile;
}
constexpr bool valid(ORIGIN o) noexcept { return o.source && o.route; }
constexpr bool valid(EXPECTED e) noexcept {
 return valid(e.context) && valid(e.positive) && valid(e.negative);
}
// All arithmetic after admission: p,n<=255; D<=510; B in [-255,255].
// Integer sums in decode lie in [-255,765] before parity/bounds checks.
constexpr bool encode(MAGNITUDES m,CODE& out) noexcept {
 if(m.p>MAX_MAG || m.n>MAX_MAG)return false;
 const CODE next{m.p+m.n,S(m.p)-S(m.n)};
 out=next;return true;
}
constexpr bool decode(CODE c,MAGNITUDES& out) noexcept {
 if(c.span>MAX_SPAN || c.balance<-255 || c.balance>255)return false;
 const S p2=S(c.span)+c.balance,n2=S(c.span)-c.balance;
 if(p2<0 || n2<0 || p2>510 || n2>510 || p2%2 || n2%2)return false;
 const MAGNITUDES next{U(p2/2),U(n2/2)};
 CODE check{};
 if(!encode(next,check) || !same(check,c))return false;
 out=next;return true;
}
// Numeric mirror ONLY; no mutation/reassignment of source or route identities.
constexpr bool mirror(CODE c,CODE& out) noexcept {
 MAGNITUDES m{};
 if(!decode(c,m))return false;
 return encode({m.n,m.p},out);
}
constexpr bool admitted(ENDPOINT q,CONTEXT c,ORIGIN o,SIGN branch) noexcept {
 if(q.presence!=PRESENCE::PRESENT || q.magnitude>MAX_MAG ||
    !same(q.context,c) || !same(q.origin,o))return false;
 // Both branch zeros have the sole canonical nonnegative representation.
 const SIGN required=q.magnitude==0?SIGN::NONNEGATIVE:branch;
 return q.sign==required;
}
// Expected context and origins are supplied independently by caller.
// Structural equality only, not authentication or persistent anti-rollback.
constexpr bool evaluate(EXPECTED e,ENDPOINT p,ENDPOINT n,CODE& out) noexcept {
 if(!valid(e) || !admitted(p,e.context,e.positive,SIGN::NONNEGATIVE) ||
    !admitted(n,e.context,e.negative,SIGN::NEGATIVE))return false;
 return encode({p.magnitude,n.magnitude},out);
}
constexpr bool verify(EXPECTED e,ENDPOINT p,ENDPOINT n,CODE observed) noexcept {
 CODE next{};
 return evaluate(e,p,n,next) && same(next,observed);
}
constexpr bool fixture() noexcept {
 constexpr CONTEXT ctx{1,2,3,4,5,6};
 constexpr EXPECTED expected{ctx,{7,8},{9,10}};
 constexpr ENDPOINT p{70,SIGN::NONNEGATIVE,PRESENCE::PRESENT,ctx,{7,8}};
 constexpr ENDPOINT n{32,SIGN::NEGATIVE,PRESENCE::PRESENT,ctx,{9,10}};
 CODE c{};
 if(!evaluate(expected,p,n,c) || !same(c,{102,38}))return false;
 MAGNITUDES m{};
 if(!decode(c,m) || !same(m,{70,32}))return false;
 if(!mirror(c,c) || !same(c,{102,-38}) ||
    !mirror(c,c) || !same(c,{102,38}))return false;
 ENDPOINT invalid=n;invalid.magnitude=0; // negative zero
 if(evaluate(expected,p,invalid,c) || !same(c,{102,38}))return false;
 if(decode({1,0},m) || !same(m,{70,32}))return false;
 if(verify(expected,p,n,{102,36}))return false; // another valid code
 return verify(expected,p,n,c);
}
static_assert(fixture());
static_assert(MAX_MAG+MAX_MAG==MAX_SPAN);
inline constexpr bool RELEASE_AUTHORIZED=false;
} // namespace SWE::CISTIRN::DIFFIQ_R01
