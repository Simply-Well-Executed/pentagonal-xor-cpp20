/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/VECTORLONGA_NORP_PROXY_R13.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace N=SWE::VECTORLONGA_NORP_PROXY_R13;
namespace M=N::M;
using S=N::Status;
constexpr bool fixtures() noexcept {
 N::Proof p{};
 if(N::evaluate({1,2,3,{1,2},{2,3},{3,4}},p)!=S::PASS||
 !M::same(p.proxy,{-1,12})||!M::same(p.purple,{5,12})||!N::audit(p))return false;
 auto altered=p;++altered.purple.n;if(N::audit(altered))return false;
 if(N::evaluate({1,2,3,{1,1},{2,1},{4,1}},p)!=S::PASS||
 p.sign!=N::A::Sign::NEGATIVE||!M::same(p.purple,{-1,1}))return false;
 if(N::evaluate({1,2,3,{1,0},{2,1},{4,1}},p)!=S::REJECTED||p.purple.n!=-1)return false;
 N::Slice s{};
 if(N::slice({1,2,3,4,{{1,1},{2,1},{3,1}},{2,1},{{2,1},{3,1},{4,1}}},s)!=S::PASS||
 s.negative!=1||s.zero!=2||s.positive!=6)return false;
 N::A::Axes<8> a{};a.source=1;a.frame=2;a.unit=3;
 a.B.shape=a.C.shape=a.D.shape={3,2,2,2};
 a.B.cell[7]={1,2};a.C.cell[7]={2,3};a.D.cell[7]={3,4};
 N::ArrayProof q{};
 if(N::sample(a,{1,1,1},q)!=S::PASS||q.flat!=7||
 !M::same(q.arithmetic.purple,{5,12}))return false;
 a.C.shape.rank=2;
 if(N::sample(a,{1,1,1},q)!=S::REJECTED||q.flat!=7)return false;
 return N::evaluate({1,2,3,{1000000,999999},{1000000,999998},{-1000000,999997}},p)==S::PASS&&N::audit(p);
}
static_assert(fixtures());
int main(){
 if(!fixtures())return 1;
 for(N::I b=-3;b<=3;++b)for(N::I c=-3;c<=3;++c)for(N::I d=-3;d<=3;++d)
 for(N::U bd=1;bd<=4;++bd)for(N::U cd=1;cd<=4;++cd)for(N::U dd=1;dd<=4;++dd){
  N::Proof p{};if(N::evaluate({1,2,3,{b,bd},{c,cd},{d,dd}},p)!=S::PASS||!N::audit(p))return 2;
  // Small-domain independent common lattice: 12 divisible by 1..4.
  const N::I expected=b*static_cast<N::I>(12/bd)+c*static_cast<N::I>(12/cd)-d*static_cast<N::I>(12/dd);
  if(p.purple.n*12!=expected*static_cast<N::I>(p.purple.d))return 3;
 }
 return 0;
}
