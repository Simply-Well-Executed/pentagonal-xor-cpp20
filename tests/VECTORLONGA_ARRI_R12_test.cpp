/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_VECTORLONGA_ARRI_XX_R12.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace A=SWE::VECTORLONGA_ARRI_R12;
namespace M=A::M;
using S=A::Status;
constexpr bool fixtures() noexcept {
 A::U n=99,i=99;
 if(A::size({2,2,2,1},n)||n!=99||!A::size({1,4,1,1},n)||n!=4||
 !A::size({3,2,2,2},n)||n!=8||A::size({3,4096,4096,4096},n))return false;
 for(A::U j=0;j<8;++j){
  A::Coordinate c{};if(!A::coordinate({3,2,2,2},j,c)||!A::index({3,2,2,2},c,i)||i!=j)return false;
 }
 A::Axes<8> a{};a.source=1;a.frame=2;a.unit=3;
 a.B.shape=a.C.shape=a.D.shape={3,2,2,2};
 a.B.cell[7]={1,2};a.C.cell[7]={-2,3};a.D.cell[7]={3,4};
 A::Sample<8> v{};
 if(A::sample(a,{1,1,1},v)!=S::PASS||v.flat!=7||
 !M::same(v.vector.value,{{{6,-8,9}},12}))return false;
 a.D.shape.rank=2;if(A::sample(a,{1,1,1},v)!=S::REJECTED||v.flat!=7)return false;
 for(unsigned k=0;k<9;++k){
  A::Pair p{};if(!A::pair(k,p)||3*static_cast<unsigned>(p.first)+static_cast<unsigned>(p.second)!=k)return false;
 }
 for(unsigned k=0;k<27;++k){
  A::Triple t{};if(!A::triple(k,t)||9*static_cast<unsigned>(t.first)+3*static_cast<unsigned>(t.second)+static_cast<unsigned>(t.third)!=k)return false;
 }
 A::SquareWitness w{};
 if(A::inverse_square({-2,3},w)!=S::PASS||w.sign!=A::Sign::NEGATIVE||
 !w.defined||!M::same(w.positive,{9,4})||
 A::inverse_square({0,1},w)!=S::HOLD||w.defined)return false;
 M::Operand x{1,7,9,{{{1,2,3}},2}},y{2,7,9,{{{4,5,6}},3}},z{3,7,9,{{{7,8,9}},5}};
 M::Report proof{};A::Cancellation c{};
 if(M::evaluate(x,y,z,1,proof)!=S::PASS||A::cancel_AB(proof,c)!=S::PASS||
 !c.released_AB||!M::same(c.after,{{{-4,-1,2}},5}))return false;
 x.value.n={{1,0,0}};y.value.n={{0,1,0}};z.value.n={{1,0,0}};
 if(M::evaluate(x,y,z,1,proof)!=S::PASS||A::cancel_AB(proof,c)!=S::HOLD||
 c.released_AB||!M::same(c.before,c.after))return false;
 ++proof.expanded.n.x[0];
 return A::cancel_AB(proof,c)==S::REJECTED&&!c.released_AB;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
