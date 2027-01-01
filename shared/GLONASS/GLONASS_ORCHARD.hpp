// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::ORCHARD {
using U=unsigned long long;
enum class STATUS:unsigned { HOLD=1,REJECTED,READY };
enum class EVIDENCE:unsigned { PENDING=1,RECONCILED,CONTRADICTED };
struct DIGEST { unsigned char bytes[32]{}; };
constexpr bool SAME(const DIGEST& a,const DIGEST& b) noexcept {
 for(unsigned i=0;i<32;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
struct CANDIDATE {
 U repository{},pr{},run{},job{},attempt{};
 unsigned char head[20]{};
};
constexpr bool VALID(const CANDIDATE& c) noexcept {
 if(!c.repository||!c.pr||!c.run||!c.job||!c.attempt)return false;
 bool nonzero=false;
 for(unsigned i=0;i<20;++i)if(c.head[i])nonzero=true;
 return nonzero;
}
constexpr bool SAME(const CANDIDATE& a,const CANDIDATE& b) noexcept {
 if(a.repository!=b.repository||a.pr!=b.pr||a.run!=b.run||
    a.job!=b.job||a.attempt!=b.attempt)return false;
 for(unsigned i=0;i<20;++i)if(a.head[i]!=b.head[i])return false;
 return true;
}
struct FUNGI {
 CANDIDATE candidate{};
 DIGEST arithmetic{};
 U receipt{};
 EVIDENCE state=EVIDENCE::PENDING;
};
struct FUNSION {
 CANDIDATE candidate{};
 DIGEST arithmetic{},provenance{};
 U receipt{};
 EVIDENCE state=EVIDENCE::PENDING;
};
struct PAR { FUNGI arithmetic{}; FUNSION provenance{}; };
constexpr bool KNOWN(EVIDENCE s) noexcept {
 return s==EVIDENCE::PENDING||s==EVIDENCE::RECONCILED||s==EVIDENCE::CONTRADICTED;
}
constexpr STATUS PAIRING(const PAR& p) noexcept {
 const auto& a=p.arithmetic;const auto& b=p.provenance;
 if(!KNOWN(a.state)||!KNOWN(b.state)||a.state==EVIDENCE::CONTRADICTED||
    b.state==EVIDENCE::CONTRADICTED)return STATUS::REJECTED;
 if(!VALID(a.candidate)||!VALID(b.candidate)||!SAME(a.candidate,b.candidate)||
    !SAME(a.arithmetic,b.arithmetic)||!a.receipt||!b.receipt||a.receipt==b.receipt)
  return STATUS::REJECTED;
 if(a.state!=EVIDENCE::RECONCILED||b.state!=EVIDENCE::RECONCILED)return STATUS::HOLD;
 return STATUS::READY;
}
struct PAIRED_PAIRS { unsigned left{},right{}; };
enum class KIND:unsigned { EMPTY,PAIR,BRANCH };
struct NODE {
 KIND kind=KIND::EMPTY;
 PAR pair{};
 PAIRED_PAIRS children{};
 unsigned leaves{},depth{},parent{};
};
// Append-only single-writer forest. Handles are one-based and local to instance.
// No hashing, authentication, persistent IO or cross-instance handle validity.
class PARRING {
 NODE nodes_[63]{};
 unsigned count_{};
public:
 constexpr PARRING() noexcept=default;
 PARRING(const PARRING&)=delete;
 PARRING& operator=(const PARRING&)=delete;
 constexpr unsigned COUNT() const noexcept{return count_;}
 constexpr bool READ(unsigned id,NODE& out) const noexcept {
  if(!id||id>count_)return false;
  out=nodes_[id-1];return true;
 }
 constexpr STATUS PLANT(const PAR& p,unsigned& id) noexcept {
  auto status=PAIRING(p);if(status!=STATUS::READY)return status;
  for(unsigned i=0;i<count_;++i){
   const auto& n=nodes_[i];if(n.kind!=KIND::PAIR)continue;
   if(SAME(n.pair.arithmetic.candidate,p.arithmetic.candidate))return STATUS::REJECTED;
   U a=p.arithmetic.receipt,b=p.provenance.receipt;
   if(a==n.pair.arithmetic.receipt||a==n.pair.provenance.receipt||
      b==n.pair.arithmetic.receipt||b==n.pair.provenance.receipt)return STATUS::REJECTED;
  }
  if(count_==63)return STATUS::HOLD;
  NODE n{};n.kind=KIND::PAIR;n.pair=p;n.leaves=1;n.depth=1;
  nodes_[count_]=n;id=++count_;return STATUS::READY;
 }
 constexpr STATUS FUSION(unsigned left,unsigned right,unsigned& id) noexcept {
  if(!left||!right||left>count_||right>count_||left==right)return STATUS::REJECTED;
  auto& a=nodes_[left-1];auto& b=nodes_[right-1];
  if(a.parent||b.parent)return STATUS::REJECTED;
  if(count_==63||a.leaves+b.leaves>32)return STATUS::HOLD;
  NODE n{};n.kind=KIND::BRANCH;n.children={left,right};
  n.leaves=a.leaves+b.leaves;n.depth=1+(a.depth>b.depth?a.depth:b.depth);
  nodes_[count_]=n;id=++count_;a.parent=id;b.parent=id;return STATUS::READY;
 }
 // Traverse in canonical left/right order; return original immutable pair.
 constexpr bool HARVEST(unsigned root,unsigned ordinal,PAR& out) const noexcept {
  if(!root||root>count_||ordinal>=nodes_[root-1].leaves)return false;
  for(unsigned step=0;step<63;++step){
   const auto& n=nodes_[root-1];
   if(n.kind==KIND::PAIR){out=n.pair;return ordinal==0;}
   if(n.kind!=KIND::BRANCH)return false;
   unsigned l=n.children.left,r=n.children.right;
   if(!l||!r||l>=root||r>=root)return false;
   unsigned leftCount=nodes_[l-1].leaves;
   if(ordinal<leftCount)root=l;
   else{ordinal-=leftCount;root=r;}
  }
  return false;
 }
};
}
