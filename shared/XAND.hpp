/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::XAND {
using U=unsigned long long;
// Proposed explicit XAND semantics: XNOR (equivalence), identity true.
constexpr bool XAND(bool a,bool b) noexcept {return a==b;}
constexpr U WORD(U a,U b) noexcept {return ~(a^b);}
inline constexpr bool START=true;
// ANDORANDXOR retains a common conjunction around either tail.
// Inputs are already evaluated pure Boolean values.
struct TAILS {bool andor,andxor;};
constexpr TAILS ANDORANDXOR(bool gate,bool a,bool b) noexcept {
 return {gate&&(a||b),gate&&(a!=b)};
}
constexpr bool UNION(bool a,bool b) noexcept {return a||b;}
constexpr bool OR_XOR(bool a,bool b) noexcept {
 const auto t=ANDORANDXOR(true,a,b);
 return t.andor||t.andxor;
}
constexpr bool VERIFY() noexcept {
 for(unsigned i=0;i<8;++i){
  const bool g=bool(i&4),a=bool(i&2),b=bool(i&1);
  const auto t=ANDORANDXOR(g,a,b);
  if(t.andor!=(g&&(a||b))||t.andxor!=(g&&(a^b)))return false;
  if(OR_XOR(a,b)!=UNION(a,b)||XAND(START,a)!=a||XAND(a,START)!=a)return false;
  if(XAND(XAND(g,a),b)!=XAND(g,XAND(a,b)))return false;
 }
 return true;
}
static_assert(VERIFY());
static_assert(WORD(~0ULL,0x1234ULL)==0x1234ULL);
static_assert(!XAND(true,false)&&XAND(false,false));
}
