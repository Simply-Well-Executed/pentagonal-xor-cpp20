/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_VECTOR_ACCELERATION_XX_R09.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace B=GLONASS::BIOFIZZ::VECTOR_ACCELERATION_XX_R09;
namespace V=B::VECTOR;
namespace A=B::ACCELERATION;
namespace N=V::N;
namespace P=V::P;
using S=V::Status;
constexpr N::Input fixture() noexcept {
 return {1,2,3,2,{},{{3,0,0}},1,3,{{25,{}}}};
}
constexpr bool algebra() noexcept {
 V::Algebra r{};
 if(!V::algebra(11,{{1,2,3}},{{4,-5,6}},-2,r)||
 !N::equal(r.sum,{{5,-3,9}})||!N::equal(r.difference,{{-3,7,-3}})||
 !N::equal(r.scaled,{{-2,-4,-6}})||!N::equal(r.cross,{{27,6,-13}})||
 r.dot!=12||r.left_squared!=14||r.right_squared!=77||
 !r.projection_defined||r.projection_coefficient.negative||
 !P::O::equal(r.projection_coefficient.magnitude,{12,77}))return false;
 if(V::algebra(0,{}, {},1,r)||r.dot!=12)return false;
 if(!V::algebra(11,{{1,0,0}},{},1,r)||r.projection_defined)return false;
 return V::algebra(11,{{-100000,100000,0}},{{100000,100000,0}},100000,r)&&
 r.cross.x[2]==-20000000000LL&&r.dot==0;
}
constexpr bool point() noexcept {
 N::Report n{};V::Point p{};A::Dynamics d{};
 if(N::evaluate(fixture(),n)!=S::PASS||!V::point(n.final,2,206,p)||
 p.relative_ms!=206||p.absolute_ms!=231||!p.direction_defined||
 !N::equal(p.primitive_direction,{{1,0,0}})||
 p.velocity_mm_s.numerator.x[0]!=618||p.velocity_mm_s.denominator!=412||
 p.displacement_um.numerator.x[0]!=381924||p.displacement_um.denominator!=824||
 p.position_um.numerator.x[0]!=443724||
 !P::O::equal(p.speed_squared,{9,4})||!P::O::equal(p.energy_scale,{1,4})||
 !A::dynamics(n.final,2,206,d)||!d.has_left||
 d.acceleration_right_m_s2.numerator.x[0]!=-3||
 d.force_right_mn.numerator.x[0]!=-6||d.impulse_g_mm_s.numerator.x[0]!=-1236||
 !d.work_negative||!P::O::equal(d.work_factor,{3,4})||
 !d.power_right_uw.negative||!P::O::equal(d.power_right_uw.magnitude,{9,412}))return false;
 if(!V::point(n.final,2,411,p)||p.zero_energy||!P::O::equal(p.energy_scale,{1,169744}))return false;
 if(!V::point(n.final,2,412,p)||!p.zero_energy||p.direction_defined||
 p.position_um.numerator.x[0]!=571032||
 !A::dynamics(n.final,2,412,d)||!d.has_left||
 d.acceleration_left_m_s2.numerator.x[0]!=-3||!N::zero(d.acceleration_right_m_s2.numerator)||
 !N::zero(d.force_right_mn.numerator)||!P::O::equal(d.work_factor,{1,1})||
 d.power_right_uw.magnitude.n)return false;
 if(!A::dynamics(n.final,2,0,d)||d.has_left||d.work_negative||d.acceleration_right_m_s2.numerator.x[0]!=-3)return false;
 return !V::point(n.final,2,413,p)&&p.relative_ms==412;
}
static_assert(algebra());
static_assert(point());
static_assert(B::VELULARI::H==412&&B::VEVFA::H==412&&B::VECTOR::H==412);
int main(){
 if(!algebra()||!point())return 1;
 N::Report n{};V::Forecast direct{};
 if(N::evaluate(fixture(),n)!=S::PASS||V::evaluate(n,{11,206,7},direct)!=S::PASS||
 direct.vector.frame.cartesian!=11||direct.vector.zero_ms!=412||direct.vector.threshold_ms!=275)return 2;
 A::Forecast full{};
 if(A::evaluate(n,{11,206,7},full)!=S::PASS||!full.acceleration.reconciled||
 full.acceleration.reference_ticks!=413||full.acceleration.reference_intervals!=412||
 full.acceleration.integrated_work_weight!=169744||
 !V::same(full.vector.query,direct.vector.query))return 3;
 auto changed=full.vector;changed.query.position_um.numerator.x[0]++;
 if(A::audit(n,changed,full.terminal,full.acceleration)!=S::HOLD||
 full.acceleration.reference_ticks!=413)return 4;
 auto corrupted_reference=full.terminal;
 ++corrupted_reference.alpine.query_displacement_n[0];
 if(A::audit(n,full.vector,corrupted_reference,full.acceleration)!=S::HOLD||
 full.acceleration.reference_ticks!=413)return 14;
 corrupted_reference=full.terminal;
 corrupted_reference.supine.query.at_or_below_nj=!corrupted_reference.supine.query.at_or_below_nj;
 if(A::audit(n,full.vector,corrupted_reference,full.acceleration)!=S::HOLD||
 full.acceleration.reference_ticks!=413)return 15;
 auto bad=n;bad.final.momentum.x[0]++;
 if(A::evaluate(bad,{11,206,7},full)!=S::HOLD||full.vector.zero_ms!=412)return 5;
 if(A::evaluate(n,{0,206,7},full)!=S::REJECTED||full.vector.frame.cartesian!=11)return 6;
 // Integer recurrence independent of direct point/dynamics, including
 // signed axes, rest and extreme mass. No 64-bit wide product summation.
 const V::I masses[]={1,2,100000},xs[]={-100000,-3,0,3,100000},ys[]={-100000,0,100000};
 for(auto m:masses)for(auto x:xs)for(auto y:ys)for(auto w:ys){
  auto f=fixture();f.mass_g=m;f.velocity_mm_s={{x,y,w}};
  if(N::evaluate(f,n)!=S::PASS)return 7;
  V::I vel[3]{x*412,y*412,w*412},disp[3]{};
  for(V::U t=0;t<=412;++t){
   V::Point q{};A::Dynamics d{};
   if(!V::point(n.final,m,t,q)||!A::dynamics(n.final,m,t,d)||
    q.zero_energy!=(t==412||(!x&&!y&&!w))||
    !P::O::equal(d.work_factor,{t*(824-t),169744}))return 8;
   for(unsigned k=0;k<3;++k){
    if(q.velocity_mm_s.numerator.x[k]!=vel[k]||q.displacement_um.numerator.x[k]!=disp[k]||
     d.impulse_g_mm_s.numerator.x[k]!=m*(vel[k]-412*f.velocity_mm_s.x[k]))return 9;
    if(t<412){
     const V::I next=vel[k]-f.velocity_mm_s.x[k];
     disp[k]+=vel[k]+next;vel[k]=next;
    }
   }
  }
 }
 auto rest=fixture();rest.velocity_mm_s={};
 if(N::evaluate(rest,n)!=S::PASS||A::evaluate(n,{11,412,7},full)!=S::PASS||
 full.vector.zero_ms!=0||full.acceleration.terminal.relative_ms!=0||
 full.acceleration.horizon_end.work_negative||full.vector.query.direction_defined)return 10;
 auto hundred=fixture();hundred.velocity_mm_s={{10,0,0}};
 V::U tick=0,c=0;
 if(N::evaluate(hundred,n)!=S::PASS||!V::T::locate(200,412,tick,c)||tick!=371)return 11;
 const B::B::B::B::E::Input matrix{1,2,3,3,{{1,2,3},{0,1,4},{5,6,0}}};
 const B::B::B::X::Request req{{{{1,2,1,470},{300000,290000,200,470},1250,3},
 {{1,2,2,500},{300000,290000,200,500},1250,3},100,7,9,55},7,630};
 const auto a=P::F::fixture_frame(false),b=P::F::fixture_frame(true);
 const B::B::B::Geometry::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Preview out{};
 if(B::preview({11,412,7},fixture(),matrix,req,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.vector.zero_ms!=412||!out.acceleration.reconciled||
 out.prior.prior.prior.exchange.determinant!=1)return 12;
 if(B::preview({11,413,7},fixture(),matrix,req,a,b,{2,1},0,0,before,after,out)!=S::REJECTED||
 out.vector.zero_ms!=412)return 13;
 return 0;
}
