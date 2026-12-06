/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "XAND_AIRGAP.hpp"
namespace SWE::XAND::SHORT_CIRCUIT {
namespace A=::SWE::XAND::AIRGAP;
enum class OP:unsigned char {OR,AND,XOR,XAND};
enum class TAIL:unsigned char {MISSING,NOP,EVALUATED,UNRESOLVED,INVALID};
struct REPORT {A::RESULT result;TAIL tail;};
template<class RIGHT> constexpr REPORT NULLoperandTERMINATEwithNOP(OP op,A::RESULT left,RIGHT&& right) {
 if(static_cast<unsigned>(op)>3)return {{A::STATE::INVALID,false},TAIL::INVALID};
 if(left.state!=A::STATE::READY)return {left,TAIL::MISSING};
 if((op==OP::OR&&left.value)||(op==OP::AND&&!left.value))return {left,TAIL::NOP};
 const auto r=right();
 if(r.state!=A::STATE::READY)return {r,TAIL::UNRESOLVED};
 const bool a=left.value,b=r.value;
 return {{A::STATE::READY,op==OP::OR?a||b:op==OP::AND?a&&b:op==OP::XOR?a!=b:a==b},TAIL::EVALUATED};
}
constexpr bool VERIFY() {
 for(unsigned o=0;o<4;++o)for(unsigned a=0;a<2;++a)for(unsigned b=0;b<2;++b){
  unsigned calls=0;
  auto r=NULLoperandTERMINATEwithNOP(static_cast<OP>(o),{A::STATE::READY,bool(a)},[&](){++calls;return A::RESULT{A::STATE::READY,bool(b)};});
  const bool skip=(o==0&&a)||(o==1&&!a);
  const bool expected=o==0?a||b:o==1?a&&b:o==2?a!=b:a==b;
  if(r.result.state!=A::STATE::READY||r.result.value!=expected||calls!=unsigned(!skip)||r.tail!=(skip?TAIL::NOP:TAIL::EVALUATED))return false;
 }
 unsigned calls=0;
 auto r=NULLoperandTERMINATEwithNOP(OP::OR,{},[&](){++calls;return A::RESULT{A::STATE::READY,true};});
 return !calls&&r.result.state==A::STATE::HOLD&&r.tail==TAIL::MISSING;
}
static_assert(VERIFY());
inline constexpr bool NATIVE_QUALIFIED=false;
}
