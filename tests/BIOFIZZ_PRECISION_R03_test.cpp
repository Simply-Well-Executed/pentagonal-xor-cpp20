/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PRECISION_XX_R03.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::FLOMOTION_PRECISION_R03;
namespace X=GLONASS::FLOMOTION_HYPERNOVA_R03;
namespace B=GLONASS::BIOFIZZ::PRECISION_XX_R03;
using U=P::U;using S=P::Status;
constexpr bool division() noexcept {
 P::Division w{};
 if(!P::muldiv(P::MAX,P::MAX,P::MAX,w)||w.q!=P::MAX||w.r)return false;
 if(!P::muldiv(P::MAX,2,3,w)||w.q!=12297829382473034410ULL||w.r)return false;
 if(P::muldiv(P::MAX,2,1,w)||P::muldiv(1,1,0,w)||w.q!=12297829382473034410ULL)return false;
 return P::muldiv(P::MAX-1,P::MAX-1,P::MAX,w)&&w.q==P::MAX-2&&w.r==1;
}
constexpr bool decimals() noexcept {
 P::Decimal d{};
 if(P::decimal({94,125},3,d)!=S::PASS||d.order!=-1||d.quantum!=-3||d.nearest!=752||d.lower!=752||d.upper!=752)return false;
 if(P::decimal({125,100},2,d)!=S::PASS||d.nearest!=13||d.lower!=12||d.upper!=13)return false;
 if(P::decimal({135,100},2,d)!=S::PASS||d.nearest!=13)return false;
 if(P::decimal({999,100},2,d)!=S::PASS||d.order!=0||d.quantum!=-1||d.nearest!=100)return false;
 if(P::decimal({1,1000},2,d)!=S::PASS||d.order!=-3||d.quantum!=-4||d.nearest!=10)return false;
 if(P::decimal({0,1},3,d)!=S::PASS||!d.zero||d.nearest)return false;
 if(P::decimal({1,P::MAX},9,d)!=S::HOLD||!d.zero)return false;
 return P::decimal({1,0},3,d)==S::REJECTED&&d.zero;
}
constexpr P::ThermalInput input(U id,U time,U budget) noexcept {
 return {{1,2,id,time},{300000,290000,200,time},budget,3};
}
constexpr bool thermal() noexcept {
 P::Thermal t{};P::Evolution e{};
 if(P::thermal(input(1,470,1250),t)!=S::PASS||!P::O::equal(t.Th,{940,1})||
 !P::O::equal(t.A,{94,125})||t.precision.nearest!=752||!t.within)return false;
 if(P::thermal(input(2,470,500),t)!=S::HOLD||t.within||!P::O::equal(t.A,{47,25}))return false;
 if(P::thermal(input(3,0,1250),t)!=S::PASS||!t.precision.zero)return false;
 if(P::thermal(input(3,0,0),t)!=S::REJECTED||!t.precision.zero)return false;
 if(P::evolve(input(1,470,1250),input(2,500,1250),e)!=S::PASS||e.delta.negative||
 !P::O::equal(e.delta.magnitude,{6,125})||!P::O::equal(e.rate_per_ms.magnitude,{1,625}))return false;
 if(P::evolve(input(1,470,1250),input(2,500,2000),e)!=S::PASS||!e.delta.negative||
 !P::O::equal(e.delta.magnitude,{63,250}))return false;
 return P::evolve(input(1,470,1250),input(1,500,1250),e)==S::REJECTED&&e.delta.negative;
}
constexpr bool geometry() noexcept {
 P::Prism p{};P::Octahedron o{};
 for(U i=0;i<=100;++i){
  if(P::prism(i,p)!=S::PASS)return false;
  // Independent squared norm of scaled cross product of AP and AQ.
  const U cross_y=2*p.a*p.c,cross_z_coefficient=2*p.a*p.b;
  if(!P::O::equal(p.area_squared,{cross_y*cross_y+3*cross_z_coefficient*cross_z_coefficient,640000}))return false;
 }
 if(P::prism(40,p)!=S::PASS||!P::O::equal(p.area_squared,{48,1})||
 P::prism(55,p)!=S::PASS||!P::O::equal(p.area_squared,{57,1})||
 P::prism(80,p)!=S::PASS||!P::O::equal(p.area_squared,{112,1})||
 P::prism(100,p)!=S::PASS||p.area_squared.n||P::prism(101,p)!=S::REJECTED)return false;
 return P::octahedron(o)&&P::O::equal(o.probability,{2,9})&&o.coplanar==72&&o.repeat==936;
}
static_assert(division());
static_assert(decimals());
static_assert(thermal());
static_assert(geometry());
bool contains(P::Interval a,U lo,U hi) noexcept {return a.lo<=hi&&a.hi>=lo;}
bool debye() noexcept {
 P::Debye z{};
 if(P::debye(0,1,9,z)!=S::PASS||z.D.lo!=P::S||z.C.hi!=P::S)return false;
 if(P::debye(50,1,4,z)!=S::PASS||!contains(z.D,824962968975ULL,824962968978ULL)||
 !contains(z.C,987610752098ULL,987610752102ULL))return false;
 if(P::debye(100,1,9,z)!=S::HOLD||z.qualified_width)return false;
 // Fixed reference bands independently approximated by direct quadrature.
 // Intersection is a regression canary, not a proof of certified accuracy.
 struct Reference {U x,dlo,dhi,clo,chi;};
 const Reference rows[]={
 {101,671647054960ULL,671647054972ULL,950796378575ULL,950796378588ULL},
 {155,535584994220ULL,535584994233ULL,889467187616ULL,889467187631ULL},
 {400,181736913815ULL,181736913829ULL,503059330915ULL,503059330929ULL},
 {800,36560295667ULL,36560295680ULL,138187377866ULL,138187377880ULL},
 {3200,594537903ULL,594537916ULL,2378151628ULL,2378151642ULL}
 };
 for(const auto& r:rows){
  const auto s=P::debye(r.x,24,5,z);
  if(s!=S::PASS||!z.identity_available||!contains(z.D,r.dlo,r.dhi)||!contains(z.C,r.clo,r.chi))return false;
 }
 if(P::debye(155,1,9,z)!=S::HOLD||z.qualified_width||!z.identity_available)return false;
 return P::debye(3201,1,1,z)==S::REJECTED&&z.x_hundredths==155;
}
int main(){
 if(!division()||!decimals()||!thermal()||!geometry()||!debye())return 1;
 X::Request request{input(1,470,1250),input(2,500,1250),155,24,5,55};
 X::Report report{};
 if(X::xy_fold(request,report)!=S::PASS||report.exponential_terms_evaluated!=25||report.dice_sequences!=1296)return 2;
 const auto a=P::F::fixture_frame(false),b=P::F::fixture_frame(true);
 const GLONASS::BIOFIZZ::ENGINE2D3D_R01::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Preview out{};
 if(B::preview(request,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.raster.geometry.changed_area!=12||!P::O::equal(out.instruments.geometry.area_squared,{57,1}))return 3;
 request.debye_term_budget=1;request.debye_absolute_digits=9;
 if(B::preview(request,a,b,{2,1},0,0,before,after,out)!=S::HOLD||
 out.instruments.exponential_terms_evaluated!=25)return 4;
 return 0;
}
