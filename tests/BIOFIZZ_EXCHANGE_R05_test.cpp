/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_EXCHANGE_XX_R05.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace E=GLONASS::FLOMOTION_EXCHANGE_R05;
namespace B=GLONASS::BIOFIZZ::EXCHANGE_XX_R05;
namespace P=E::P;
using S=E::Status;
constexpr E::Input example() noexcept {
 return {1,2,3,3,{{1,2,3},{0,1,4},{5,6,0}}};
}
constexpr bool fixtures() noexcept {
 auto a=example();E::Report r{};
 if(E::evaluate(a,r)!=S::PASS||r.count!=6||r.even_sum!=40||r.odd_sum!=39||
 r.permanent!=79||r.determinant!=1||r.absolute_term_sum!=79||
 r.gross_magnitude.order!=1||r.determinant_magnitude.order!=0||
 !E::verify_exchanges(a,{79,1}))return false;
 // Exact lexicographic route and parity witness.
 const unsigned route[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
 const unsigned inv[6]={0,1,1,2,2,3};
 for(unsigned i=0;i<6;++i){
  if(r.term[i].inversions!=inv[i])return false;
  for(unsigned j=0;j<3;++j)if(r.term[i].route[j]!=route[i][j])return false;
 }
 E::Input b{};
 if(!E::exchange(a,0,1,b)||E::evaluate(b,r)!=S::PASS||r.permanent!=79||r.determinant!=-1)return false;
 a={1,2,4,5,{}};
 for(unsigned i=0;i<5;++i)for(unsigned j=0;j<5;++j)a.cell[i][j]=16;
 if(E::evaluate(a,r)!=S::PASS||r.count!=120||r.even_count!=60||r.odd_count!=60||
 r.determinant||r.permanent!=125829120||r.absolute_term_sum!=125829120||
 !r.determinant_magnitude.zero||!E::verify_exchanges(a,{125829120,0}))return false;
 a={1,2,5,2,{{1,-1},{1,1}}};
 if(E::evaluate(a,r)!=S::PASS||r.permanent||r.determinant!=2||r.absolute_term_sum!=2)return false;
 a.cell[4][4]=1;
 if(E::evaluate(a,r)!=S::REJECTED||r.determinant!=2)return false;
 a={1,2,6,1,{{-16}}};
 return E::evaluate(a,r)==S::PASS&&r.count==1&&r.permanent==-16&&r.determinant==-16;
}
static_assert(fixtures());
int main(){
 if(!fixtures())return 1;
 // Separate runtime oracle: full 3x3 cofactor and unsigned-sign expansion.
 for(unsigned seed=0;seed<128;++seed){
  E::Input a{1,2,seed+1,3,{}};
  unsigned state=seed+1;
  for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j){
   state=state*1664525U+1013904223U;
   a.cell[i][j]=static_cast<E::I>(state%33U)-16;
  }
  const auto& m=a.cell;
  const E::I even=m[0][0]*m[1][1]*m[2][2]+m[0][1]*m[1][2]*m[2][0]+m[0][2]*m[1][0]*m[2][1];
  const E::I odd=m[0][0]*m[1][2]*m[2][1]+m[0][1]*m[1][0]*m[2][2]+m[0][2]*m[1][1]*m[2][0];
  E::Report r{};
  if(E::evaluate(a,r)!=S::PASS||r.permanent!=even+odd||r.determinant!=even-odd||
   !E::verify_exchanges(a,{even+odd,even-odd}))return 2;
 }
 const B::B::X::Request request{{{{1,2,1,470},{300000,290000,200,470},1250,3},
 {{1,2,2,500},{300000,290000,200,500},1250,3},100,7,9,55},7,630};
 const auto a=P::F::fixture_frame(false),b=P::F::fixture_frame(true);
 const GLONASS::BIOFIZZ::ENGINE2D3D_R01::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Preview out{};
 if(B::preview(example(),request,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.exchange.determinant!=1||out.prior.instruments.thermal_boundary.first_exceeded_ms!=626||
 out.prior.raster.geometry.changed_area!=12)return 3;
 auto invalid=example();invalid.n=6;
 if(B::preview(invalid,request,a,b,{2,1},0,0,before,after,out)!=S::REJECTED||
 out.exchange.determinant!=1)return 4;
 return 0;
}
