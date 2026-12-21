// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_ECOPTIC_MAGISCALE.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native MSVC Windows required
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace GLONASS::UNICORN::OCTAPLEX_NATIVE {
using U=ECOPTIC::U;
struct TARGET {U core{};WORD group{};BYTE logical{};};
struct RECEIPT {U core{};WORD group{};BYTE logical{};bool observed{};};
// Host must establish physical-core identity and process eligibility;
// processor group/number alone identifies a logical processor.
inline bool eligible(TARGET t) noexcept {
 return t.core&&t.group<GetActiveProcessorGroupCount()&&
 t.logical<sizeof(KAFFINITY)*8&&t.logical<GetActiveProcessorCount(t.group);
}
// Scoped affinity applies only to the calling thread. Never changes priority,
// disables OS scheduling, or asserts hardware assistance from CPU identity.
class PIN {
 GROUP_AFFINITY previous_{};
 DWORD thread_{};
 bool active_{};
public:
 PIN() noexcept=default;
 PIN(const PIN&)=delete;PIN& operator=(const PIN&)=delete;
 ~PIN() noexcept {if(active_)restore();}
 bool enter(TARGET t,RECEIPT& out) noexcept {
  if(active_||!eligible(t))return false;
  GROUP_AFFINITY desired{};desired.Group=t.group;desired.Mask=KAFFINITY{1}<<t.logical;
  GROUP_AFFINITY old{};
  if(!SetThreadGroupAffinity(GetCurrentThread(),&desired,&old))return false;
  previous_=old;thread_=GetCurrentThreadId();active_=true;
  GROUP_AFFINITY actual{};PROCESSOR_NUMBER cpu{};
  GetCurrentProcessorNumberEx(&cpu);
  if(!GetThreadGroupAffinity(GetCurrentThread(),&actual)||actual.Group!=t.group||
     actual.Mask!=desired.Mask||cpu.Group!=t.group||cpu.Number!=t.logical){
   restore();return false;
  }
  out={t.core,t.group,t.logical,true};return true;
 }
 bool restore() noexcept {
  if(!active_||GetCurrentThreadId()!=thread_)return false;
  if(!SetThreadGroupAffinity(GetCurrentThread(),&previous_,nullptr))return false;
  active_=false;return true;
 }
 bool active() const noexcept{return active_;}
};
// Deterministic mapping admission before native execution. Distinct logical
// processors are necessary but not sufficient to establish distinct cores.
template<unsigned N> constexpr bool mapping(const ECOPTIC::GROUP& g,const TARGET (&t)[N],
 unsigned n) noexcept {
 if(!g.main||g.draws>7||!n||n>N||
    (g.integrated_guard&&g.guard)||(g.pancake&&(g.draws||g.guard||g.integrated_guard))||
    (g.guard&&g.draws>6))return false;
 if(!g.pancake&&!g.integrated_guard&&!g.guard)return false;
 U ids[8]{};unsigned k=0;ids[k++]=g.main;
 for(unsigned i=0;i<g.draws;++i)ids[k++]=g.draw[i];
 if(g.guard)ids[k++]=g.guard;
 for(unsigned i=0;i<k;++i){
  if(!ids[i])return false;
  for(unsigned j=0;j<i;++j)if(ids[i]==ids[j])return false;
  unsigned hits=0;
  for(unsigned j=0;j<n;++j)if(t[j].core==ids[i])++hits;
  if(hits!=1)return false;
 }
 for(unsigned i=0;i<n;++i){
  if(!t[i].core||t[i].logical>=sizeof(KAFFINITY)*8)return false;
  for(unsigned j=0;j<i;++j)if(t[i].core==t[j].core||
    (t[i].group==t[j].group&&t[i].logical==t[j].logical))return false;
 }
 return true;
}
constexpr bool regression() noexcept {
 ECOPTIC::GROUP g{};g.main=1;g.integrated_guard=true;g.draws=2;g.draw[0]=2;g.draw[1]=3;
 TARGET t[3]{{1,0,0},{2,0,1},{3,1,0}};
 if(!mapping(g,t,3))return false;
 t[2].group=0;if(mapping(g,t,3))return false;
 t[2].group=1;g.integrated_guard=false;
 return !mapping(g,t,3);
}
static_assert(regression());
// Explicit host opt-in. Restoration must be checked before declaring pass.
inline bool probe_current_thread(U core,RECEIPT& out) noexcept {
 PROCESSOR_NUMBER cpu{};GetCurrentProcessorNumberEx(&cpu);
 PIN pin;RECEIPT r{};
 if(!pin.enter({core,cpu.Group,cpu.Number},r))return false;
 if(!pin.restore())return false;
 out=r;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,THREAD_DISPATCH_VERIFIED=false,RELEASE_HOLD=true;
}
