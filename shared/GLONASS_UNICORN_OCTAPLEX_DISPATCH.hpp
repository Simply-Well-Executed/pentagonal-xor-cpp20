// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_OCTAPLEX_NATIVE.hpp"
#include "GLONASS_UNICORN_SHADERS.hpp"
namespace GLONASS::UNICORN::OCTAPLEX_DISPATCH {
namespace O=OCTAPLEX_NATIVE;namespace H=HAODA;
struct RANGE {unsigned first{},count{};};
constexpr bool partition(unsigned jobs,unsigned lanes,unsigned lane,RANGE& out) noexcept {
 if(!jobs||jobs>64||!lanes||lanes>7||lane>=lanes||lanes>jobs)return false;
 unsigned q=jobs/lanes,r=jobs%lanes;
 out={lane*q+(lane<r?lane:r),q+(lane<r?1U:0U)};return true;
}
struct WORK {
 O::TARGET target{};RANGE range{};
 const SHADERS::JOB* jobs{};H::PAGE* pages{};
 O::RECEIPT affinity{};bool completed{},restored{};
};
inline DWORD WINAPI draw_worker(void* arg) noexcept {
 auto& w=*static_cast<WORK*>(arg);
 O::PIN pin;
 if(!pin.enter(w.target,w.affinity)){
  w.restored=!pin.active()||pin.restore();return 1;
 }
 bool ok=true;
 for(unsigned j=0;j<w.range.count;++j){
  unsigned i=w.range.first+j;TILE t{};SHADERS::WITNESS receipt{};
  const auto& job=w.jobs[i];
  if(!SHADERS::render(job.balloon,job.x,job.z,t,receipt)){ok=false;break;}
  SHADERS::pack(t,w.pages[i]);
 }
 w.restored=pin.restore();w.completed=ok&&w.restored;
 return w.completed?0:2;
}
// The host supplies a physical-core mapping and independently admitted
// guard capacity. Dedicated guard operation itself is not implemented.
// Worker stacks and staging arrays require separate aggregate admission.
// Caller owns jobs and output; workers never access output directly.
template<unsigned N,unsigned K> bool dispatch(const ECOPTIC::GROUP& g,
 const O::TARGET (&targets)[K],unsigned target_count,
 const SHADERS::JOB (&jobs)[N],unsigned count,H::PAGE (&out)[N]) noexcept {
 static_assert(N>=1&&N<=64);
 if(!count||count>N||!O::mapping(g,targets,target_count))return false;
 // Do not silently treat a dedicated guard core as an active guard.
 if(g.guard||(!g.pancake&&!g.integrated_guard))return false;
 H::PAGE staged[N]{};
 if(g.pancake){
  for(unsigned i=0;i<count;++i){TILE t{};SHADERS::WITNESS w{};
   if(!SHADERS::render(jobs[i].balloon,jobs[i].x,jobs[i].z,t,w))return false;
   SHADERS::pack(t,staged[i]);
  }
 }else{
  if(!g.draws)return false;
  // Conductor must already be pinned by caller; observe rather than
  // alter caller affinity. Host still owns physical topology evidence.
  O::TARGET main{};for(unsigned j=0;j<target_count;++j)if(targets[j].core==g.main)main=targets[j];
  if(!O::eligible(main))return false;
  GROUP_AFFINITY affinity{};PROCESSOR_NUMBER cpu{};
  GetCurrentProcessorNumberEx(&cpu);
  if(!GetThreadGroupAffinity(GetCurrentThread(),&affinity)||affinity.Group!=main.group||
     affinity.Mask!=(KAFFINITY{1}<<main.logical)||cpu.Group!=main.group||cpu.Number!=main.logical)return false;
  unsigned lanes=g.draws<count?g.draws:count;
  WORK work[7]{};HANDLE threads[7]{};unsigned started=0;bool ok=true;
  for(unsigned i=0;i<lanes;++i){
   auto& w=work[i];w.jobs=jobs;w.pages=staged;
   for(unsigned j=0;j<target_count;++j)if(targets[j].core==g.draw[i])w.target=targets[j];
   if(!O::eligible(w.target)||!partition(count,lanes,i,w.range)){ok=false;break;}
   threads[i]=CreateThread(nullptr,0,draw_worker,&w,0,nullptr);
   if(!threads[i]){ok=false;break;}++started;
  }
  // All started threads must terminate before their stack-backed contexts
  // are destroyed, even after partial launch failure. A failed wait is
  // fatal to safe lifetime; fail-stop rather than return dangling pointers.
  for(unsigned i=0;i<started;++i){
   if(WaitForSingleObject(threads[i],INFINITE)!=WAIT_OBJECT_0){
    TerminateProcess(GetCurrentProcess(),31);
    for(;;)Sleep(INFINITE);
   }
   DWORD code=0;
   if(!GetExitCodeThread(threads[i],&code)||code||!work[i].completed||!work[i].restored)ok=false;
   if(!CloseHandle(threads[i]))ok=false;
  }
  if(!ok||started!=lanes)return false;
 }
 for(unsigned i=0;i<count;++i){
  const auto& j=jobs[i];const auto& b=j.balloon;
  TILE t{};RECEIPT r{};H::PAGE expected{};
  if(!raster(b.shape,j.x,j.z,b.ink,b.background,b.revision,t,r))return false;
  SHADERS::pack(t,expected);if(!H::equal(expected,staged[i]))return false;
 }
 for(unsigned i=0;i<count;++i)out[i]=staged[i];
 return true;
}
constexpr bool regression() noexcept {
 for(unsigned n=1;n<=64;++n)for(unsigned k=1;k<=7&&k<=n;++k){
  unsigned next=0;
  for(unsigned i=0;i<k;++i){RANGE r{};if(!partition(n,k,i,r)||r.first!=next||!r.count)return false;next+=r.count;}
  if(next!=n)return false;
 }
 RANGE r{};return !partition(1,2,0,r)&&!partition(8,7,7,r);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
