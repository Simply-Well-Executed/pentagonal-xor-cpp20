// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA_HANZEYE.hpp"
#include "SUMINSTAR.hpp"
namespace GLONASS::ZODIARA {
namespace P=HANZEYE;
namespace S=::GLONASS::SUMINSTAR;
using U=HANZI::U;
enum class STATUS { HOLD, SYNTAX, SEMANTIC, READY };
enum class TRUTH { UNKNOWN, FALSE_VALUE, TRUE_VALUE };
struct NODE {
 P::OP op{};unsigned left{},right{},axis{};U value{};bool unknown=false;
 unsigned begin{},end{};
};
struct KERNEL {
 char source[1024]{};unsigned length{};
 NODE node[128]{};unsigned count{},root{};
 STATUS status=STATUS::HOLD;
};
constexpr bool predicate(const P::NODE& n,NODE& out) noexcept {
 unsigned a=unsigned(n.field);if(a>=11)return false;
 out.axis=a;
 const auto v=n.value;
 if(v.kind==HANZI::KIND::UNKNOWN){
  if(a!=8&&a!=9&&a!=10)return false;
  out.unknown=true;out.value=0;return true;
 }
 if(v.kind!=HANZI::KIND::NUMBER)return false;
 if(a==8||a==9){
  if(v.number>1000000)return false;
  const long long year=v.negative?-static_cast<long long>(v.number):static_cast<long long>(v.number);
  out.value=U(year+1000001);return true;
 }
 if(v.negative)return false;
 if(a!=3&&a!=7&&v.number>0xffffffffULL)return false;
 if((a==0||a==1||a==2||a==5||a==6||a==7||a==10)&&!v.number)return false;
 out.value=v.number;return true;
}
// Compile to canonical typed axes; retain original source and span trace.
// No query execution, relationship inference or lossy natural-language rewrite.
constexpr STATUS compile(const char* source,unsigned length,KERNEL& out) noexcept {
 P::TREE t{};if(!P::parse(source,length,t))return STATUS::SYNTAX;
 KERNEL k{};k.length=length;k.count=t.count;k.root=t.root;
 for(unsigned i=0;i<length;++i)k.source[i]=source[i];
 for(unsigned i=0;i<t.count;++i){
  const auto& n=t.node[i];auto& v=k.node[i];
  v.op=n.op;v.left=n.left;v.right=n.right;v.begin=n.begin;v.end=n.end;
  if(n.op==P::OP::PREDICATE&&!predicate(n,v))return STATUS::SEMANTIC;
 }
 k.status=STATUS::READY;out=k;return STATUS::READY;
}
// Verify public kernel by recompiling its retained source before use.
constexpr bool verify(const KERNEL& k) noexcept {
 if(k.status!=STATUS::READY||!k.length||k.length>1024||!k.count||k.count>128)return false;
 KERNEL t{};if(compile(k.source,k.length,t)!=STATUS::READY||t.count!=k.count||t.root!=k.root)return false;
 for(unsigned i=0;i<k.count;++i){
  const auto a=k.node[i],b=t.node[i];
  if(a.op!=b.op||a.left!=b.left||a.right!=b.right||a.axis!=b.axis||a.value!=b.value||
     a.unknown!=b.unknown||a.begin!=b.begin||a.end!=b.end)return false;
 }
 return true;
}
constexpr TRUTH negate(TRUTH a) noexcept {
 return a==TRUTH::UNKNOWN?a:a==TRUTH::TRUE_VALUE?TRUTH::FALSE_VALUE:TRUTH::TRUE_VALUE;
}
constexpr TRUTH conjunction(TRUTH a,TRUTH b) noexcept {
 if(a==TRUTH::FALSE_VALUE||b==TRUTH::FALSE_VALUE)return TRUTH::FALSE_VALUE;
 return a==TRUTH::UNKNOWN||b==TRUTH::UNKNOWN?TRUTH::UNKNOWN:TRUTH::TRUE_VALUE;
}
constexpr TRUTH disjunction(TRUTH a,TRUTH b) noexcept {
 if(a==TRUTH::TRUE_VALUE||b==TRUTH::TRUE_VALUE)return TRUTH::TRUE_VALUE;
 return a==TRUTH::UNKNOWN||b==TRUTH::UNKNOWN?TRUTH::UNKNOWN:TRUTH::FALSE_VALUE;
}
// Reference semantic evaluator for a single row, not QUAERO retrieval.
// Unknown sentinel matches only explicit UNKNOWN; NOT does not invent evidence.
constexpr TRUTH evaluate(const KERNEL& k,const S::ROW& r) noexcept {
 if(!verify(k)||!S::valid(r))return TRUTH::UNKNOWN;
 TRUTH v[128]{};
 for(unsigned i=0;i<k.count;++i){
  const auto n=k.node[i];
  switch(n.op){
   case P::OP::ALL:v[i]=TRUTH::TRUE_VALUE;break;
   case P::OP::NOT:v[i]=negate(v[n.left]);break;
   case P::OP::AND:v[i]=conjunction(v[n.left],v[n.right]);break;
   case P::OP::OR:v[i]=disjunction(v[n.left],v[n.right]);break;
   case P::OP::PREDICATE:{
    const U x=S::axis(r,n.axis);
    const bool missing=n.axis>=8&&!x;
    v[i]=n.unknown?(missing?TRUTH::TRUE_VALUE:TRUTH::FALSE_VALUE):
      missing?TRUTH::UNKNOWN:x==n.value?TRUTH::TRUE_VALUE:TRUTH::FALSE_VALUE;
    break;
   }
  }
 }
 return v[k.root];
}
inline constexpr bool RELEASE_HOLD=true;
}
