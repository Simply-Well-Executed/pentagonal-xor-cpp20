/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_BM02_02_SEED_LINEAGE_R01.hpp"
namespace SWE::BIOFIZZ::BM02_02_DUPLO_R01 {
namespace L=BM02_02_SEED_LINEAGE_R01;namespace D=L::D;namespace R=L::R;
using W=L::W;using U=L::U;
enum class Status:W { invalid_pair,lineage_rejected,mirror_mismatch,candidate_only };
struct Route {
 W first{-1LL},second{-1LL};
 U clean{},first_only{},second_only{},both{};
};
struct Report {
 Status status{Status::invalid_pair};
 Route ab{},ba{};
 W interaction[L::EQUATIONS]{};
 U masked{},joint_only{},nonadditive{};
};
namespace detail {
constexpr U bit(W n) noexcept {return 1ULL<<static_cast<U>(n);}
constexpr bool valid(W k) noexcept {return k>=0LL&&k<L::CELLS;}
constexpr void copy_cell(R::Witness& dst,const R::Witness& src,W k) noexcept {
 dst.joint[k/4LL][k%4LL]=src.joint[k/4LL][k%4LL];
}
constexpr bool route(const R::Input& source,const R::Witness& base,
 const R::Witness& observed,W a,W b,Route& out,R::Witness& final) noexcept {
 R::Witness x=base,y=base;
 copy_cell(x,observed,a);copy_cell(y,observed,b);
 const auto fa=D::descend(source,x),fb=D::descend(source,y);
 if(!L::detail::evaluated(fa.status)||!L::detail::evaluated(fb.status))return false;
 copy_cell(x,observed,b);
 const auto f=D::descend(source,x);
 if(!L::detail::evaluated(f.status))return false;
 out={a,b,0ULL,L::detail::failures(fa),L::detail::failures(fb),L::detail::failures(f)};
 final=x;return true;
}
constexpr W flag(U mask,W e) noexcept {return (mask&bit(e))?1LL:0LL;}
}
// DUPLO mirrors the order of a pair, never its source coordinates or identity.
constexpr Report duplo(const R::Input& source,const R::Witness& base,
 const R::Witness& observed,W a,W b) noexcept {
 Report r{};
 if(!detail::valid(a)||!detail::valid(b)||a==b)return r;
 const U seeds=detail::bit(a)|detail::bit(b);
 const auto lineage=L::trace(source,base,observed,seeds);
 if(lineage.status!=L::Status::attributed_candidate){r.status=Status::lineage_rejected;return r;}
 R::Witness ab{},ba{};
 if(!detail::route(source,base,observed,a,b,r.ab,ab)||
    !detail::route(source,base,observed,b,a,r.ba,ba)||
    !R::same(ab,observed)||!R::same(ba,observed)||
    r.ab.both!=lineage.observed_failures||r.ba.both!=r.ab.both||
    r.ab.first_only!=r.ba.second_only||r.ab.second_only!=r.ba.first_only){
  r.status=Status::mirror_mismatch;return r;
 }
 for(W e=0LL;e<L::EQUATIONS;++e){
  const auto& c=lineage.child[e];const U eb=detail::bit(e);
  const W x=detail::flag(r.ab.first_only,e),y=detail::flag(r.ab.second_only,e);
  if(c.isolated_seeds!=((x?detail::bit(a):0ULL)|(y?detail::bit(b):0ULL))){
   r.status=Status::mirror_mismatch;return r;
  }
  // Binary failure-indicator contrast, not an algebraic residual.
  const W d=detail::flag(r.ab.both,e)-x-y+detail::flag(r.ab.clean,e);
  r.interaction[e]=d;if(d!=0LL)r.nonadditive|=eb;
 }
 r.masked=(r.ab.first_only|r.ab.second_only)&~r.ab.both;
 r.joint_only=r.ab.both&~(r.ab.first_only|r.ab.second_only);
 if(r.masked!=lineage.masked||r.joint_only!=lineage.joint_only){r.status=Status::mirror_mismatch;return r;}
 r.status=Status::candidate_only;return r;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
