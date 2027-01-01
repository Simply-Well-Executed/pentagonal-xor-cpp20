/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_SDC04_PERSISTENCE_TRACE_R01.hpp"
namespace SWE::BIOFIZZ::SDC04_PERSISTENCE_QUALIFICATION_R01 {
namespace R=SDC04_PERSISTENCE_TRACE_R01;
using R::U;using R::I;using R::B;
static_assert(static_cast<B>(256ULL)==0ULL);
inline constexpr U MAX_PAGES=R::MAX_DATA+1ULL,MAX_READS=2ULL*MAX_PAGES;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr bool RETRY_ENABLED=false,IO_ENABLED=false,ACK_ENABLED=false;
struct ReadWitness {U event_index{},offset{};R::Page bytes{};};
struct Evidence {
 R::Plan plan{};U expected_used{},read_used{};
 R::Page expected[MAX_PAGES]{};
 ReadWitness reads[MAX_READS]{};
};
enum class Status:U {trace_hold,contradictory_observation,evidence_binding,
 evidence_count,evidence_mismatch,candidate_only};
struct Report {
 R::Report trace{};Status status{Status::trace_hold};
 U issue{},difference{R::PAGE},write_bytes{},read_bytes{};
 // Policy obligations only, never an actual supervisor lease or recovery action.
 bool retain_evidence{true},retain_lease_for_review{true};
};
constexpr bool same_plan(const R::Plan& a,const R::Plan& b) noexcept {
 return a.file==b.file&&a.generation==b.generation&&a.lease==b.lease&&
        a.first==b.first&&a.data_pages==b.data_pages;
}
constexpr bool contradiction(const R::Event& a) noexcept {
 // Request metadata alone may exist before dispatch; completion metadata may not.
 return a.outcome==R::Outcome::not_dispatched&&
 (a.count_present||a.error_present||a.difference_present||
  a.count!=0ULL||a.error!=0ULL||a.difference!=0ULL);
}
// Read-only qualification overlay: preserve the original R01 verdict and evidence.
// No claim of a byte witness's external truth, authentication, quiescence or durability.
constexpr Report qualify(const R::Plan& p,const R::Trace& t,const Evidence& e) noexcept {
 Report r{};r.trace=R::review(p,t);r.issue=r.trace.first_issue;
 if(t.used>R::MAX_EVENTS)return r;
 for(U i=0ULL;i<t.used;++i)if(contradiction(t.item[i])){
  r.status=Status::contradictory_observation;r.issue=i;return r;
 }
 if(r.trace.status!=R::Status::candidate_only)return r;
 r.issue=t.used;
 if(!same_plan(p,e.plan)){r.status=Status::evidence_binding;return r;}
 const U pages=static_cast<U>(p.data_pages)+1ULL;
 if(e.expected_used!=pages||e.read_used!=2ULL*pages){
  r.status=Status::evidence_count;return r;
 }
 R::Extent span{};
 if(!R::plan_extent(p,span))return r;
 U k=0ULL;
 for(U i=0ULL;i<t.used;++i){
  const auto& a=t.item[i];
  if(!a.difference_present)continue;
  if(k>=e.read_used||a.offset<0LL){
   r.status=Status::evidence_binding;r.issue=i;return r;
  }
  const U off=static_cast<U>(a.offset);
  if(off<span.offset||off>=span.end||(off-span.offset)%R::PAGE!=0ULL||
     e.reads[k].event_index!=i||e.reads[k].offset!=off){
   r.status=Status::evidence_binding;r.issue=i;return r;
  }
  const U j=(off-span.offset)/R::PAGE;
  if(j>=pages){r.status=Status::evidence_binding;r.issue=i;return r;}
  const U d=R::first_difference(e.expected[j],e.reads[k].bytes);
  if(d!=R::PAGE){r.status=Status::evidence_mismatch;r.issue=i;r.difference=d;return r;}
  ++k;
 }
 if(k!=e.read_used){r.status=Status::evidence_count;return r;}
 r.write_bytes=pages*R::PAGE;r.read_bytes=2ULL*r.write_bytes;
 r.status=Status::candidate_only;
 return r;
}
}
