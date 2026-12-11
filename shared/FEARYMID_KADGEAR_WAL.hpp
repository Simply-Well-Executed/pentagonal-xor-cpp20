// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_CHROMOSOME_CUSTODY.hpp"
#include "GLONASS_MEMORYGON_CORE_DDR.hpp"
#include "GLONASS_COOKING11_T_WINDOWS_STORAGE_CONTRACT.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::WAL {
namespace C=CUSTODY;
namespace M=::GLONASS::MEMORYGON;
namespace J=::GLONASS::J3W5LA;
namespace N=::GLONASS::COOKING11::T::FUDGEMEAL::WAL::NATIVE_CONTRACT;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr unsigned SIZE=80+C::LIMIT;
struct INTENT { unsigned char bytes[SIZE]{}; };
struct TRACE { N::EVENT events[9]{}; unsigned count{}; U first{},last{}; };
// Fixed intent binds axis, epoch, revision, predecessor revision,
// first sequence, old/new cell count and exact canonical candidate.
constexpr bool prepare(const C::ACK& a,const GENOME& g,INTENT& out) noexcept {
 if(!valid(g)||!g.count||!a.epoch||a.revision==~U{0}||
    !same_axis(a.axis,g.axis)||a.first!=g.first||
    a.cells>=g.count)return false;
 if(a.revision){
  if(!valid(a.prior)||a.prior.count!=a.cells||
     !same_axis(a.prior.axis,a.axis)||a.prior.first!=a.first)return false;
  for(unsigned i=0;i<a.cells;++i){
   CELL x{},y{};
   if(!recover(a.prior,a.axis,a.first+i,x)||!recover(g,g.axis,g.first+i,y)||
      x.index!=y.index)return false;
  }
 }else if(a.cells||a.last_receipt)return false;
 C::WIRE w{};if(!C::serialize(g,w))return false;
 INTENT t{};auto* p=t.bytes;
 C::put(p,0x4B4457414C000001ULL);C::put(p+8,a.epoch);
 C::put(p+16,a.revision+1);C::put(p+24,g.axis.protocol);
 C::put(p+32,g.axis.source);C::put(p+40,g.axis.lineage);
 C::put(p+48,g.axis.generation);C::put(p+56,g.first);
 C::put(p+64,a.cells);C::put(p+72,g.count);
 for(unsigned i=0;i<w.size;++i)p[80+i]=w.bytes[i];
 out=t;return true;
}
// Reuse actual MEMORYGON reversible mapping for each canonical 64-byte
// segment. Independent expected bytes required; no compression claim.
constexpr J::RECORD record(const INTENT& t,unsigned block,U revision) noexcept {
 J::RECORD r{};r.string.length=64;
 for(unsigned i=0;i<64;++i){
  unsigned pos=block*64+i;
  r.string.bytes[i]=pos<SIZE?t.bytes[pos]:0;
 }
 r.custody={C::get(t.bytes+32),revision,0x4B4457414C000001ULL};
 r.integer.value=block;
 return r;
}
constexpr unsigned BLOCKS=(SIZE+63)/64;
struct FOLDED { M::FRAME frame[BLOCKS]{}; };
constexpr bool fold(const INTENT& t,FOLDED& out) noexcept {
 FOLDED f{};INTENT zero=t;
 for(unsigned i=80;i<SIZE;++i)zero.bytes[i]=0;
 for(unsigned b=0;b<BLOCKS;++b){
  const auto r=M::FORWARD(record(zero,b,0),record(t,b,1));
  if(r.status!=J::STATUS::PASS)return false;
  f.frame[b]=r.frame;
 }
 out=f;return true;
}
constexpr J::STATUS verify_fold(const INTENT& t,const FOLDED& f,
 const J::EVIDENCE& e) noexcept {
 INTENT zero=t;for(unsigned i=80;i<SIZE;++i)zero.bytes[i]=0;
 bool complete=true;
 for(unsigned b=0;b<BLOCKS;++b){
  const auto s=M::VERIFY(record(zero,b,0),record(t,b,1),f.frame[b],e);
  if(s==J::STATUS::REJECTED)return s;
  complete=complete&&s==J::STATUS::PASS;
 }
 return complete?J::STATUS::PASS:J::STATUS::HOLD;
}
// Three immutable objects: intent, log, state. Each contains the exact
// canonical transaction envelope; separate object namespaces required.
// Trace review delegates to existing native storage reviewer.
// This is NOT actual native storage or authentication.
enum class STATUS { HOLD, REJECTED, MODEL_READY };
struct REPORT { STATUS status; bool native_write_permitted; };
constexpr REPORT admit(const C::ACK& a,const GENOME& g,
 const INTENT& intent,const INTENT& log,const INTENT& state,
 const TRACE& it,const TRACE& lt,const TRACE& st,
 const FOLDED& f,const J::EVIDENCE& e,bool exclusive) noexcept {
 INTENT expected{};if(!prepare(a,g,expected))return {STATUS::REJECTED,false};
 const auto m=verify_fold(expected,f,e);
 if(m==J::STATUS::REJECTED)return {STATUS::REJECTED,false};
 const auto i=N::REVIEW(it.events,it.count,expected.bytes,intent.bytes);
 const auto l=N::REVIEW(lt.events,lt.count,expected.bytes,log.bytes);
 const auto s=N::REVIEW(st.events,st.count,expected.bytes,state.bytes);
 if(i.status==N::STATUS::REJECTED||l.status==N::STATUS::REJECTED||
    s.status==N::STATUS::REJECTED)return {STATUS::REJECTED,false};
 const bool ic=i.status==N::STATUS::SEQUENCE_COMPLETE;
 const bool lc=l.status==N::STATUS::SEQUENCE_COMPLETE;
 const bool sc=s.status==N::STATUS::SEQUENCE_COMPLETE;
 if((lt.count&&!ic)||(st.count&&!lc))return {STATUS::REJECTED,false};
 if((it.count&&(!it.first||it.last<it.first||it.first<=a.last_receipt))||
    (lt.count&&(!lt.first||lt.last<lt.first||lt.first<=it.last))||
    (st.count&&(!st.first||st.last<st.first||st.first<=lt.last)))
  return {STATUS::REJECTED,false};
 if(!exclusive||!ic||!lc||!sc||m!=J::STATUS::PASS)return {STATUS::HOLD,false};
 return {STATUS::MODEL_READY,false};
}
constexpr TRACE trace(U first,unsigned count=9) noexcept {
 TRACE t{};t.count=count;t.first=first;t.last=first+8;
 for(unsigned i=0;i<9;++i)t.events[i]={static_cast<N::STAGE>(i),true,
  (i==1||i==5||i==6||i==7)?SIZE:0,0};
 return t;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};CELL c{};
 if(!decode(0,c)||!append(g,g.axis,10,c))return false;
 C::ACK a{8,0,g.axis,g.first,0,{},0};
 INTENT t{};FOLDED f{};
 if(!prepare(a,g,t)||!fold(t,f))return false;
 J::EVIDENCE e{};for(auto& x:e.lane)x=J::WITNESS::VERIFIED;
 TRACE none{},i=trace(1),l=trace(10),s=trace(19);
 if(admit(a,g,t,t,t,i,l,s,f,e,true).status!=STATUS::MODEL_READY)return false;
 if(admit(a,g,t,t,t,i,l,s,f,e,false).status!=STATUS::HOLD)return false;
 if(admit(a,g,t,t,t,none,l,s,f,e,true).status!=STATUS::REJECTED)return false;
 if(admit(a,g,t,t,t,i,l,none,f,e,true).status!=STATUS::HOLD)return false;
 INTENT bad=t;bad.bytes[80]^=1;
 if(admit(a,g,t,t,bad,i,l,s,f,e,true).status!=STATUS::REJECTED)return false;
 a.revision=1;a.cells=1;a.prior=g;a.last_receipt=27;
 if(!decode(1,c)||!append(g,g.axis,11,c))return false;
 g.chromosome[0].packed[0]=(g.chromosome[0].packed[0]+1)%243;
 return !prepare(a,g,t);
}
// Large transitive constexpr workload intentionally not asserted until
// native MSVC resource limits are reviewed; fixtures callable by test harness.
}
