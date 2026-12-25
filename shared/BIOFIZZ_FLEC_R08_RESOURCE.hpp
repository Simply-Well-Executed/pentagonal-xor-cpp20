/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R08_DISPATCH.hpp"
#include <psapi.h>
// Separate P3 sampled process counters; no claim of continuous/aggregate OS enforcement.
namespace GLONASS::BIOFIZZ::FLEC_R08::RESOURCE {
namespace D=DISPATCH;namespace M=D::M;using M::U;
struct SAMPLE {U reserved_pages{},working_set{},peak_working_set{},private_commit{},peak_pagefile{};LONGLONG counter{};};
inline bool sample(const D::OWNER& owner,SAMPLE& out) noexcept {
 PROCESS_MEMORY_COUNTERS_EX m{};m.cb=static_cast<DWORD>(sizeof(m));LARGE_INTEGER q{};SAMPLE t{};
 if(!owner.pages(t.reserved_pages)||!K32GetProcessMemoryInfo(GetCurrentProcess(),
  reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&m),static_cast<DWORD>(sizeof(m)))||!QueryPerformanceCounter(&q))return false;
 t.working_set=static_cast<U>(m.WorkingSetSize);t.peak_working_set=static_cast<U>(m.PeakWorkingSetSize);
 t.private_commit=static_cast<U>(m.PrivateUsage);t.peak_pagefile=static_cast<U>(m.PeakPagefileUsage);t.counter=q.QuadPart;
 out=t;return true;
}
constexpr bool within_sample(const SAMPLE& s) noexcept {
 return s.reserved_pages&&s.reserved_pages<=M::MAX_PAGES&&s.private_commit<=s.reserved_pages*M::PAGE&&
 s.working_set<=s.reserved_pages*M::PAGE&&s.peak_working_set<=M::CEILING&&s.peak_pagefile<=M::CEILING;
}
struct OVERLAP {unsigned comparable_pairs{},positive_pairs{};};
constexpr bool overlap(const D::WITNESS* w,unsigned n,OVERLAP& out) noexcept {
 if(!w||!n||n>M::CAP)return false;
 OVERLAP t{};
 for(unsigned i=0;i<n;++i){
  if(!w[i].token.job||!w[i].token.generation)return false;
  for(unsigned j=0;j<i;++j)if(w[i].token.job==w[j].token.job||w[i].token.generation==w[j].token.generation)return false;
  if(!w[i].result)continue;
  if(w[i].phase!=D::PHASE::RELEASED||w[i].exit_code||w[i].end<w[i].begin)return false;
  for(unsigned j=0;j<i;++j)if(w[j].result){
   ++t.comparable_pairs;
   const LONGLONG lo=w[i].begin>w[j].begin?w[i].begin:w[j].begin;
   const LONGLONG hi=w[i].end<w[j].end?w[i].end:w[j].end;
   if(hi>lo)++t.positive_pairs;
  }
 }
 out=t;return true;
}
} // GLONASS::BIOFIZZ::FLEC_R08::RESOURCE
