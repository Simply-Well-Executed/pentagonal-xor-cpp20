// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RADIANT_SIGMOIDSTAR.hpp"
#include "GLONASS_EVIDENCE_QUALIFICATION.hpp"
#include "GLONASS_SIDECHANNEL.hpp"
namespace GLONASS::RADIANT::BOOLEANSTAR {
namespace E=::GLONASS::EVIDENCE_QUALIFICATION;
namespace D=E::D;
namespace N=E::N;
namespace F=E::F;
namespace SC=::GLONASS::SIDECHANNEL;
using U=E::U;
// Q namespaces are not interchangeable. No conversion from a signal
// component or a receipt register to the existing timing agreement.
using Q_TIMING=SC::Q;
struct Q_RF {CALCI::Exact amplitude{};};
struct Q_YIN {unsigned bits{};};
struct P_YANG {unsigned bits{};};
struct Binding {
 CROWN::Identity cycle{};
 F::ID frame{};
 U transaction{};
 U review_record{};
};
struct Report {
 Binding binding{};
 SIGMOIDSTAR::Report model{};
 D::REPORT evidence{};
 bool supplied_claims_eligible{};
};
constexpr bool valid(const Binding& b) noexcept {
 return CROWN::valid(b.cycle)&&F::valid(b.frame)&&
 b.cycle.source==b.frame.source&&b.transaction&&b.review_record;
}
// The external custodian must bind the review record and all gate claims
// to the exact immutable trace, progress and frame. Matching numeric IDs
// alone do not prove that binding. This is a diagnostic, never admission.
constexpr bool inspect(const Binding& b,const SOLIDSTAR::Trace& trace,
 SIGMOIDSTAR::Progress progress,const D::CLAIM (&claims)[5],Report& out) noexcept {
 if(!valid(b)||!CROWN::same(b.cycle,trace.id))return false;
 Report v{};
 if(SIGMOIDSTAR::derive(trace,progress,v.model)!=CALCI::State::EXACT||
 !D::reconcile(b.frame,b.transaction,claims,v.evidence))return false;
 v.binding=b;
 v.supplied_claims_eligible=D::eligible(v.evidence);
 out=v;return true;
}
// No cached-report admission function. A failed inspect leaves the output
// unchanged; its old contents must never be treated as current evidence.
constexpr P_YANG outcomes(const Report& r) noexcept {return {r.evidence.stars.YANG};}
constexpr Q_YIN receipts(const Report& r) noexcept {return {r.evidence.stars.YIN};}
inline constexpr bool NATIVE_QUALIFIED=false,AUTHENTICATED=false,
 TIMING_ESTABLISHED=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
static_assert(!N::CORE(N::YINYANG{}));
static_assert(sizeof(Report)<=4096);
}
