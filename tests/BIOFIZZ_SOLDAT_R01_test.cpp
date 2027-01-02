/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_R01.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace S=GLONASS::BIOFIZZ::SOLDAT_R01;namespace D=S::D;using V=S::Status;using O=S::Op;
constexpr bool fixture(){
 S::Normal p{},q{};if(!S::zcline({0,0,-1},p)||!S::same(p,{0,0,1})||
 !S::zcline(p,q)||!S::same(q,{0,0,-1})||S::zcline({2,0,0},q))return false;
 auto bad=S::XX_FOLD;bad.mutualjointed=false;
 S::Bridge closed({7,8,9,5},bad),bridge({7,8,9,5});
 D::Context c{7,8,9,D::Kind::SCALAR,S::S::AUTO};S::Ratio out{77,1};S::P::Observation o{};
 if(closed.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=V::REJECTED||closed.size())return false;
 if(bridge.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=V::PASS||!S::A::same(out,{7,30}))return false;
 ++c.ticket;c.policy=S::S::INDUCE_SWITCHBLADE;
 if(bridge.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=V::PASS||!S::A::same(out,{7,30}))return false;
 ++c.ticket;o.mode=S::P::Mode::SIMULATED;o.present=1;
 if(bridge.execute(c,O::ADD,{1,6},{1,15},o,out).decision!=V::HOLD||!S::A::same(out,{7,30}))return false;
 if(bridge.execute(c,O::ADD,{1,6},{1,15},o,out).admission!=S::A::Admission::SCOPE_REJECTED)return false;
 ++c.ticket;o={};
 if(bridge.execute(c,O::DIV,{1,1},{0,1},o,out).decision!=V::REJECTED||!S::A::same(out,{7,30}))return false;
 ++c.ticket;c.policy=S::S::AUTO;
 if(bridge.execute(c,O::ADD,{S::T::limit,1},{1,1},o,out).decision!=V::HOLD)return false;
 S::Summary s{};if(!bridge.audit(s)||s.attempts!=5||s.crocodile!=1||s.aligator!=3||s.unrouted!=1||
 s.passed!=2||s.held!=2||s.rejected!=1||s.discrepancies||bridge.budget().available)return false;
 S::Span e{};if(!bridge.read(0,e)||!S::agrees(e))return false;
 ++e.output.context.ticket;S::reconcile(e);if(e.released||e.decision!=V::HOLD)return false;
 if(!bridge.read(1,e)||!S::agrees(e))return false;
 e.witness.reference.n++;S::reconcile(e);if(e.released||e.decision!=V::HOLD)return false;
 ++c.ticket;return bridge.execute(c,O::ADD,{1,1},{1,1},o,out).admission==S::A::Admission::CAPACITY_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
