// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_ZRF_INTERPOLATION.hpp"
namespace GLONASS::UNICORN::SMURF {
namespace Z=ZRF_INTERPOLATION;
namespace H=HAODA;
namespace B=NERD_BENCH_NATIVE;
namespace G=OCTAPLEX_GUARDED;
using U=Z::U;
using TARGET=OCTAPLEX_NATIVE::TARGET;
struct RECEIPT {
 U record{},source{},frequency{},begin{},joined{},end{},charged{};
 B::INTERVAL lanes[4]{};G::REPORT guards[4]{};
 bool zed1{},zed2{},repeatable{};
};
constexpr bool targets(const TARGET (&t)[4]) noexcept {
 for(unsigned i=0;i<4;++i){
  if(!t[i].core||t[i].logical>=sizeof(KAFFINITY)*8)return false;
  for(unsigned j=0;j<i;++j)if(!Z::distinct(t[i],t[j]))return false;
 }
 return true;
}
// X1, BY1, X2, BY2 remain distinct arrays and independent executions.
// No shared output or majority vote can substitute for exact equivalence.
template<unsigned N> constexpr bool reconcile(const H::PAGE (&a)[N],const H::PAGE (&b)[N],
 const H::PAGE (&c)[N],const H::PAGE (&d)[N],unsigned count) noexcept {
 return &a!=&b&&&a!=&c&&&a!=&d&&&b!=&c&&&b!=&d&&&c!=&d&&
 Z::reconcile(a,b,count)&&Z::reconcile(c,d,count)&&Z::reconcile(a,c,count);
}
constexpr bool receipt_lane(const Z::WORK& w,U frequency,unsigned count) noexcept {
 return w.result==G::RESULT::OK&&w.guard.work&&w.guard.restored&&
 w.guard.placement.observed&&w.guard.placement.core==w.target.core&&
 w.guard.placement.group==w.target.group&&w.guard.placement.logical==w.target.logical&&
 w.interval.frequency==frequency&&w.interval.ticks&&
 w.interval.payload_bytes==U(count)*4096&&
 (w.optimized?w.interval.evaluations<=U(count)*1024:w.interval.evaluations==U(count)*1024);
}
// Four native workers, two logical ZRF pairs, one serial final reconciler.
// The eight-role topology is logical; this does not pin reconciliation
// to three additional CPUs. Caller owns immutable jobs and scratch arrays.
// External bytes include all other memory, worker stacks, OS resources and
// scratch not explicitly charged here. No process-wide enforcement claim.
template<unsigned N> bool run(const SHADERS::JOB (&jobs)[N],unsigned count,
 H::PAGE (&a)[N],H::PAGE (&b)[N],H::PAGE (&c)[N],H::PAGE (&d)[N],
 const TARGET (&t)[4],U record,U source,U external,RECEIPT& out) noexcept {
 static_assert(N>=1&&N<=64);
 if(!count||count>N||!record||!source||!targets(t)||
 &a==&b||&a==&c||&a==&d||&b==&c||&b==&d||&c==&d)return false;
 for(auto target:t)if(!OCTAPLEX_NATIVE::eligible(target))return false;
 constexpr U fixed=sizeof(jobs)+4*sizeof(a)+4*sizeof(Z::WORK)+sizeof(RECEIPT)+
 4*(sizeof(G::NATIVE)+sizeof(G::DISPATCH)+sizeof(G::REPORT)+sizeof(HANDLE));
 U charged{};
 if(!G::M::aggregate({fixed,0,0,external},charged))return false;
 LARGE_INTEGER f{};if(!QueryPerformanceFrequency(&f)||f.QuadPart<=0)return false;
 U freq=static_cast<U>(f.QuadPart),begin{},joined{},end{};
 H::PAGE* buffers[4]={a,b,c,d};
 Z::WORK work[4]{};HANDLE handles[4]{};unsigned started=0;
 for(unsigned i=0;i<4;++i){
  work[i].jobs=jobs;work[i].pages=buffers[i];work[i].count=count;
  work[i].optimized=(i%2)!=0;work[i].frequency=freq;work[i].target=t[i];
 }
 if(!B::tick(begin))return false;
 for(unsigned i=0;i<4;++i){
  handles[i]=CreateThread(nullptr,0,Z::worker,&work[i],0,nullptr);
  if(!handles[i])break;
  ++started;
 }
 bool ok=started==4;
 // Always join every started worker, even on partial launch or failed work.
 for(unsigned i=0;i<started;++i)if(!Z::join(handles[i]))ok=false;
 if(!ok||!B::tick(joined)||joined<begin)return false;
 for(const auto& w:work)if(!receipt_lane(w,freq,count))return false;
 if(!reconcile(a,b,c,d,count)||!B::tick(end)||end<joined||end<=begin)return false;
 RECEIPT r{};r.record=record;r.source=source;r.frequency=freq;
 r.begin=begin;r.joined=joined;r.end=end;r.charged=charged;
 for(unsigned i=0;i<4;++i){r.lanes[i]=work[i].interval;r.guards[i]=work[i].guard;}
 r.zed1=r.zed2=r.repeatable=true;out=r;return true;
}
constexpr bool regression() noexcept {
 TARGET t[4]={{1,0,0},{2,0,1},{3,0,2},{4,0,3}};
 if(!targets(t))return false;
 t[3].logical=2;if(targets(t))return false;
 t[3].logical=3;t[3].core=1;if(targets(t))return false;
 H::PAGE a[1]{},b[1]{},c[1]{},d[1]{};
 if(!reconcile(a,b,c,d,1)||reconcile(a,b,a,d,1)||
 reconcile(a,b,c,d,0)||reconcile(a,b,c,d,2))return false;
 c[0].word[511]=d[0].word[511]=7;
 if(reconcile(a,b,c,d,1))return false;
 c[0].word[511]=0;
 if(reconcile(a,b,c,d,1))return false;
 d[0].word[511]=0;
 b[0].word[0]=1;return !reconcile(a,b,c,d,1);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,MEASURED=false,
 PHYSICAL_CORE_VERIFIED=false,COMMON_MODE_INDEPENDENCE=false,
 ISOLATED_BENCHMARK=false,RELEASE_HOLD=true;
}
