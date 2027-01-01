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
using U=D::U;using P=D::Presence;using K=D::Kind;
static_assert(static_cast<unsigned char>(~0ULL)==255u);
static_assert('0'==48&&'1'==49&&'N'==78&&'U'==85&&'L'==76);
constexpr bool same_text(const char* a,const char* b) noexcept {
 for(U i=0ULL;i<12ULL;++i){if(a[i]!=b[i])return false;if(a[i]==0)return true;}
 return false;
}
constexpr bool check(const D::Token& t,K expected) noexcept {
 const D::Token before=t;
 const K actual=D::decode(t);
 if(actual!=expected)return false;
 const char* label="BAD_REQUEST";
 switch(expected){
 case K::zero:label="0";break;
 case K::one:label="1";break;
 case K::missing:label="ABSENT";break;
 case K::null_operand:label="NULL";break;
 default:break;
 }
 if(!same_text(D::display(actual),label))return false;
 U sentinel=~0ULL;const bool got=D::numeric(actual,sentinel);
 if(expected==K::zero){if(!got||sentinel!=0ULL)return false;}
 else if(expected==K::one){if(!got||sentinel!=1ULL)return false;}
 else if(got||sentinel!=~0ULL)return false;
 if(t.presence!=before.presence||t.length!=before.length)return false;
 for(U i=0ULL;i<4ULL;++i)if(t.bytes[i]!=before.bytes[i])return false;
 return true;
}
constexpr bool challenge() noexcept {
 U count=0ULL;
 for(U i=0ULL;i<256ULL;++i){
  const D::Token t{P::present,1ULL,{static_cast<char>(i),78,85,76}};
  const K k=i==48ULL?K::zero:i==49ULL?K::one:K::invalid;
  if(!check(t,k))return false;
  ++count;
 }
 const D::Token null_token{P::present,4ULL,{78,85,76,76}};
 for(U pos=0ULL;pos<4ULL;++pos)for(U i=0ULL;i<256ULL;++i){
  if(i==static_cast<unsigned char>(null_token.bytes[pos]))continue;
  D::Token t=null_token;t.bytes[pos]=static_cast<char>(i);
  if(!check(t,K::invalid))return false;
  ++count;
 }
 if(!check(null_token,K::null_operand))return false;
 ++count;
 constexpr U lengths[]={0ULL,2ULL,3ULL,5ULL,~0ULL};
 for(U n:lengths){if(!check({P::present,n,{48,85,76,76}},K::invalid))return false;++count;}
 constexpr U missing_lengths[]={0ULL,1ULL,4ULL,~0ULL};
 for(U n:missing_lengths){if(!check({P::missing,n,{48,85,76,76}},n==0ULL?K::missing:K::invalid))return false;++count;}
 constexpr U bad_tags[]={2ULL,~0ULL};
 for(U tag:bad_tags){if(!check({static_cast<P>(tag),0ULL,{48,85,76,76}},K::invalid))return false;++count;}
 if(!check({P::present,1ULL,{48,static_cast<char>(255),0,88}},K::zero))return false;
 if(!check({P::present,1ULL,{49,static_cast<char>(255),0,88}},K::one))return false;
 count+=2ULL;
 return count==1290ULL;
}
static_assert(challenge());
int main(){return challenge()?0:1;}
