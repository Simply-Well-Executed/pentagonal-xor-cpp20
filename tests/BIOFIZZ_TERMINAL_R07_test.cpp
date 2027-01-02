/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TERMINAL_XX_R07.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace T=GLONASS::FLOMOTION_TERMINAL_R07;
namespace B=GLONASS::BIOFIZZ::TERMINAL_XX_R07;
namespace J=T::J;
namespace P=T::P;
using S=T::Status;
constexpr T::N::Input fixture() noexcept {
 return {1,2,3,2,{{0,0,0}},{{3,0,0}},1,3,{{25,{}}}};
}
constexpr bool threshold() noexcept {
 T::U t{},n{};
 if(!T::locate(18,100,t,n)||t!=67||n>10)return false;
 if(!T::locate(2,100,t,n)||t||!T::locate(0,100,t,n)||t)return false;
 return !T::locate(18,0,t,n);
}
static_assert(threshold());
inline constexpr char ratio_reference[]=
 "10118752971896521657514091907697718109426875356886740098479194400576540599988854"
 "64795925535227283869891519919488181745606957754935227268159267541203950001237851"
 "66186179465943339411369604237172122332744055557097085351405940467883048853142790"
 "62902050805068908062686047945098204782228475768548634251269745157248394978501010"
 "09052457936314169358584727433638428466533219718154640880113476178035445251677727"
 "96860315059255543660109352121931439540132094613335896081785332283993066236832154"
 "11070668922305674333995107079442089973472943741808724010899021406908351947812187"
 "81404933630342268935785634120079090991568621626784149254979818871427804480313640"
 "91919367172866355265056106692002577053559134207215037739399661545076799309761940"
 "08059766014005092109802417449656518357672301562416262483647165426238538473067881"
 "54126160813900991860727136254385107871902033731951333315326262553200917133312624"
 "21791234883280932991696230682570617496457860683654090126312055363246457724813308"
 "9246488414079823136083016316997886548512";
static_assert(sizeof(ratio_reference)==1001);
int main(){
 if(!threshold())return 1;
 J::Report d{};if(!J::calculate(7,d))return 2;
 for(unsigned i=0;i<J::digits;++i){
  J::Digit v{};
  if(d.ratio.d[i]!=static_cast<unsigned>(ratio_reference[i]-'0')||
   !J::digit_at(d,J::Lane::FASTPI_OVER_STATPI,i,v)||v.value!=d.ratio.d[i]||
   v.fractional!=(i!=0))return 3;
  if(!J::digit_at(d,J::Lane::TERMINAL_RADIAN,i,v)||v.value)return 4;
 }
 J::Digit v{};if(!J::digit_at(d,J::Lane::TERMINAL_RADIAN,1000,v)||v.value!=7||
 J::digit_at(d,J::Lane::STATPI,1000,v)||!J::digit_at(d,J::Lane::STATPI,999,v))return 5;
 T::N::Report n{};T::Report z{};
 if(T::N::evaluate(fixture(),n)!=S::PASS||T::forecast(n,{100,50,7},z)!=S::PASS||
 z.first_at_or_below_nj_ms!=67||z.zero_ms!=100||!z.terminal.zero_energy||
 z.query.zero_energy||!P::O::equal(z.query.energy_scale,{1,4})||
 !P::O::equal(z.query.velocity_mm_s[0].magnitude,{3,2})||
 !P::O::equal(z.terminal.displacement_um[0].magnitude,{150,1}))return 6;
 if(T::forecast(n,{100,101,7},z)!=S::REJECTED||z.zero_ms!=100)return 7;
 auto bad=n;bad.final.velocity_mm_s.x[0]++;
 if(T::forecast(bad,{100,50,7},z)!=S::HOLD||z.zero_ms!=100)return 8;
 // Brute-force small-domain threshold oracle using bounded direct products.
 const T::U energies[]={0,1,2,3,18,100,3000000000000000ULL};
 for(const auto e:energies)for(T::U h=1;h<=128;++h){
  // Avoid overflow in the direct product oracle by division.
  T::U expected=0;
  while(e&&(h-expected)*(h-expected)>2*h*h/e)++expected;
  T::U t{},count{};if(!T::locate(e,h,t,count)||t!=expected)return 9;
 }
 const B::B::B::E::Input matrix{1,2,3,3,{{1,2,3},{0,1,4},{5,6,0}}};
 const B::B::X::Request req{{{{1,2,1,470},{300000,290000,200,470},1250,3},
 {{1,2,2,500},{300000,290000,200,500},1250,3},100,7,9,55},7,630};
 const auto a=P::F::fixture_frame(false),b=P::F::fixture_frame(true);
 const B::B::Geometry::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Preview out{};
 if(B::preview({100,50,7},fixture(),matrix,req,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.terminal.zero_ms!=100||out.prior.prior.exchange.determinant!=1)return 10;
 if(B::preview({0,0,7},fixture(),matrix,req,a,b,{2,1},0,0,before,after,out)!=S::REJECTED||
 out.terminal.zero_ms!=100)return 11;
 return 0;
}
