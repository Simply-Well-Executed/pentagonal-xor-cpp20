/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_R02.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace S=GLONASS::BIOFIZZ::SOLDAT_R02;namespace D=S::D;namespace R=S::R;namespace J=S::J;namespace B=S::B;
using V=S::Status;using O=S::Op;
constexpr bool folding(){
 S::Fold f{};
 if(!S::cycle({0,0,1},f)||!S::upright(S::S::XX_FOLD,f)||f.completed!=48||
 !S::S::same(f.station[1],{0,0,-1})||!S::S::same(f.station[48],{0,0,1}))return false;
 f.station[17]={0,1,0};if(S::audit_fold(f))return false;
 return S::cycle({0,0,-1},f)&&S::audit_fold(f)&&!S::upright(S::S::XX_FOLD,f)&&
 S::S::same(f.station[48],{0,0,-1});
}
constexpr bool typed(){
 S::Bridge<3> bridge({7,8,9,5});
 S::Request<3> r{};S::Value<3> out{};r.context={7,8,9,D::Kind::SCALAR,D::Policy::AUTO};r.op=O::ADD;
 if(R::make(false,~0ULL,1,r.lhs)!=R::STATE::EXACT||R::make(false,1,1,r.rhs)!=R::STATE::EXACT)return false;
 if(bridge.execute(r,out).decision!=V::PASS||out.number.numerator.limb[2]!=1)return false;
 ++r.context.ticket;r.context.kind=D::Kind::JEWLA;r.action=S::Action::JEWLA;
 r.first={10,7,3,{}};r.second={90,11,3,{}};
 if(R::make(false,1,6,r.first.value)!=R::STATE::EXACT||R::make(false,1,15,r.second.value)!=R::STATE::EXACT)return false;
 if(bridge.execute(r,out).decision!=V::PASS||!J::equal(out.number,false,7,30))return false;
 ++r.context.ticket;r.first.record=11;r.context.policy=D::Policy::INDUCE_JIE;
 r.observation.mode=S::P::Mode::SIMULATED;r.observation.present=1;
 if(bridge.execute(r,out).decision!=V::HOLD||!J::equal(out.number,false,7,30))return false;
 ++r.context.ticket;r.first.record=12;r.action=S::Action::LONGA;r.context.kind=D::Kind::LONGA;
 r.observation={};r.accumulator.unit=3;r.clock.budget={B::UNIT::LOGICAL_TING,1,0,1,0};
 if(bridge.execute(r,out).decision!=V::PASS||out.longa.count!=1||out.clock.time.femtoseconds!=10)return false;
 ++r.context.ticket;r.first.record=13;r.first.unit=4;
 if(bridge.execute(r,out).decision!=V::REJECTED||out.longa.count!=1)return false;
 S::S::Summary s{};
 if(!bridge.audit(s)||s.attempts!=5||s.crocodile!=1||s.aligator!=3||s.unrouted!=1||
 s.passed!=3||s.held!=1||s.rejected!=1)return false;
 S::Span<3> e{};if(!bridge.read(2,e)||!e.crown||e.wide||!S::audit_span(e))return false;
 e.matched=true;return !S::audit_span(e);
}
static_assert(folding());
int main(){return folding()&&typed()?0:1;}
