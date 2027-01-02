// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_OCTAPLEX_DISPATCH.hpp"
#include "GLONASS_MEMORYGON_UNIFIED.hpp"
namespace GLONASS::UNICORN::OCTAPLEX_GUARDED {
namespace N=OCTAPLEX_NATIVE;
namespace M=::GLONASS::MEMORYGON_UNIFIED;
using U=N::U;
enum class RESULT:unsigned {OK,REJECTED,ENTER_FAILED,WORK_FAILED,RESTORE_FAILED,POISONED};
struct REPORT {N::RECEIPT placement{};bool work{},restored{};};
inline bool same_affinity(const GROUP_AFFINITY& a,const GROUP_AFFINITY& b) noexcept {
 return a.Group==b.Group&&a.Mask==b.Mask;
}
// Single-thread companion to existing multi-worker dispatcher. No replacement.
class NATIVE {
 GROUP_AFFINITY previous_{};DWORD thread_{};bool active_{};
public:
 NATIVE()=default;NATIVE(const NATIVE&)=delete;NATIVE& operator=(const NATIVE&)=delete;
 ~NATIVE() noexcept {if(active_)restore();}
 bool enter(N::TARGET t,N::RECEIPT& r) noexcept {
  if(active_||!N::eligible(t))return false;
  GROUP_AFFINITY desired{};desired.Group=t.group;desired.Mask=KAFFINITY{1}<<t.logical;
  if(!SetThreadGroupAffinity(GetCurrentThread(),&desired,&previous_))return false;
  active_=true;thread_=GetCurrentThreadId();
  GROUP_AFFINITY actual{};PROCESSOR_NUMBER cpu{};
  GetCurrentProcessorNumberEx(&cpu);
  if(!GetThreadGroupAffinity(GetCurrentThread(),&actual)||!same_affinity(actual,desired)||
     cpu.Group!=t.group||cpu.Number!=t.logical)return false;
  r={t.core,t.group,t.logical,true};return true;
 }
 bool restore() noexcept {
  if(!active_||thread_!=GetCurrentThreadId())return false;
  GROUP_AFFINITY actual{};
  if(!SetThreadGroupAffinity(GetCurrentThread(),&previous_,nullptr)||
     !GetThreadGroupAffinity(GetCurrentThread(),&actual)||!same_affinity(actual,previous_))return false;
  active_=false;return true;
 }
 bool active() const noexcept{return active_;}
};
class DISPATCH {
 bool poisoned_{};
public:
 DISPATCH()=default;DISPATCH(const DISPATCH&)=delete;DISPATCH& operator=(const DISPATCH&)=delete;
 bool poisoned() const noexcept{return poisoned_;}
 // Caller serializes and accounts external stack, work and OS allocations.
 // Work must be noexcept, stage results privately, and not change affinity.
 template<class BACKEND,class WORK> RESULT run(BACKEND& backend,N::TARGET target,
 U external_bytes,WORK& work,REPORT& out) noexcept {
  if(poisoned_)return RESULT::POISONED;
  U total{};
  if(backend.active()||!target.core||target.logical>=sizeof(KAFFINITY)*8||
     !M::aggregate({sizeof(DISPATCH)+sizeof(BACKEND)+sizeof(REPORT),0,0,external_bytes},total))
   return RESULT::REJECTED;
  REPORT r{};
  bool entered=backend.enter(target,r.placement);
  if(!entered||!r.placement.observed||r.placement.core!=target.core||
     r.placement.group!=target.group||r.placement.logical!=target.logical){
   if(backend.active()&&(!backend.restore()||backend.active())){poisoned_=true;return RESULT::RESTORE_FAILED;}
   return RESULT::ENTER_FAILED;
  }
  if(!backend.active()){poisoned_=true;return RESULT::RESTORE_FAILED;}
  r.work=work();
  if(!backend.restore()||backend.active()){poisoned_=true;return RESULT::RESTORE_FAILED;}
  r.restored=true;out=r;
  return r.work?RESULT::OK:RESULT::WORK_FAILED;
 }
};
struct MOCK {
 bool on{},enter_ok{true},restore_ok{true};unsigned restores{};
 bool active() const noexcept{return on;}
 bool enter(N::TARGET t,N::RECEIPT& r) noexcept {
  on=true;if(!enter_ok)return false;r={t.core,t.group,t.logical,true};return true;
 }
 bool restore() noexcept {++restores;if(!restore_ok)return false;on=false;return true;}
};
struct WORK_FIXTURE {unsigned calls{};bool ok{true};bool operator()() noexcept {++calls;return ok;}};
inline bool regression() noexcept {
 if(!OCTAPLEX_DISPATCH::regression())return false;
 DISPATCH d;MOCK b;WORK_FIXTURE w;REPORT r{};N::TARGET t{1,0,0};
 if(d.run(b,t,M::O::BANK,w,r)!=RESULT::REJECTED||w.calls||
 d.run(b,t,65536,w,r)!=RESULT::OK||!r.restored||w.calls!=1||b.restores!=1)return false;
 b.enter_ok=false;
 if(d.run(b,t,65536,w,r)!=RESULT::ENTER_FAILED||b.active()||w.calls!=1||b.restores!=2)return false;
 b.enter_ok=true;w.ok=false;
 if(d.run(b,t,65536,w,r)!=RESULT::WORK_FAILED||!r.restored||w.calls!=2)return false;
 b.restore_ok=false;w.ok=true;
 return d.run(b,t,65536,w,r)==RESULT::RESTORE_FAILED&&d.poisoned()&&
 d.run(b,t,65536,w,r)==RESULT::POISONED&&w.calls==3;
}
// Explicit native opt-in. Caller must quarantine thread on RESTORE_FAILED.
// Native backend and poisoned dispatcher must remain in caller custody.
inline RESULT probe(DISPATCH& d,NATIVE& backend,U core,U external_bytes,REPORT& out) noexcept {
 PROCESSOR_NUMBER cpu{};GetCurrentProcessorNumberEx(&cpu);
 WORK_FIXTURE w;
 return d.run(backend,{core,cpu.Group,cpu.Number},external_bytes,w,out);
}
inline constexpr bool NATIVE_QUALIFIED=false,PHYSICAL_CORE_VERIFIED=false,
 PARALLEL_DISPATCH_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
