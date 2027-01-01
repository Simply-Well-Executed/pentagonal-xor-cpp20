/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_DEBATE_L01.hpp"
namespace {
namespace D=GLONASS::BIOFIZZ::DEBATE_L01;
using U=D::U;using K=D::Kind;
static_assert(static_cast<unsigned char>(~0ULL)==255U);
static_assert('0'==48&&'A'==65&&'F'==70&&'N'==78&&'U'==85&&'L'==76);
// Fixed-length uppercase hexadecimal CLI only. No unchecked shifts or
// access after the first terminator. Full U64 permitted for 16 digits.
bool word(const char* s,U digits,U& out) noexcept {
 if(!s||digits==0ULL||digits>16ULL)return false;
 U v=0ULL;
 for(U i=0ULL;i<digits;++i){
  const U c=static_cast<unsigned char>(s[i]);
  U n=0ULL;
  if(c>=48ULL&&c<=57ULL)n=c-48ULL;
  else if(c>=65ULL&&c<=70ULL)n=c-65ULL+10ULL;
  else return false;
  v=(v<<4ULL)|n;
 }
 if(s[digits]!=0)return false;
 out=v;return true;
}
bool equals(const char* a,const char* b) noexcept {
 for(U i=0ULL;i<12ULL;++i){
  if(a[i]!=b[i])return false;
  if(a[i]==0)return true;
 }
 return false;
}
}
int main(int argc,char** argv){
 // Exactly five arguments: presence, length, four raw bytes, expected kind, sentinel.
 if(argc!=6||!argv)return 10;
 U presence=0ULL,length=0ULL,raw=0ULL,kind=0ULL,sentinel=0ULL;
 if(!word(argv[1],16ULL,presence)||!word(argv[2],16ULL,length)||
    !word(argv[3],8ULL,raw)||!word(argv[4],1ULL,kind)||
    !word(argv[5],16ULL,sentinel)||kind>4ULL)return 11;
 D::Token token{static_cast<D::Presence>(presence),length,{}};
 for(U i=0ULL;i<4ULL;++i){
  const U octet=(raw>>(8ULL*(3ULL-i)))&255ULL;
  token.bytes[i]=static_cast<char>(octet);
  if(static_cast<unsigned char>(token.bytes[i])!=octet)return 12;
 }
 const D::Token before=token;
 const auto actual=D::decode(token);
 // Expected external codes deliberately mapped instead of relying on enum ordinals.
 constexpr K kinds[]={K::missing,K::zero,K::one,K::null_operand,K::invalid};
 constexpr const char* labels[]={"ABSENT","0","1","NULL","BAD_REQUEST"};
 if(actual!=kinds[kind])return 20;
 if(!equals(D::display(actual),labels[kind]))return 21;
 U numeric=sentinel;
 const bool got=D::numeric(actual,numeric);
 const bool want=kind==1ULL||kind==2ULL;
 const U expected=want?kind-1ULL:sentinel;
 if(got!=want||numeric!=expected)return 22;
 if(token.presence!=before.presence||token.length!=before.length)return 23;
 for(U i=0ULL;i<4ULL;++i)if(token.bytes[i]!=before.bytes[i])return 24;
 if(!D::RELEASE_HOLD||D::NATIVE_QUALIFIED||D::INDEPENDENT_PENCE)return 25;
 return 0;
}
