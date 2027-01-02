/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/longa_vectoring_r11.hpp"
#include "../shared/BIOMIZZ_VECTORLONGA_R11.hpp"
#include "../shared/GLONASS/GLONASS_VECTORSTAR_VECTORLONGA_R11.hpp"
#include "../shared/BIOFIZZ/BIOFIZZ_VECTORLONGA_XX_R11.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace M=SWE::VECTORLONGA_R11;
namespace L=SWE::VECTORING_R11;
namespace G=GLONASS::VECTORSTAR_VECTORLONGA_R11;
namespace B=GLONASS::BIOFIZZ::VECTORLONGA_XX_R11;
using S=M::Status;
constexpr bool algebra() noexcept {
 M::Operand a{1,7,9,{{{1,2,3}},2}},b{2,7,9,{{{4,5,6}},3}},c{3,7,9,{{{7,8,9}},5}};
 M::Report r{};
 if(M::evaluate(a,b,c,-2,r)!=S::PASS||!M::audit(r)||
 !M::same(r.nested,{{{-24,-6,12}},30})||
 !M::same(r.scalar_triple,{0,30})||r.associative_in_case||
 !M::same(r.dot_ab,{32,6})||!M::same(r.projection_coefficient,{96,154})||
 !M::same(r.cross_ab,{{{-3,6,-3}},6}))return false;
 auto changed=r;++changed.expanded.n.x[0];if(M::audit(changed))return false;
 b.frame=8;if(M::evaluate(a,b,c,1,r)!=S::REJECTED||r.b.frame!=7)return false;
 b.frame=7;b.value.n={};
 if(M::evaluate(a,b,c,1,r)!=S::PASS||r.projection_defined||r.projection_coefficient.d)return false;
 a.value={{{1000000,-1000000,1000000}},1000000};
 b.value={{{-1000000,1000000,1000000}},1000000};
 c.value={{{1000000,1000000,-1000000}},1000000};
 return M::evaluate(a,b,c,1000000,r)==S::PASS&&M::audit(r)&&r.nested.d==1000000000000000000ULL;
}
constexpr bool bridges() noexcept {
 M::Six a{1,7,9,{{1,2},{2,3},{3,4},{4,5},{5,6},{6,7}}},b=a,c=a;
 b.source=2;c.source=3;b.lane[0].n=-1;
 L::Receipt r{};
 if(L::evaluate(a,b,c,{{0,2,4}},1,r)!=S::PASS||
 r.a.selected.value.d!=12||!M::same(r.a.selected.value.n,{{6,9,10}})||
 r.a.source.lane[5].n!=6)return false;
 if(L::evaluate(a,b,c,{{0,0,4}},1,r)!=S::REJECTED||r.a.mapping.axis[1]!=2)return false;
 G::V::STATE star{};star.identity=1;star.revision=1;
 for(unsigned i=0;i<5;++i){star.channel[i].source=i+1;star.channel[i].revision=1;}
 star.channel[0].value.axis[0]=1;star.channel[0].value.axis[3]=99;
 star.channel[1].value.axis[1]=1;star.channel[2].value.axis[2]=1;
 const unsigned axes[3]={0,1,2};G::Receipt v{};
 return G::evaluate(star,0,1,2,axes,7,9,1,v)==S::PASS&&
 M::same(v.proof.scalar_triple,{1,1})&&v.a.source.channel[0].value.axis[3]==99;
}
constexpr bool jewels() noexcept {
 namespace J=GLONASS::BIOMIZZ_VECTORLONGA_R11;
 J::Input<2> a{},b{},c{};
 a.source=1;b.source=2;c.source=3;a.frame=b.frame=c.frame=7;
 for(unsigned i=0;i<3;++i){
  a.axis[i].record=b.axis[i].record=c.axis[i].record=i+1;
  a.axis[i].source=b.axis[i].source=c.axis[i].source=i+11;
  a.axis[i].unit=b.axis[i].unit=c.axis[i].unit=9;
 }
 if(J::Q::make(false,1,2,a.axis[0].value)!=J::Q::STATE::EXACT||
 J::Q::make(true,2,3,b.axis[1].value)!=J::Q::STATE::EXACT||
 J::Q::make(false,3,5,c.axis[2].value)!=J::Q::STATE::EXACT)return false;
 J::Receipt<2> r{};
 if(J::evaluate(a,b,c,1,r)!=S::PASS||
 !M::same(r.proof.scalar_triple,{-6,30})||r.a.source.axis[0].record!=1)return false;
 c.axis[2].value=J::Q::infinity<2>(false);
 if(J::evaluate(a,b,c,1,r)!=S::REJECTED||r.proof.scalar_triple.n!=-6)return false;
 return true;
}
static_assert(jewels());
static_assert(algebra());
static_assert(bridges());
int main(){
 if(!algebra()||!bridges()||!jewels())return 1;
 // Independent component expansion for the scalar triple; exhaustive
 // small signed inputs on three selected axes.
 for(M::I x=-3;x<=3;++x)for(M::I y=-3;y<=3;++y)for(M::I w=-3;w<=3;++w){
  M::Operand a{1,7,9,{{{x,y,w}},2}},b{2,7,9,{{{w,x,y}},3}},c{3,7,9,{{{y,w,x}},5}};
  M::Report r{};
  const M::I expected=x*x*x+y*y*y+w*w*w-3*x*y*w;
  if(M::evaluate(a,b,c,1,r)!=S::PASS||!M::audit(r)||
   r.scalar_triple.n!=expected||r.scalar_triple.d!=30)return 2;
 }
 namespace T=B::B;namespace V=T::V;
 const V::N::Input n{1,2,3,2,{},{{3,0,0}},1,3,{{25,{}}}};
 const T::B::B::B::B::E::Input matrix{1,2,3,3,{{1,2,3},{0,1,4},{5,6,0}}};
 const T::B::B::B::X::Request req{{{{1,2,1,470},{300000,290000,200,470},1250,3},
 {{1,2,2,500},{300000,290000,200,500},1250,3},100,7,9,55},7,630};
 const auto a=V::P::F::fixture_frame(false),b=V::P::F::fixture_frame(true);
 const T::B::B::B::Geometry::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Request in{{{11,412,7},{{0,1,0}},42,0},1,2,3,9,{{0,0,1}}};
 B::Preview out{};
 if(B::preview(in,n,matrix,req,a,b,{2,1},0,0,before,after,out)!=B::Status::PASS||
 !M::same(out.current.algebra.scalar_triple,{3,1})||
 out.current.vector_zed.address!=out.current.prior.vector.zed.address||
 out.current.prior.tps.phase!=T::Phase::TPS_REQUIRED||
 out.current.prior.xva.right_known)return 3;
 in.origin_source=999;
 if(B::preview(in,n,matrix,req,a,b,{2,1},0,0,before,after,out)!=B::Status::REJECTED||
 out.current.request.origin_source!=1)return 4;
 return 0;
}
