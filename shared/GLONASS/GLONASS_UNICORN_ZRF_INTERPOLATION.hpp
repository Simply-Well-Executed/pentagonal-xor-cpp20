// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_NERD_BENCH_PAIRED.hpp"
namespace GLONASS::UNICORN::ZRF_INTERPOLATION {
namespace B=NERD_BENCH_NATIVE;
namespace G=OCTAPLEX_GUARDED;
namespace H=HAODA;
using U=B::U;
// Supplement 56-B: concurrent validation, never isolated benchmark evidence.
struct RECEIPT {
 U record{},source{},frequency{},begin{},end{},join_tick{},compare_end{};
 B::INTERVAL x{},by{};G::REPORT x_guard{},by_guard{};bool zed{};
};
constexpr bool distinct(OCTAPLEX_NATIVE::TARGET a,OCTAPLEX_NATIVE::TARGET b) noexcept {
 return a.core&&b.core&&a.core!=b.core&&
 (a.group!=b.group||a.logical!=b.logical)&&
 a.logical<sizeof(KAFFINITY)*8&&b.logical<sizeof(KAFFINITY)*8;
}
template<unsigned N> constexpr bool reconcile(const H::PAGE (&x)[N],const H::PAGE (&y)[N],unsigned count) noexcept {
 if(!count||count>N||&x==&y)return false;
 for(unsigned i=0;i<count;++i)if(!H::equal(x[i],y[i]))return false;
 return true;
}
struct WORK {
 const SHADERS::JOB* jobs{};H::PAGE* pages{};unsigned count{};
 bool optimized{};U frequency{},external{};
 OCTAPLEX_NATIVE::TARGET target{};
 B::INTERVAL interval{};G::REPORT guard{};
 G::RESULT result{G::RESULT::REJECTED};
};
inline DWORD WINAPI worker(void* arg) noexcept {
 auto& w=*static_cast<WORK*>(arg);
 G::NATIVE backend;G::DISPATCH dispatch;
 auto task=[&]() noexcept {
  U begin{},end{},evaluations=0;
  if(!B::tick(begin))return false;
  for(unsigned i=0;i<w.count;++i){
   const auto& j=w.jobs[i];const auto& s=j.balloon;TILE tile{};
   if(w.optimized){SHADERS::WITNESS v{};
    if(!SHADERS::render(s,j.x,j.z,tile,v))return false;
    evaluations+=v.evaluated;
   }else{
    ::GLONASS::UNICORN::RECEIPT v{};
    if(!raster(s.shape,j.x,j.z,s.ink,s.background,s.revision,tile,v))return false;
    evaluations+=1024;
   }
   SHADERS::pack(tile,w.pages[i]);
  }
  return B::tick(end)&&B::interval(begin,end,w.frequency,w.count,evaluations,w.interval);
 };
 w.result=dispatch.run(backend,w.target,w.external,task,w.guard);
 return w.result==G::RESULT::OK?0:1;
}
// Fail-stop on an unjoinable worker: never return while stack-backed context
// might still be in use. Same lifetime policy as existing OCTAPLEX dispatcher.
inline bool join(HANDLE h) noexcept {
 if(WaitForSingleObject(h,INFINITE)!=WAIT_OBJECT_0){
  TerminateProcess(GetCurrentProcess(),31);for(;;)Sleep(INFINITE);
 }
 DWORD code=1;bool ok=GetExitCodeThread(h,&code)&&code==0;
 return CloseHandle(h)&&ok;
}
// Caller owns immutable jobs and separate scratch arrays, serializes calls,
// and independently verifies physical topology. No guarantee of overlap.
// External accounting includes both worker stacks, OS costs and other owners.
template<unsigned N> bool run(const SHADERS::JOB (&jobs)[N],unsigned count,
 H::PAGE (&x)[N],H::PAGE (&by)[N],OCTAPLEX_NATIVE::TARGET a,
 OCTAPLEX_NATIVE::TARGET b,U record,U source,U external,RECEIPT& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!count||count>N||!record||!source||&x==&by||!distinct(a,b)||
 !OCTAPLEX_NATIVE::eligible(a)||!OCTAPLEX_NATIVE::eligible(b))return false;
 constexpr U fixed=sizeof(jobs)+sizeof(x)+sizeof(by)+2*sizeof(WORK)+sizeof(RECEIPT)+
 2*(sizeof(G::NATIVE)+sizeof(G::DISPATCH)+sizeof(G::REPORT));
 U total{};
 if(!G::M::aggregate({fixed,0,0,external},total))return false;
 LARGE_INTEGER f{};if(!QueryPerformanceFrequency(&f)||f.QuadPart<=0)return false;
 U freq=static_cast<U>(f.QuadPart),begin{},joined{},end{};
 WORK wx{jobs,x,count,false,freq,0,a},wy{jobs,by,count,true,freq,0,b};
 if(!B::tick(begin))return false;
 HANDLE hx=CreateThread(nullptr,0,worker,&wx,0,nullptr);
 if(!hx)return false;
 HANDLE hy=CreateThread(nullptr,0,worker,&wy,0,nullptr);
 bool okx=join(hx),oky=false;if(hy)oky=join(hy);
 if(!okx||!oky||!B::tick(joined)||joined<begin||
 wx.result!=G::RESULT::OK||wy.result!=G::RESULT::OK||
 !reconcile(x,by,count)||!B::tick(end)||end<joined||end<=begin)return false;
 out={record,source,freq,begin,end,joined,end,wx.interval,wy.interval,wx.guard,wy.guard,true};
 return true;
}
constexpr bool regression() noexcept {
 if(!distinct({1,0,0},{2,0,1})||distinct({1,0,0},{2,0,0})||
 distinct({1,0,0},{1,0,1}))return false;
 H::PAGE a[1]{},b[1]{};
 if(!reconcile(a,b,1)||reconcile(a,a,1)||reconcile(a,b,0)||reconcile(a,b,2))return false;
 b[0].word[511]=1;return !reconcile(a,b,1);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,
 ISOLATED_BENCHMARK=false,RELEASE_HOLD=true;
}
