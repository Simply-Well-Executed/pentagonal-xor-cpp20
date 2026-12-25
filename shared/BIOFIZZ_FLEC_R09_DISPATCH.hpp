/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R07_SCHEDULER.hpp"
// Additive R09 successor: cancellation-first start barrier and explicit native fault custody.
// Native OS boundary only. Single serialized owner; fixed finite workload, no external libraries.
#if !defined(_WIN64) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows x64 MSVC required
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace GLONASS::BIOFIZZ::FLEC_R09::DISPATCH {
namespace S=FLEC_R07::SCHEDULER;namespace M=FLEC_R07::MEMORY;using M::U;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr U STACK=1048576,WORKSPACE=65536,OVERHEAD=65536,OUTPUT=4096;
inline constexpr unsigned MAX_N=8192;
inline constexpr DWORD START_WAIT_MS=10000;
struct JOB {M::TOKEN token{};unsigned n{};};
enum class PHASE:unsigned {EMPTY,ADMITTED,ALLOCATED,STARTED,JOINED,RECLAIMED,RELEASED};
enum class FAULT:unsigned {NONE,GATE_CREATE,CANCEL_CREATE,ADMIT,ALLOCATE,QUERY,THREAD_CREATE,CANCEL_SIGNAL,START_SIGNAL,WAIT,EXIT_CODE,WORKER_TERMINAL,THREAD_CLOSE,FREE,RELEASE,GATE_CLOSE,CANCEL_CLOSE};
struct FAULT_RECORD {FAULT kind{};DWORD error{},observation{};unsigned slot{};};
struct WITNESS {M::TOKEN token{};U sum{};LONGLONG begin{},end{};DWORD thread{},exit_code{},start_wait{},worker_error{};bool result{},cancelled{};PHASE phase{};};
struct SLOT {
 JOB job{};HANDLE thread{},gate{},cancel{};U* work{};WITNESS witness{};
};
inline DWORD WINAPI worker(void* arg) noexcept {
 auto& s=*static_cast<SLOT*>(arg);
 LARGE_INTEGER a{},b{};
 const HANDLE events[2]={s.cancel,s.gate};
 const DWORD start=WaitForMultipleObjects(2,events,FALSE,START_WAIT_MS);
 s.witness.start_wait=start;
 if(start==WAIT_OBJECT_0){s.witness.cancelled=true;return 2;}
 if(start!=WAIT_OBJECT_0+1){
  if(start==WAIT_FAILED)s.witness.worker_error=GetLastError();
  return 3;
 }
 if(!QueryPerformanceCounter(&a)){s.witness.worker_error=GetLastError();return 3;}
 s.witness.begin=a.QuadPart;
 U acc=0;
 for(unsigned i=0;i<s.job.n;++i){
  const DWORD wait=WaitForSingleObject(s.cancel,0);
  if(wait==WAIT_OBJECT_0){s.witness.cancelled=true;return 2;}
  if(wait!=WAIT_TIMEOUT){if(wait==WAIT_FAILED)s.witness.worker_error=GetLastError();return 3;}
  s.work[i]=U(i)+1;acc+=s.work[i];
 }
 if(!QueryPerformanceCounter(&b)){s.witness.worker_error=GetLastError();return 3;}
 s.witness.end=b.QuadPart;s.witness.sum=acc;s.witness.result=true;return 0;
}
// Keep alive until all handles and reservations drain. No external mutation or copy.
class OWNER {
 inline static volatile LONG claimed_=0; // one authority in this linked image, never reset
 M::STATE state_{};SLOT slot_[M::CAP]{};
 HANDLE gate_{},cancel_{};LONGLONG frequency_{};
 bool opened_{},poisoned_{};unsigned wave_count_{};
 FAULT_RECORD fault_[32]{};unsigned fault_count_{};bool fault_overflow_{};
 void fault(FAULT kind,DWORD error,DWORD observation=0,unsigned slot=M::CAP) noexcept {
  poisoned_=true;
  if(fault_count_<32)fault_[fault_count_++]={kind,error,observation,slot};else fault_overflow_=true;
 }
 public:
 OWNER() noexcept=default;
 OWNER(const OWNER&)=delete;OWNER& operator=(const OWNER&)=delete;
 bool open(U baseline) noexcept {
  if(opened_||poisoned_||baseline<65536||baseline>M::CEILING)return false;
  SYSTEM_INFO info{};GetSystemInfo(&info);
  LARGE_INTEGER q{};
  if(info.dwPageSize!=M::PAGE||info.dwAllocationGranularity!=65536||
    !QueryPerformanceFrequency(&q)||q.QuadPart<=0)return false;
  if(InterlockedCompareExchange(&claimed_,1,0)!=0)return false;
  if(!M::initialize(baseline,state_)){poisoned_=true;return false;}
  frequency_=q.QuadPart;opened_=true;return true;
 }
 bool start(const JOB* jobs,unsigned n,bool cancelled_before_gate=false) noexcept {
  if(!opened_||poisoned_||wave_count_||gate_||cancel_||!jobs||!n||n>M::CAP)return false;
  // Transactional dry-run before native calls. The real owner remains serial.
  M::STATE check=state_;
  for(unsigned i=0;i<n;++i){
   if(!jobs[i].n||jobs[i].n>MAX_N||(i&&jobs[i].token.job<=jobs[i-1].token.job)||
     !M::admit(check,{jobs[i].token,WORKSPACE,STACK,OUTPUT,OVERHEAD}))return false;
  }
  wave_count_=n;
  for(unsigned i=0;i<n;++i){slot_[i].job=jobs[i];slot_[i].witness.token=jobs[i].token;}
  gate_=CreateEventW(nullptr,TRUE,FALSE,nullptr);
  if(!gate_){fault(FAULT::GATE_CREATE,GetLastError());return false;}
  cancel_=CreateEventW(nullptr,TRUE,FALSE,nullptr);
  if(!cancel_){fault(FAULT::CANCEL_CREATE,GetLastError());return false;}
  for(unsigned i=0;i<n;++i){
   auto& s=slot_[i];s.job=jobs[i];s.witness={};s.witness.token=jobs[i].token;
   if(!M::admit(state_,{jobs[i].token,WORKSPACE,STACK,OUTPUT,OVERHEAD})){fault(FAULT::ADMIT,0,0,i);break;}
   s.witness.phase=PHASE::ADMITTED;
   s.work=static_cast<U*>(VirtualAlloc(nullptr,static_cast<SIZE_T>(WORKSPACE),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
   if(!s.work){fault(FAULT::ALLOCATE,GetLastError(),0,i);break;}
   s.witness.phase=PHASE::ALLOCATED;
   MEMORY_BASIC_INFORMATION region{};
   const SIZE_T queried=VirtualQuery(s.work,&region,sizeof(region));
   if(!queried){fault(FAULT::QUERY,GetLastError(),0,i);break;}
   if(queried!=sizeof(region)||region.AllocationBase!=s.work||region.BaseAddress!=s.work||
      region.RegionSize!=WORKSPACE||region.State!=MEM_COMMIT||region.Protect!=PAGE_READWRITE){
    fault(FAULT::QUERY,ERROR_INVALID_DATA,0,i);break;
   }
   s.gate=gate_;s.cancel=cancel_;
   s.thread=CreateThread(nullptr,static_cast<SIZE_T>(STACK),worker,&s,STACK_SIZE_PARAM_IS_A_RESERVATION,&s.witness.thread);
   if(!s.thread){fault(FAULT::THREAD_CREATE,GetLastError(),0,i);break;}
   // Main writes phase only; worker writes separate result fields after gate opens.
   s.witness.phase=PHASE::STARTED;
  }
  // Never attempt to open the start gate on a partial setup or pre-start cancellation.
  // The worker observes cancellation directly; unsuccessful cancellation retains a fault
  // and bounded start waits. A failed start signal is an uncertainty, not proof of no execution.
  if(poisoned_||cancelled_before_gate){
   if(!SetEvent(cancel_))fault(FAULT::CANCEL_SIGNAL,GetLastError());
   return !poisoned_;
  }
  if(!SetEvent(gate_)){
   fault(FAULT::START_SIGNAL,GetLastError());
   if(!SetEvent(cancel_))fault(FAULT::CANCEL_SIGNAL,GetLastError());
   return false;
  }
  return true;
 }
 bool request_cancel() noexcept {
  if(!cancel_)return false;
  if(!SetEvent(cancel_)){fault(FAULT::CANCEL_SIGNAL,GetLastError());return false;}
  return true;
 }
 // Timeout/failure retains handles, workspace and reservation; no next wave.
 // Caller must retain OWNER storage until successful drain or process termination.
 bool drain(DWORD timeout_ms) noexcept {
  if(!opened_)return false;
  for(unsigned i=0;i<M::CAP;++i){
   auto& s=slot_[i];
   if(s.thread){
    const DWORD waited=WaitForSingleObject(s.thread,timeout_ms);
    if(waited!=WAIT_OBJECT_0){fault(FAULT::WAIT,waited==WAIT_FAILED?GetLastError():0,waited,i);return false;}
    DWORD code=0;if(!GetExitCodeThread(s.thread,&code)){fault(FAULT::EXIT_CODE,GetLastError(),0,i);return false;}
    s.witness.exit_code=code;s.witness.phase=PHASE::JOINED;
    if(!((code==0&&s.witness.result&&!s.witness.cancelled)||(code==2&&s.witness.cancelled&&!s.witness.result)))
      fault(FAULT::WORKER_TERMINAL,s.witness.worker_error,code,i);
    if(!CloseHandle(s.thread)){fault(FAULT::THREAD_CLOSE,GetLastError(),0,i);return false;}s.thread=nullptr;
   }
   if(s.work){if(!VirtualFree(s.work,0,MEM_RELEASE)){fault(FAULT::FREE,GetLastError(),0,i);return false;}s.work=nullptr;}
   if(s.witness.phase!=PHASE::EMPTY&&s.witness.phase!=PHASE::RELEASED){
    s.witness.phase=PHASE::RECLAIMED;
    // Output is inline in precharged owner escrow; no external allocation/transfer.
    if(!M::release(state_,{s.job.token,true,true,true})){fault(FAULT::RELEASE,0,0,i);return false;}
    s.witness.phase=PHASE::RELEASED;
   }
  }
  if(gate_){if(!CloseHandle(gate_)){fault(FAULT::GATE_CLOSE,GetLastError());return false;}gate_=nullptr;}
  if(cancel_){if(!CloseHandle(cancel_)){fault(FAULT::CANCEL_CLOSE,GetLastError());return false;}cancel_=nullptr;}
  return true;
 }
 bool read(unsigned i,WITNESS& out) const noexcept {
  if(i>=wave_count_||slot_[i].witness.phase!=PHASE::RELEASED)return false;
  out=slot_[i].witness;return true;
 }
 // Explicit caller-owned archival handoff before reuse. Missing jobs retain tokens.
 bool archive(WITNESS (&out)[M::CAP],unsigned& count) noexcept {
  if(!wave_count_||gate_||cancel_)return false;
  for(unsigned i=0;i<wave_count_;++i){
   const auto& s=slot_[i];
   if(s.thread||s.work||(s.witness.phase!=PHASE::EMPTY&&s.witness.phase!=PHASE::RELEASED))return false;
  }
  for(unsigned i=0;i<M::CAP;++i){out[i]=slot_[i].witness;slot_[i]=SLOT{};}
  count=wave_count_;wave_count_=0;return true;
 }
 bool pages(U& out) const noexcept {return M::used(state_,out);}
 LONGLONG counter_frequency() const noexcept {return frequency_;}
 bool poisoned() const noexcept {return poisoned_;}
 unsigned fault_count() const noexcept {return fault_count_;}
 bool fault_overflow() const noexcept {return fault_overflow_;}
 bool read_fault(unsigned i,FAULT_RECORD& out) const noexcept {
  if(i>=fault_count_)return false;out=fault_[i];return true;
 }
};
constexpr U serial(unsigned n) noexcept {return n<=MAX_N?U(n)*(U(n)+1)/2:0;}
static_assert(MAX_N*sizeof(U)<=WORKSPACE);
} // GLONASS::BIOFIZZ::FLEC_R09::DISPATCH
