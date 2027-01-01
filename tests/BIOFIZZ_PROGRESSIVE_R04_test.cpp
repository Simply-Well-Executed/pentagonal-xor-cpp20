/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PROGRESSIVE_XX_R04.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace G=GLONASS::FLOMOTION_PROGRESSIVE_R04;
namespace P=G::P;
namespace X=GLONASS::FLOMOTION_HYPERNOVA_R04;
namespace B=GLONASS::BIOFIZZ::PROGRESSIVE_XX_R04;
using U=G::U;using S=G::Status;
constexpr bool high() noexcept {
 G::Report z{};
 if(G::evaluate({0,1,1,9},z)!=S::PASS||!G::audit(z)||z.count!=1||z.reserved!=1||
 !G::equal(z.D,{P::S,P::S})||!G::equal(z.C,{P::S,P::S}))return false;
 if(G::evaluate({100,1,7,9},z)!=S::HOLD||!G::audit(z)||
 z.reason!=G::Reason::TERM_LIMIT||!z.has_enclosure||z.count!=1)return false;
 if(G::evaluate({100,7,1,9},z)!=S::HOLD||!G::audit(z)||z.reason!=G::Reason::WORK_LIMIT)return false;
 if(G::evaluate({100,7,7,9},z)!=S::PASS||!G::audit(z)||z.count!=7||z.reserved!=7||
 !G::equal(z.D,{674415564073ULL,674415564081ULL})||
 !G::equal(z.C,{951732135699ULL,951732135735ULL}))return false;
 auto altered=z;++altered.reserved;if(G::audit(altered))return false;
 altered=z;++altered.trace[6].D.lo;if(G::audit(altered))return false;
 return G::evaluate({3201,1,1,1},z)==S::REJECTED&&z.count==7;
}
constexpr bool boundary() noexcept {
 G::Boundary z{};
 if(G::boundary({300000,290000,200,630},1250,z)!=S::PASS||
 z.last_allowed_ms!=625||z.first_exceeded_ms!=626||!z.has_exceeded||!z.exact_contact||
 !P::O::equal(z.last_heat,{1250,1})||!P::O::equal(z.first_heat,{1252,1}))return false;
 if(G::boundary({300000,290000,200,625},1250,z)!=S::PASS||z.has_exceeded||
 z.last_allowed_ms!=625||!z.exact_contact)return false;
 if(G::boundary({300000,290000,300,10},4,z)!=S::PASS||z.last_allowed_ms!=1||
 z.first_exceeded_ms!=2||z.exact_contact||!z.has_exceeded)return false;
 if(G::boundary({300000,290000,0,1000000000ULL},1250,z)!=S::PASS||
 z.has_exceeded||z.last_allowed_ms!=1000000000ULL||z.exact_contact||z.last_heat.n)return false;
 if(G::boundary({300000,290000,200,0},1250,z)!=S::PASS||z.has_exceeded||z.last_allowed_ms)return false;
 return G::boundary({300000,290000,200,10},0,z)==S::REJECTED&&z.upper_mj==1250;
}
constexpr bool inverse() noexcept {
 G::Inverse z{};
 if(G::inverse_prism({0,1},z)!=S::PASS||z.tested!=101||z.count!=2||z.tick[0]||z.tick[1]!=100)return false;
 if(G::inverse_prism({57,1},z)!=S::PASS||z.count!=1||z.tick[0]!=55)return false;
 if(G::inverse_prism({80,1},z)!=S::PASS||z.count||z.tested!=101)return false;
 return G::inverse_prism({1,0},z)==S::REJECTED&&z.tested==101;
}
static_assert(high());
static_assert(boundary());
static_assert(inverse());
bool exponential() noexcept {
 G::Report z{};
 if(G::evaluate({155,24,1,9},z)!=S::HOLD||!G::audit(z)||z.has_enclosure||z.reserved)return false;
 if(G::evaluate({155,24,5,9},z)!=S::HOLD||!G::audit(z)||z.count!=2||
 z.reserved!=5||z.trace[0].terms!=1||z.trace[1].terms!=2||z.reason!=G::Reason::WORK_LIMIT)return false;
 if(G::evaluate({155,24,64,5},z)!=S::PASS||!G::audit(z)||!G::width_met(z)||
 z.reserved>64||z.D.lo>535584994227ULL||z.D.hi<535584994225ULL||
 z.C.lo>889467187624ULL||z.C.hi<889467187622ULL)return false;
 return true;
}
constexpr P::ThermalInput input(U id,U time,U budget) noexcept {
 return {{1,2,id,time},{300000,290000,200,time},budget,3};
}
int main(){
 if(!high()||!boundary()||!inverse()||!exponential())return 1;
 for(U i=0;i<=100;++i){
  G::Report z{};
  if(G::evaluate({i,7,7,9},z)!=S::PASS||!G::audit(z)||!G::width_met(z))return 2;
 }
 X::Request request{{input(1,470,1250),input(2,500,1250),100,7,9,55},7,630};
 const auto a=P::F::fixture_frame(false),b=P::F::fixture_frame(true);
 const GLONASS::BIOFIZZ::ENGINE2D3D_R01::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Preview out{};
 if(B::preview(request,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.instruments.thermal_boundary.first_exceeded_ms!=626||
 out.instruments.equal_area_grid.count!=1||out.instruments.equal_area_grid.tick[0]!=55||
 out.raster.geometry.changed_area!=12)return 3;
 request.work_budget=1;
 if(B::preview(request,a,b,{2,1},0,0,before,after,out)!=S::HOLD||
 out.instruments.equilibrium.count!=7)return 4;
 request.work_budget=7;request.base.after=input(2,630,1250);
 P::Thermal diagnostic{};
 if(P::thermal(request.base.after,diagnostic)!=S::HOLD||diagnostic.within||
 !P::O::equal(diagnostic.A,{126,125})||
 B::preview(request,a,b,{2,1},0,0,before,after,out)!=S::HOLD||
 out.instruments.input.base.after.key.elapsed_ms!=500)return 5;
 return 0;
}
