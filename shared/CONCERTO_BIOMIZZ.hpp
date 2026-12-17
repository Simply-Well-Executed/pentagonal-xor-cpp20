// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TORNRADAM.hpp"
#include "biomizz.hpp"
namespace GLONASS::CONCERTO::ACCOUNTING {
namespace A=TORNRADAM;
namespace B=::GLONASS::BIOMIZZ;
namespace R=B::R;
namespace H=A::H;
using STATUS=B::STATUS;
// Single currency/book/period/protocol per reconciliation; no FX conversion.
// Datum identifies a versioned balance contribution, not an event sequence.
// Independent manifest commits all original rows, including old revisions.
struct SCOPE {U protocol{},currency{},book{},period{};};
constexpr bool valid(SCOPE s) noexcept{return s.protocol&&s.currency&&s.book&&s.period;}
template<unsigned N>struct ROW {U datum{},source{},revision{},route{};B::Q<N> amount{};};
inline constexpr U SCHEMA=0x435442494f4d0001ULL;
template<unsigned N>constexpr STATUS project(SCOPE s,const ROW<N>& row,A::ROW& out) noexcept {
 if(!valid(s)||!row.datum||!row.source||!row.revision||!row.route||
 !R::accounting(row.amount))return STATUS::REJECTED;
 auto q=row.amount;
 if(R::normalize(q)!=R::STATE::EXACT)return STATUS::HOLD;
 H::Stream h;
 const U fields[]={SCHEMA,s.protocol,s.currency,s.book,s.period,row.datum,N,U(q.negative)};
 for(U x:fields){A::W::Byte w[8]{};A::W::B::put(w,x);if(!h.update(w,8))return STATUS::HOLD;}
 for(unsigned i=0;i<N;++i){
  A::W::Byte w[8]{};
  A::W::B::put(w,U(q.numerator.limb[i])|(U(q.denominator.limb[i])<<32));
  if(!h.update(w,8))return STATUS::HOLD;
 }
 H::Digest d{};if(!h.finish(d))return STATUS::HOLD;
 out={{A::DOMAIN::ACCOUNTING,s.protocol,s.book,row.datum},row.source,row.revision,row.route,d};
 return STATUS::EXACT;
}
template<unsigned N>struct REPORT {A::REPORT ranking{};B::Q<N> total{},pigma{};bool financial_present=false;};
// Recompute from original typed rows; do not accept preselected RADAM rows.
// REVIEW on conflicts publishes ranking only, with financial_present=false. Arithmetic discrepancy
// publishes exact signed PIGMA as REVIEW; never a fraud verdict.
template<unsigned N,unsigned C>constexpr STATUS reconcile(SCOPE scope,
 const ROW<N>(&rows)[C],U count,const H::Digest* anchor,
 const B::Q<N>& observed,REPORT<N>& out) noexcept {
 static_assert(C>=1&&C<=4096);
 if(!valid(scope)||count>C||!R::accounting(observed))return STATUS::REJECTED;
 if(!count)return STATUS::HOLD;
 A::ROW manifest[C]{};A::RANK ranks[C]{};
 for(U i=0;i<count;++i){const auto s=project(scope,rows[i],manifest[i]);if(s!=STATUS::EXACT)return s;}
 REPORT<N> result{};
 const auto s=A::reduxtun(manifest,count,anchor,ranks,result.ranking);
 if(s==A::STATUS::REJECTED)return STATUS::REJECTED;
 if(s!=A::STATUS::EXACT)return STATUS::HOLD;
 if(result.ranking.review){out=result;return STATUS::REVIEW;}
 for(U i=0;i<count;++i)if(A::radam(ranks[i].state))
  if(R::sum(result.total,rows[i].amount,result.total)!=R::STATE::EXACT)return STATUS::HOLD;
 if(R::difference(result.total,observed,result.pigma)!=R::STATE::EXACT)return STATUS::HOLD;
 result.financial_present=true;out=result;return R::zero(result.pigma.numerator)?STATUS::EXACT:STATUS::REVIEW;
}
inline constexpr bool FRAUD_VERDICT=false,DURABLE=false,RELEASE_HOLD=true;
}
