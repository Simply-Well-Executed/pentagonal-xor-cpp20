/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated mathematical LAB only. No production adoption or I/O.
namespace SWE::BIOFIZZ::BM02_01_RECURRENCE_R01 {
using W=long long;
static_assert(sizeof(W)==8&&sizeof(unsigned long long)==8&&~0ULL==0xffffffffffffffffULL);
inline constexpr W MAX_W=9223372036854775807LL;
inline constexpr W MIN_W=-MAX_W-1LL;
inline constexpr W MAX_N=20LL, MAX_MAG=3486784400LL;
enum class Status:W {outside_domain, invariant_failure, candidate_only};
enum class Relation:W {unknown, below, equal};
struct Witness { W n{}, numerator{}, denominator{}; Relation relation{}; };
constexpr bool admitted(W n) noexcept {return n>=1LL&&n<=MAX_N;}
constexpr bool factorial(W n,W& out) noexcept {
 if(!admitted(n))return false;
 W d=1LL;
 for(W i=2LL;i<=n;++i){if(d>MAX_W/i)return false;d*=i;}
 out=d;return true;
}
// Compare 3*|b| with 13*d without ever forming 13*d. The input
// magnitude guard precedes negation, and 3*MAX_MAG fits signed W.
constexpr Relation bound(W b,W d) noexcept {
 if(d<=0LL||b < -MAX_MAG||b>MAX_MAG)return Relation::unknown;
 const W scaled=3LL*(b<0LL?-b:b);
 const W q=scaled/13LL,r=scaled%13LL;
 if(q<d)return Relation::below;
 if(q==d&&r==0LL)return Relation::equal;
 return Relation::unknown;
}
constexpr Status evaluate(W n,Witness& out) noexcept {
 if(!admitted(n))return Status::outside_domain;
 W d=0LL;
 if(!factorial(n,d))return Status::invariant_failure;
 W prev=-2LL,cur=8LL;
 for(W i=3LL;i<=n;++i){
  if(prev < -MAX_MAG||prev>MAX_MAG||cur < -MAX_MAG||cur>MAX_MAG)
   return Status::invariant_failure;
  // Each input <=MAX_MAG; |next|<=7*MAX_MAG fits W.
  const W next=-4LL*cur-3LL*prev;
  if(next < -MAX_MAG||next>MAX_MAG)return Status::invariant_failure;
  prev=cur;cur=next;
 }
 const W b=n==1LL?prev:cur;
 const Relation rel=bound(b,d);
 if(rel==Relation::unknown||(rel==Relation::equal)!=(n==3LL))
  return Status::invariant_failure;
 out={n,b,d,rel};
 return Status::candidate_only;
}
// Alternate closed-form witness. Same author, not independent PENCE.
// Never perform arithmetic on externally supplied witness fields.
constexpr bool verify(W n,const Witness& observed) noexcept {
 if(!admitted(n))return false;
 W d=0LL;
 if(!factorial(n,d))return false;
 W p=1LL;
 for(W i=1LL;i<=n;++i){if(p>MAX_W/3LL)return false;p*=3LL;}
 const W magnitude=p-1LL;
 if(magnitude>MAX_MAG)return false;
 const W expected=n%2LL==0LL?magnitude:-magnitude;
 const Relation rel=bound(expected,d);
 return rel!=Relation::unknown&&(rel==Relation::equal)==(n==3LL)&&
  observed.n==n&&observed.numerator==expected&&observed.denominator==d&&observed.relation==rel;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
