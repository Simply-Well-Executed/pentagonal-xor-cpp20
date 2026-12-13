// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA_HANZI.hpp"
namespace GLONASS::ZODIARA::HANZEYE {
namespace H=HANZI;
using K=H::KIND;
enum class OP { PREDICATE,ALL,NOT,AND,OR };
enum class FIELD : unsigned { PERSON,EDGE,SOURCE,TICK,ADDRESS,CLASS,VERSION,TRANSACTION,VALID_FROM,VALID_UNTIL,SPATIAL };
struct NODE {
 OP op{};unsigned left{},right{};FIELD field{};
 H::TOKEN value{};unsigned begin{},end{};
};
struct TREE {NODE node[128]{};unsigned count{},root{};};
constexpr bool field(const char* s,H::TOKEN group,H::TOKEN name,FIELD& out) noexcept {
 if(name.kind!=K::WORD)return false;
 const char* p=s+name.begin;unsigned n=name.length;
 if(group.kind==K::QUIS){
  if(H::word(p,n,"PERSON")){out=FIELD::PERSON;return true;}
  if(H::word(p,n,"CLASS")){out=FIELD::CLASS;return true;}
 }
 if(group.kind==K::NEXUS&&H::word(p,n,"EDGE")){out=FIELD::EDGE;return true;}
 if(group.kind==K::VERITAS){
  if(H::word(p,n,"SOURCE")){out=FIELD::SOURCE;return true;}
  if(H::word(p,n,"VERSION")){out=FIELD::VERSION;return true;}
  if(H::word(p,n,"TRANSACTION")){out=FIELD::TRANSACTION;return true;}
 }
 if(group.kind==K::TEMPUS){
  if(H::word(p,n,"TICK")){out=FIELD::TICK;return true;}
  if(H::word(p,n,"VALID_FROM")){out=FIELD::VALID_FROM;return true;}
  if(H::word(p,n,"VALID_UNTIL")){out=FIELD::VALID_UNTIL;return true;}
 }
 if(group.kind==K::LOCUS){
  if(H::word(p,n,"ADDRESS")){out=FIELD::ADDRESS;return true;}
  if(H::word(p,n,"SPATIAL")){out=FIELD::SPATIAL;return true;}
 }
 return false;
}
// Grammar: QUAERO expression END; OR < AND < NOT < primary.
// Primary = ALL | group field '=' (NUMBER|UNKNOWN) | '(' expression ')'.
// Left-associative binary nodes, children precede parents.
namespace detail {
struct PARSER {
 const char* source;const H::STREAM& stream;TREE tree{};unsigned at{};
 constexpr H::TOKEN peek() const noexcept{return stream.token[at];}
 constexpr bool eat(K k) noexcept{if(peek().kind!=k)return false;++at;return true;}
 constexpr bool add(NODE v,unsigned& id) noexcept{
  if(tree.count>=128)return false;id=tree.count;tree.node[tree.count++]=v;return true;
 }
 constexpr bool primary(unsigned depth,unsigned& id) noexcept{
  if(depth>=16)return false;
  auto t=peek();
  if(eat(K::OPEN)){if(!expr(depth+1,id)||!eat(K::CLOSE))return false;return true;}
  if(eat(K::ALL))return add({OP::ALL,0,0,{}, {},t.begin,t.begin+t.length},id);
  if(t.kind!=K::QUIS&&t.kind!=K::NEXUS&&t.kind!=K::VERITAS&&t.kind!=K::TEMPUS&&t.kind!=K::LOCUS)return false;
  ++at;auto name=peek();FIELD f{};
  if(!field(source,t,name,f))return false;
  ++at;if(!eat(K::EQ))return false;
  auto v=peek();if(v.kind!=K::NUMBER&&v.kind!=K::UNKNOWN)return false;
  ++at;return add({OP::PREDICATE,0,0,f,v,t.begin,v.begin+v.length},id);
 }
 constexpr bool unary(unsigned depth,unsigned& id) noexcept{
  if(depth>=16)return false;
  auto t=peek();if(!eat(K::NOT))return primary(depth,id);
  unsigned child=0;if(!unary(depth+1,child))return false;
  return add({OP::NOT,child,0,{}, {},t.begin,tree.node[child].end},id);
 }
 constexpr bool conjunction(unsigned depth,unsigned& id) noexcept{
  if(!unary(depth,id))return false;
  while(eat(K::AND)){unsigned r=0;if(!unary(depth,r))return false;
   if(!add({OP::AND,id,r,{}, {},tree.node[id].begin,tree.node[r].end},id))return false;}
  return true;
 }
 constexpr bool expr(unsigned depth,unsigned& id) noexcept{
  if(!conjunction(depth,id))return false;
  while(eat(K::OR)){unsigned r=0;if(!conjunction(depth,r))return false;
   if(!add({OP::OR,id,r,{}, {},tree.node[id].begin,tree.node[r].end},id))return false;}
  return true;
 }
};
}
constexpr bool parse(const char* s,unsigned n,TREE& out) noexcept{
 H::STREAM tokens{};if(!H::lex(s,n,tokens))return false;
 detail::PARSER p{s,tokens};unsigned root=0;
 if(!p.eat(K::QUAERO)||!p.expr(0,root)||p.peek().kind!=K::END)return false;
 p.tree.root=root;out=p.tree;return true;
}
}
