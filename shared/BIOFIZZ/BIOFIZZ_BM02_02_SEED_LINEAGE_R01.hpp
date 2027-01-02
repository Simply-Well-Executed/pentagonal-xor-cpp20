/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_BM02_02_SOURCE_DESCENT_R01.hpp"
namespace SWE::BIOFIZZ::BM02_02_SEED_LINEAGE_R01 {
namespace D=BM02_02_SOURCE_DESCENT_R01;namespace R=D::R;
using W=D::W;using U=D::U;
inline constexpr W CELLS=16LL,EQUATIONS=41LL;
enum class Status:W { baseline_rejected,observed_rejected,metadata_changed,seed_mismatch,attributed_candidate };
struct Child {
 U structural_seeds{},isolated_seeds{};
 bool disturbed{};
};
struct Report {
 Status status{Status::baseline_rejected}; U seeds{},observed_failures{},masked{},joint_only{};
 W pivot{-1LL}; Child child[EQUATIONS]{};
};
namespace detail {
constexpr U bit(W n) noexcept {return 1ULL<<static_cast<U>(n);}
constexpr U cell(W i,W j) noexcept {return bit(4LL*i+j);}
constexpr U failures(const D::Report& r) noexcept {
 return r.seal_mask|(r.hermitian_mask<<4ULL)|(r.minor_mask<<20ULL)|
  (r.anchor_mask<<36ULL)|(r.trace_mismatch?bit(40LL):0ULL);
}
constexpr bool evaluated(D::Status s) noexcept {
 return s==D::Status::candidate_only||s==D::Status::discrepancy;
}
// Cell-level structural incidence; may overapproximate actual component sensitivity.
constexpr U support(W e,W p) noexcept {
 if(e<=1LL)return cell(0LL,0LL)|cell(1LL,1LL)|cell(2LL,2LL)|cell(3LL,3LL)|
  cell(0LL,2LL)|cell(1LL,3LL)|cell(2LL,0LL)|cell(3LL,1LL);
 if(e<=3LL)return cell(0LL,3LL)|cell(1LL,2LL);
 if(e<20LL){const W k=e-4LL,i=k/4LL,j=k%4LL;return cell(i,j)|cell(j,i);}
 if(e<36LL){const W k=e-20LL,i=k/4LL,j=k%4LL;return cell(p,p)|cell(i,j)|cell(i,p)|cell(p,j);}
 if(e<40LL)return cell(e-36LL,p);
 return cell(0LL,0LL)|cell(1LL,1LL)|cell(2LL,2LL)|cell(3LL,3LL);
}
}
// Declared seeds are relative to an externally bound clean baseline, not inferred real-world causes.
constexpr Report trace(const R::Input& source,const R::Witness& baseline,
 const R::Witness& observed,U declared) noexcept {
 Report out{};
 const auto b=D::descend(source,baseline);
 if(b.status!=D::Status::candidate_only)return out;
 out.pivot=b.pivot;
 const auto o=D::descend(source,observed);
 if(!detail::evaluated(o.status)){out.status=Status::observed_rejected;return out;}
 if(!R::same(baseline.source,observed.source)||!R::same(baseline.det_squared,observed.det_squared)||
 !R::same(baseline.xx,observed.xx)||!R::same(baseline.xy,observed.xy)||
 baseline.separable!=observed.separable){out.status=Status::metadata_changed;return out;}
 U changed=0ULL;
 for(W i=0LL;i<4LL;++i)for(W j=0LL;j<4LL;++j)
  if(!R::same(baseline.joint[i][j],observed.joint[i][j]))changed|=detail::cell(i,j);
 if(changed!=declared){out.status=Status::seed_mismatch;return out;}
 out.seeds=changed;out.observed_failures=detail::failures(o);
 for(W e=0LL;e<EQUATIONS;++e){
  auto& c=out.child[e];c.structural_seeds=detail::support(e,b.pivot)&changed;
  c.disturbed=(out.observed_failures&detail::bit(e))!=0ULL;
 }
 // Replay a separate scratch witness per declared cell, preserving both originals.
 for(W k=0LL;k<CELLS;++k){
  const U seed=detail::bit(k);if(!(changed&seed))continue;
  R::Witness scratch=baseline;
  scratch.joint[k/4LL][k%4LL]=observed.joint[k/4LL][k%4LL];
  const auto s=D::descend(source,scratch);
  if(!detail::evaluated(s.status)){out.status=Status::observed_rejected;return out;}
  const U f=detail::failures(s);
  for(W e=0LL;e<EQUATIONS;++e)if(f&detail::bit(e))out.child[e].isolated_seeds|=seed;
 }
 for(W e=0LL;e<EQUATIONS;++e){
  const auto& c=out.child[e];const U eb=detail::bit(e);
  if(!c.disturbed&&c.isolated_seeds)out.masked|=eb;
  if(c.disturbed&&!c.isolated_seeds)out.joint_only|=eb;
 }
 out.status=Status::attributed_candidate;return out;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
