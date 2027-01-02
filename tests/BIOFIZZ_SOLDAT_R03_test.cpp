/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_R03.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace S=GLONASS::BIOFIZZ::SOLDAT_R03;
constexpr bool fixture(){
 S::Witness w{};if(!S::build(w)||!S::audit(w)||w.completed!=192)return false;
 if(w.groups.step[0].quotient!=1||w.groups.step[0].remainder!=1||
 w.groups.step[1].partial!=18||w.groups.step[1].quotient!=6)return false;
 if(!S::S::same(S::corner(w.station[2]),{1,-1,-1})||
 !S::S::same(S::corner(w.station[6]),{-1,1,-1})||
 !S::S::same(S::corner(w.station[10]),{-1,-1,1}))return false;
 for(unsigned i=4;i<=192;i+=4)if(!S::same(w.station[i],S::Frame{}))return false;
 auto bad=w;bad.completed=188;
 if(S::audit(bad))return false;
 bad=w;bad.station[6].x={1,0,0};if(S::audit(bad))return false;
 bad=w;bad.groups.step[1].remainder=1;return !S::audit(bad);
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 S::Witness w{};if(!S::build(w))return 2;
 S::Bridge<2> b({7,8,9,1},w);
 S::P::Request<2> r{};S::P::Value<2> v{};
 r.context={7,8,9,S::P::D::Kind::SCALAR,S::P::D::Policy::AUTO};r.op=S::P::Op::ADD;
 if(S::P::R::make(false,1,6,r.lhs)!=S::P::R::STATE::EXACT||
 S::P::R::make(false,1,15,r.rhs)!=S::P::R::STATE::EXACT)return 3;
 if(b.execute(r,v).decision!=S::Status::PASS||!S::P::J::equal(v.number,false,7,30))return 4;
 w.completed=188;S::Bridge<2> bad({7,8,9,1},w);
 return bad.execute(r,v).decision==S::Status::HOLD&&!bad.size()?0:5;
}
