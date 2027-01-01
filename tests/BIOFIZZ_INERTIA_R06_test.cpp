/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_INERTIA_XX_R06.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace N=GLONASS::FLOMOTION_INERTIA_R06;
namespace B=GLONASS::BIOFIZZ::INERTIA_XX_R06;
namespace P=N::P;
using S=N::Status;
constexpr N::Input fixture() noexcept {
 return {1,2,3,2,{{0,0,0}},{{3,0,0}},3,3,
 {{10,{{0,0,0}}},{10,{{-6,8,0}}},{5,{{6,-8,0}}}}};
}
constexpr bool basic() noexcept {
 N::Report z{};auto a=fixture();
 if(N::evaluate(a,z)!=S::PASS||!N::reverse_check(z)||z.count!=3||
 z.final.elapsed_ms!=25||z.final.twice_energy_nj!=18||z.peak_twice_energy_nj!=32||
 !N::equal(z.final.velocity_mm_s,{{3,0,0}})||!N::equal(z.net_impulse,{})||
 !N::equal(z.displacement_um,{{60,20,0}})||z.net_twice_work_nj||
 z.gross_impulse_l1!=28||z.zero_impulse_boundaries!=1||
 !P::O::equal(z.final_energy.exact,{9,1})||z.final_energy.order!=0||
 !P::O::equal(z.peak_energy.exact,{16,1})||z.peak_energy.order!=1)return false;
 auto corrupt=z;corrupt.step[1].coast_end.position_um.x[0]++;
 if(N::reverse_check(corrupt))return false;
 corrupt=z;corrupt.step[2].twice_work_nj++;
 if(N::reverse_check(corrupt))return false;
 a.segment[1].impulse.x[0]=-5;
 if(N::evaluate(a,z)!=S::HOLD||z.gross_impulse_l1!=28)return false;
 a=fixture();a.mass_g=0;
 if(N::evaluate(a,z)!=S::REJECTED||z.count!=3)return false;
 a=fixture();a.segment[15].duration_ms=1;
 return N::evaluate(a,z)==S::REJECTED&&z.count==3;
}
constexpr bool edges() noexcept {
 N::Report z{};N::Input a{1,2,3,100000,{{1000000000000LL,0,0}},{{100000,0,0}},1,9,
 {{1000000,{{-20000000000LL,0,0}}}}};
 if(N::evaluate(a,z)!=S::PASS||z.final.position_um.x[0]!=1100000000000LL||
 z.final.velocity_mm_s.x[0]!=-100000||z.final.twice_energy_nj!=1000000000000000LL||
 z.net_twice_work_nj||z.gross_impulse_l1!=20000000000ULL)return false;
 a.segment[0].impulse.x[0]=100000;
 if(N::evaluate(a,z)!=S::HOLD||z.final.velocity_mm_s.x[0]!=-100000)return false;
 a={1,2,3,1,{},{{1,0,0}},1,3,{{1,{}}}};
 if(N::evaluate(a,z)!=S::PASS||!P::O::equal(z.final_energy.exact,{1,2})||
 z.final_energy.order!=-1||z.final.position_um.x[0]!=1)return false;
 a.velocity_mm_s={};
 if(N::evaluate(a,z)!=S::PASS||!z.final_energy.zero||!N::zero(z.final.position_um))return false;
 a.segment[0].duration_ms=0;
 return N::evaluate(a,z)==S::REJECTED&&z.final_energy.zero;
}
static_assert(basic());
static_assert(edges());
int main(){
 if(!basic()||!edges())return 1;
 // Independent endpoint oracle: prescribed velocity increments, direct
 // displacement accumulation and energy via exact squared speed.
 for(N::I x=-3;x<=3;++x)for(N::I y=-3;y<=3;++y)for(N::I z=-3;z<=3;++z){
  N::Input a{1,2,3,7,{{11,-13,17}},{{x,y,z}},4,6,{}};
  N::Vec v=a.velocity_mm_s,p=a.origin_um;
  for(unsigned i=0;i<4;++i){
   const N::I n=static_cast<N::I>(i)+1;
   const N::Vec dv{{n%2?1:-1,-n,2*n}};
   a.segment[i].duration_ms=static_cast<N::U>(3*n);
   for(unsigned k=0;k<3;++k){
    p.x[k]+=v.x[k]*3*n;v.x[k]+=dv.x[k];a.segment[i].impulse.x[k]=7*dv.x[k];
   }
  }
  N::Report r{};N::I e=0;for(unsigned k=0;k<3;++k)e+=7*v.x[k]*v.x[k];
  if(N::evaluate(a,r)!=S::PASS||!N::equal(r.final.position_um,p)||
   !N::equal(r.final.velocity_mm_s,v)||r.final.twice_energy_nj!=e)return 2;
 }
 const B::B::E::Input matrix{1,2,3,3,{{1,2,3},{0,1,4},{5,6,0}}};
 const B::X::Request request{{{{1,2,1,470},{300000,290000,200,470},1250,3},
 {{1,2,2,500},{300000,290000,200,500},1250,3},100,7,9,55},7,630};
 const auto a=P::F::fixture_frame(false),b=P::F::fixture_frame(true);
 const B::Geometry::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Preview out{};
 if(B::preview(fixture(),matrix,request,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.inertia.gross_impulse_l1!=28||out.prior.exchange.determinant!=1||
 out.prior.prior.raster.geometry.changed_area!=12)return 3;
 auto invalid=fixture();invalid.mass_g=0;
 if(B::preview(invalid,matrix,request,a,b,{2,1},0,0,before,after,out)!=S::REJECTED||
 out.inertia.gross_impulse_l1!=28)return 4;
 auto held=fixture();held.segment[1].impulse.x[0]=-5;
 if(B::preview(held,matrix,request,a,b,{2,1},0,0,before,after,out)!=S::HOLD||
 out.inertia.gross_impulse_l1!=28||out.prior.exchange.determinant!=1)return 5;
 N::Input full{1,2,4,1,{},{{1,0,0}},16,3,{}};
 for(unsigned i=0;i<N::max_steps;++i)full.segment[i].duration_ms=62500;
 N::Report limit{};
 if(N::evaluate(full,limit)!=S::PASS||limit.count!=16||
 limit.final.elapsed_ms!=1000000||limit.final.position_um.x[0]!=1000000||
 limit.zero_impulse_boundaries!=16||!N::reverse_check(limit))return 6;
 ++full.segment[15].duration_ms;
 if(N::evaluate(full,limit)!=S::REJECTED||limit.final.elapsed_ms!=1000000)return 7;
 return 0;
}
