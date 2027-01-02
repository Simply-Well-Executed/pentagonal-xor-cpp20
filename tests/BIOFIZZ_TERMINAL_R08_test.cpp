/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TERMINAL_XX_R08.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace T=GLONASS::FLOMOTION_TERMINAL_R08;
namespace B=GLONASS::BIOFIZZ::TERMINAL_XX_R08;
namespace P=T::P;
using S=T::Status;
constexpr T::N::Input fixture() noexcept {
 return {1,2,3,2,{{0,0,0}},{{3,0,0}},1,3,{{25,{}}}};
}
constexpr bool boundary() noexcept {
 T::N::Report n{};T::Alpine a{};T::U t{},c{};
 if(T::N::evaluate(fixture(),n)!=S::PASS||!T::alpine(n,411,a)||
 a.zero_ms!=412||a.threshold_ms!=275||a.ticks!=413||
 a.query_velocity_n[0]!=3||a.before_zero_squared!=9||
 a.terminal_displacement_n[0]!=509232||
 !T::T::locate(18,412,t,c)||t!=275)return false;
 T::T::Sample prev{},stop{};
 return T::T::sample(n.final,412,411,prev)&&!prev.zero_energy&&
 P::O::equal(prev.energy_scale,{1,169744})&&
 T::T::sample(n.final,412,412,stop)&&stop.zero_energy;
}
static_assert(boundary());
int main(){
 if(!boundary())return 1;
 T::N::Report n{};T::Report z{};
 if(T::N::evaluate(fixture(),n)!=S::PASS||T::forecast(n,{411,7},z)!=S::PASS||
 !z.reconciled||z.supine.zero_ms!=412||z.absolute_zero_ms!=437||
 z.supine.first_at_or_below_nj_ms!=275||z.before_zero.zero_energy||
 !P::O::equal(z.supine.terminal.displacement_um[0].magnitude,{618,1})||
 z.pi.equal_pi||z.pi.error.lo<=0||z.pi.reference.rounded!=314159||
 z.pi.candidate_rounded!=317890)return 2;
 if(T::forecast(n,{413,7},z)!=S::REJECTED||z.absolute_zero_ms!=437)return 3;
 auto bad=n;bad.final.velocity_mm_s.x[0]++;
 if(T::forecast(bad,{411,7},z)!=S::HOLD||z.absolute_zero_ms!=437)return 4;
 // Extreme signed vector grid and separate direct threshold comparisons.
 const T::I masses[]={1,2,100000},xs[]={-100000,-3,0,3,100000},ys[]={-100000,0,100000};
 for(auto m:masses)for(auto x:xs)for(auto y:ys)for(auto w:ys){
  auto f=fixture();f.mass_g=m;f.velocity_mm_s={{x,y,w}};
  T::Alpine a{};T::U t{},c{};
  if(T::N::evaluate(f,n)!=S::PASS||!T::alpine(n,411,a)||
   !T::T::locate(static_cast<T::U>(n.final.twice_energy_nj),412,t,c)||t!=a.threshold_ms||
   a.zero_ms!=(x||y||w?412ULL:0ULL)||a.before_zero_velocity_n[0]!=x)return 5;
 }
 const B::B::B::E::Input matrix{1,2,3,3,{{1,2,3},{0,1,4},{5,6,0}}};
 const B::B::X::Request req{{{{1,2,1,470},{300000,290000,200,470},1250,3},
 {{1,2,2,500},{300000,290000,200,500},1250,3},100,7,9,55},7,630};
 const auto a=P::F::fixture_frame(false),b=P::F::fixture_frame(true);
 const B::B::Geometry::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 B::Preview out{};
 if(B::preview({412,7},fixture(),matrix,req,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.terminal.supine.zero_ms!=412||!out.terminal.reconciled||
 out.prior.prior.exchange.determinant!=1)return 6;
 if(B::preview({413,7},fixture(),matrix,req,a,b,{2,1},0,0,before,after,out)!=S::REJECTED||
 out.terminal.supine.zero_ms!=412)return 7;
 return 0;
}
