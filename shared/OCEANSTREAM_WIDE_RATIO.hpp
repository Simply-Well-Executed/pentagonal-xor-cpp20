/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_WIDE_RATIO_HPP
#define SWE_OCEANSTREAM_WIDE_RATIO_HPP
#include "slipslidingtoolong.hpp"
namespace OCEANSTREAM::WIDE_RATIO {
namespace W=swe::slipslidingtoolong;using WORD=W::Register;using U64=unsigned long long;
constexpr unsigned WIDTH=128;constexpr W::u32 TAG=0x52415449u;
enum class STATE:unsigned char { HOLD,EXACT,INVALID,DIVIDE_BY_ZERO,OVERFLOW,GUARD_FAILURE };
constexpr WORD LIFT(U64 v) noexcept {auto r=W::make_register(WIDTH,TAG);r.limb[0]=static_cast<W::u32>(v);r.limb[1]=static_cast<W::u32>(v>>32);r.digest=W::checksum(r);return r;}
constexpr bool VALID(const WORD& a) noexcept{return a.bits==WIDTH&&a.tag==TAG&&W::GUARDMEMORYGUARD(a);}
constexpr bool ZERO(const WORD& a) noexcept{return !(a.limb[0]|a.limb[1]|a.limb[2]|a.limb[3]);}
constexpr int COMPARE(const WORD& a,const WORD& b) noexcept {for(unsigned i=4;i;--i){if(a.limb[i-1]<b.limb[i-1])return -1;if(a.limb[i-1]>b.limb[i-1])return 1;}return 0;}
struct DIVISION {STATE state{STATE::HOLD};WORD quotient{LIFT(0)},remainder{LIFT(0)};};
// Five 32-bit scratch limbs retain the temporary 129th bit.
// No unchecked shift of a guarded register or lost remainder.
constexpr DIVISION DIVIDE(const WORD& n,const WORD& d) noexcept {
 if(!VALID(n)||!VALID(d))return {STATE::GUARD_FAILURE};
 if(ZERO(d))return {STATE::DIVIDE_BY_ZERO};
 W::u32 r[5]{};auto q=LIFT(0);
 for(unsigned k=128;k;--k){
  unsigned bit=k-1;W::u32 carry=(n.limb[bit/32]>>(bit%32))&1u;
  for(unsigned i=0;i<5;++i){const auto next=r[i]>>31;r[i]=(r[i]<<1)|carry;carry=next;}
  if(carry)return {STATE::OVERFLOW};
  int cmp=r[4]?1:0;
  if(!cmp)for(unsigned i=4;i;--i){if(r[i-1]!=d.limb[i-1]){cmp=r[i-1]>d.limb[i-1]?1:-1;break;}}
  if(cmp>=0){U64 borrow=0;for(unsigned i=0;i<5;++i){const U64 right=(i<4?d.limb[i]:0u)+borrow;const U64 left=r[i];r[i]=static_cast<W::u32>(left-right);borrow=left<right?1u:0u;}if(borrow)return {STATE::INVALID};q.limb[bit/32]|=1u<<(bit%32);}
 }
 if(r[4])return {STATE::INVALID};
 auto rem=LIFT(0);for(unsigned i=0;i<4;++i)rem.limb[i]=r[i];q.digest=W::checksum(q);rem.digest=W::checksum(rem);
 if(!VALID(q)||!VALID(rem)||COMPARE(rem,d)>=0)return {STATE::INVALID};
 return {STATE::EXACT,q,rem};
}
struct GCD_RESULT{STATE state{STATE::HOLD};WORD value{LIFT(0)};};
constexpr GCD_RESULT GCD(WORD a,WORD b) noexcept {if(!VALID(a)||!VALID(b))return {STATE::GUARD_FAILURE};while(!ZERO(b)){const auto r=DIVIDE(a,b);if(r.state!=STATE::EXACT)return {r.state};a=b;b=r.remainder;}return {STATE::EXACT,a};}
struct RATIO{WORD numerator{LIFT(0)},denominator{LIFT(1)};};
struct RECEIPT{STATE state{STATE::HOLD};RATIO original{},reduced{};WORD divisor{LIFT(0)};};
constexpr RECEIPT REDUCE(const RATIO& s) noexcept {
 RECEIPT r{};r.original=s;
 if(!VALID(s.numerator)||!VALID(s.denominator)){r.state=STATE::GUARD_FAILURE;return r;}
 if(ZERO(s.denominator)){r.state=STATE::DIVIDE_BY_ZERO;return r;}
 const auto g=GCD(s.numerator,s.denominator);if(g.state!=STATE::EXACT){r.state=g.state;return r;}
 const auto n=DIVIDE(s.numerator,g.value),d=DIVIDE(s.denominator,g.value);
 if(n.state!=STATE::EXACT||d.state!=STATE::EXACT||!ZERO(n.remainder)||!ZERO(d.remainder)||ZERO(d.quotient)){r.state=STATE::INVALID;return r;}
 r.divisor=g.value;r.reduced={n.quotient,d.quotient};r.state=STATE::EXACT;return r;
}
}
#endif
