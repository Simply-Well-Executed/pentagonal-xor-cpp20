/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_ADAPTIVE_VALIDATION_HPP
#define SWE_OCEANSTREAM_ADAPTIVE_VALIDATION_HPP
#include "OCEANSTREAM_AIRGAP.hpp"
#include "OCEANSTREAM_CHIP_RATIO.hpp"
#include "OCEANSTREAM_PERT_WIDE_VALIDATION.hpp"
#include "OCEANSTREAM_WIDE_RATIO_VALIDATION.hpp"
namespace OCEANSTREAM::ADAPTIVE_VALIDATION {
namespace H=ACCESSABLE_ADAPTIVE_GLONASS;
namespace A=ADAPTIVE_GLONASS;namespace P=PHOTON_ROUTING;namespace R=GOLGEYE_RESERVATION;
using U64=unsigned long long;
constexpr auto graph() noexcept{return MOSS::TOPOLOGY::GRAPH<7,6>{{1,2,3,4,5,6,7},{{0,3,1},{1,3,2},{2,4,3},{3,5,4},{4,5,5},{5,6,6}},6,true};}
constexpr bool arithmetic() noexcept{
 GLONASS::ESTIMATE e[7]{{1,32,1,1,true},{2,26,1,2,true},{3,44,1,3,true},{4,56,1,4,true},{5,50,1,5,true},{6,37,1,6,true},{7,31,1,7,true}};
 auto a=A::OBSERVE(graph(),e,1,1,2,true);
 if(a.comparison!=A::STATE::EXACT||a.chip_budget!=1||!A::W::same(a.wide.finish,A::R::LIFT(162)))return false;
 e[4].duration=256;a=A::OBSERVE(graph(),e,1,1,2,true);
 if(a.comparison!=A::STATE::EXACT||a.chip_budget!=2||!A::W::same(a.wide.finish,A::R::LIFT(368)))return false;
 const auto narrow=A::OBSERVE(graph(),e,1,1,1,true);
 if(narrow.narrow.state!=A::STATE::ARITHMETIC_HOLD||narrow.wide.state!=A::STATE::EXACT||narrow.comparison!=A::STATE::HOLD)return false;
 e[4].duration=50;a=A::OBSERVE(graph(),e,1,1,2,true);
 return a.chip_budget==1&&a.comparison==A::STATE::EXACT;
}
constexpr bool reservation() noexcept{
 auto p=R::INITIAL<4>({2,1,2});const R::REQUEST a{1,3,10,1,1,1,1,{1,0,1}};
 if(R::RESERVE(p,a)!=R::RESULT::ACCEPTED||p.available.chips!=1)return false;
 if(R::RESERVE(p,a)!=R::RESULT::CONFLICT||p.used!=1)return false;
 const R::REQUEST b{2,4,11,1,1,2,p.generation,{0,1,1}};
 if(R::RESERVE(p,b)!=R::RESULT::ACCEPTED||p.available.bus)return false;
 R::EVIDENCE w{1,3,10,1,1,5,R::PHASE::ACTIVE,false};
 if(R::TRANSITION(p,w,p.generation)!=R::RESULT::HOLD)return false;
 w.externally_verified=true;if(R::TRANSITION(p,w,p.generation)!=R::RESULT::ACCEPTED)return false;
 w.next=R::PHASE::RELEASED;w.receipt=6;if(R::TRANSITION(p,w,p.generation)!=R::RESULT::ACCEPTED)return false;
 if(R::TRANSITION(p,w,p.generation)!=R::RESULT::CONFLICT||p.available.chips!=2)return false;
 const R::EVIDENCE cancel{2,4,11,1,1,7,R::PHASE::CANCELLED,true};
 return R::TRANSITION(p,cancel,p.generation)==R::RESULT::ACCEPTED&&R::INTEGRITY(p)&&p.available.bus==2&&p.available.jewels==1;
}
constexpr bool routing() noexcept{
 auto p=R::INITIAL<8>({8,1,2});
 A::ESTIMATE<A::R::WORD> e[7]{};P::WORK work[7]{};
 constexpr U64 ticks[7]{32,26,44,56,50,37,31};
 for(unsigned i=0;i<7;++i){e[i]={i+1,1,i+1,A::R::LIFT(ticks[i]),true};work[i]={i+1,100+i,1,i+1,0,1,1,P::LANE::CHIPS};}
 const auto plan=P::PLAN(graph(),e,work,p,1,0,1,1,1,1,8);
 if(plan.state!=P::STATE::PLANNED||plan.count!=7||plan.segments[0].identity!=3||!plan.segments[0].dependency_ready)return false;
 if(P::RESERVE_FIRST(plan,p,1)!=R::RESULT::ACCEPTED||P::RESERVE_FIRST(plan,p,2)!=R::RESULT::CONFLICT)return false;
 const auto next=P::PLAN(graph(),e,work,p,2,1,1,1,2,1,8);
 if(next.state!=P::STATE::PLANNED)return false;
 for(const auto& s:next.segments)if(s.identity==5&&s.dependency_ready)return false;
 if(H::HEAD(plan,p,1,H::SIGNAL_REVIEW{},1,true).state==H::STATE::REVIEWABLE)return false;
 H::SIGNAL_REVIEW signal{102,1,3,9,3,true};
 const auto head=H::HEAD(plan,p,1,signal,10,true);
 if(head.state!=H::STATE::REVIEWABLE||head.signal.cell_record!=9||head.event_record!=10||!head.attestation_requested)return false;
 auto wrong=signal;wrong.workload=999;
 if(H::HEAD(plan,p,1,wrong,10,true).state!=H::STATE::CONFLICT)return false;
 wrong=signal;wrong.reviewable=false;
 if(H::HEAD(plan,p,1,wrong,10,true).state!=H::STATE::HOLD)return false;
 wrong=signal;wrong.signal_record=4;
 if(H::HEAD(plan,p,1,wrong,10,true).state==H::STATE::REVIEWABLE)return false;
 if(H::TAIL_PREVIEW(head,graph(),e,work,p,2,1,2,1,8).state==P::STATE::PLANNED)return false;
 R::EVIDENCE admit{1,3,102,1,1,11,R::PHASE::ACTIVE,true};
 if(R::TRANSITION(p,admit,p.generation)!=R::RESULT::ACCEPTED)return false;
 admit.next=R::PHASE::RELEASED;admit.receipt=12;
 if(R::TRANSITION(p,admit,p.generation)!=R::RESULT::ACCEPTED)return false;
 work[2].completion_receipt=12;
 const auto tail=H::TAIL_PREVIEW(head,graph(),e,work,p,2,1,2,1,8);
 if(tail.state!=P::STATE::PLANNED||tail.predecessor!=1||tail.resource_receipt!=2)return false;
 return H::TAIL_PREVIEW(head,graph(),e,work,p,2,1,1,1,8).state!=P::STATE::PLANNED;
}
static_assert(arithmetic());static_assert(reservation());static_assert(routing());
}
#endif
