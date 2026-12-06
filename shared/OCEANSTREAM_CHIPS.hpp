/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_CHIPS_HPP
#define SWE_OCEANSTREAM_CHIPS_HPP
namespace OCEANSTREAM::CHIPS {
using CHIP=unsigned char;static_assert(static_cast<CHIP>(~0u)==255u);
constexpr unsigned BUS_WIDTH=8,CAPACITY=16;
enum class STATE:CHIP{HOLD,EXACT,INVALID,OVERFLOW,DIVIDE_BY_ZERO,STORAGE_HOLD};
struct NUMBER{CHIP limb[CAPACITY]{};unsigned used{1};};
constexpr void SHRINK(NUMBER& n) noexcept{while(n.used>1&&!n.limb[n.used-1])--n.used;}
constexpr bool VALID(const NUMBER& n) noexcept{if(!n.used||n.used>CAPACITY||(n.used>1&&!n.limb[n.used-1]))return false;for(unsigned i=n.used;i<CAPACITY;++i)if(n.limb[i])return false;return true;}
constexpr NUMBER LIFT(unsigned long long v) noexcept{NUMBER n{};for(unsigned i=0;i<8;++i){n.limb[i]=static_cast<CHIP>(v&255u);v>>=8;}n.used=8;SHRINK(n);return n;}
constexpr int COMPARE(const NUMBER& a,const NUMBER& b) noexcept{if(a.used!=b.used)return a.used<b.used?-1:1;for(unsigned i=a.used;i;--i)if(a.limb[i-1]!=b.limb[i-1])return a.limb[i-1]<b.limb[i-1]?-1:1;return 0;}
struct RESULT{STATE state{STATE::HOLD};NUMBER value{};};
constexpr RESULT ADD(const NUMBER& a,const NUMBER& b,unsigned budget=CAPACITY) noexcept{
 if(!VALID(a)||!VALID(b)||!budget||budget>CAPACITY)return {STATE::INVALID};
 if(a.used>budget||b.used>budget)return {STATE::STORAGE_HOLD};
 NUMBER r{};unsigned carry=0;for(unsigned i=0;i<CAPACITY;++i){const unsigned s=unsigned(a.limb[i])+unsigned(b.limb[i])+carry;r.limb[i]=static_cast<CHIP>(s&255u);carry=s>>8;}
 if(carry)return {STATE::OVERFLOW};r.used=CAPACITY;SHRINK(r);if(r.used>budget)return {STATE::STORAGE_HOLD};return {STATE::EXACT,r};
}
constexpr RESULT SUBTRACT(const NUMBER& a,const NUMBER& b) noexcept{
 if(!VALID(a)||!VALID(b)||COMPARE(a,b)<0)return {STATE::INVALID};
 NUMBER r{};unsigned borrow=0;for(unsigned i=0;i<CAPACITY;++i){const unsigned right=unsigned(b.limb[i])+borrow,left=a.limb[i];borrow=left<right?1u:0u;r.limb[i]=static_cast<CHIP>((left+256u-right)&255u);}
 if(borrow)return {STATE::INVALID};r.used=CAPACITY;SHRINK(r);return {STATE::EXACT,r};
}
static_assert(ADD(LIFT(255),LIFT(1)).value.used==2);
static_assert(ADD(LIFT(255),LIFT(1),1).state==STATE::STORAGE_HOLD);
static_assert(SUBTRACT(LIFT(256),LIFT(1)).value.used==1);
}
#endif
