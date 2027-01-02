/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_DEBATE_L01.hpp"
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32)
#error Native Windows MSVC only
#endif
#if !defined(_M_IX86) && !defined(_M_X64)
#error Native Win32 or AMD64 required
#endif
namespace D=GLONASS::BIOFIZZ::DEBATE_L01;
using U=D::U;using W=D::W;using P=D::Presence;using K=D::Kind;
static_assert('0'==48&&'1'==49&&'N'==78&&'U'==85&&'L'==76);
struct Case {D::Token token;K expected;};
constexpr bool token_cases() noexcept {
 constexpr Case cases[]={
  {{P::present,1ULL,{'1'}},K::one},
  {{P::present,1ULL,{'0'}},K::zero},
  {{P::present,4ULL,{'N','U','L','L'}},K::null_operand},
  {{},K::missing},
  {{P::present,0ULL,{}},K::invalid},
  {{P::present,1ULL,{'2'}},K::invalid},
  {{P::present,2ULL,{'-','1'}},K::invalid},
  {{P::present,2ULL,{'0','1'}},K::invalid},
  {{P::present,2ULL,{'1',0}},K::invalid},
  {{static_cast<P>(2ULL),1ULL,{'1'}},K::invalid},
  {{P::present,5ULL,{'1'}},K::invalid},
  {{P::present,1ULL,{'1','X',0,'X'}},K::one}
 };
 U count=0ULL;
 for(const auto& c:cases){
  const D::Token before=c.token;
  const K actual=D::decode(c.token);
  if(actual!=c.expected)return false;
  U out=~0ULL;
  const bool got=D::numeric(actual,out);
  if(c.expected==K::one){if(!got||out!=1ULL)return false;}
  else if(c.expected==K::zero){if(!got||out!=0ULL)return false;}
  else if(got||out!=~0ULL)return false;
  if(c.token.presence!=before.presence||c.token.length!=before.length)return false;
  for(U i=0ULL;i<4ULL;++i)if(c.token.bytes[i]!=before.bytes[i])return false;
  ++count;
 }
 return count==12ULL;
}
// Named synthetic O01 arithmetic witness only, not a parser or selector.
constexpr bool key_example() noexcept {
 constexpr U m=0x8664ULL,h=0x020bULL,base=65536ULL;
 if(m>=base||h>=base)return false;
 const U packed=(m<<16ULL)|h;
 const U separate=34404ULL*base+523ULL;
 if(packed!=2254701067ULL||packed!=separate||packed/base!=m||packed%base!=h)return false;
 if((packed&0x80000000ULL)==0ULL||(packed>>16ULL)!=m||(packed&0xffffULL)!=h)return false;
 constexpr U contaminated=0xffff8664ULL,arm64=0xaa64ULL,swapped=0x6486ULL;
 return contaminated>=base&&(contaminated&0xffffULL)==m&&arm64!=m&&swapped!=m;
}
constexpr bool reflection_cases() noexcept {
 constexpr W expected[3][3]={{1LL,0LL,1LL},{0LL,-1LL,0LL},{1LL,0LL,1LL}};
 U count=0ULL,zeros=0ULL,positive=0ULL,negative=0ULL;
 for(W u=1LL;u<=3LL;++u)for(W v=-1LL;v<=1LL;++v){
  W a=99LL,b=99LL;
  const W e=expected[u-1LL][v+1LL];
  const auto status=e==0LL?D::OrbitStatus::exact:D::OrbitStatus::discrepancy;
  if(D::orbit({P::present,u,v},a)!=status||D::orbit({P::present,u,-v},b)!=status||a!=e||b!=e)return false;
  ++count;if(a==0LL)++zeros;else if(a>0LL)++positive;else ++negative;
 }
 W sentinel=99LL;
 if(D::orbit({P::missing,2LL,0LL},sentinel)!=D::OrbitStatus::missing||sentinel!=99LL)return false;
 if(D::orbit({P::present,4LL,0LL},sentinel)!=D::OrbitStatus::invalid||sentinel!=99LL)return false;
 if(D::orbit({P::present,2LL,-2LL},sentinel)!=D::OrbitStatus::invalid||sentinel!=99LL)return false;
 return count==9ULL&&zeros==4ULL&&positive==4ULL&&negative==1ULL;
}
static_assert(token_cases()&&key_example()&&reflection_cases());
int main(){return token_cases()&&key_example()&&reflection_cases()?0:1;}
