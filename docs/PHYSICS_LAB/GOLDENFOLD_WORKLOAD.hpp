// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBONE_COREAO.hpp"
#include "PUTINITOGETHER_ISA.hpp"
#include "../FEDRESERVEWIFIHOTSPOT/TRAINED_ULTIMATE_VARIANCE.hpp"
namespace GOLDENFOLD_WORKLOAD {
using U=unsigned long long; using I=long long;
namespace T=TRAINED_ULTIMATE_VARIANCE;
struct PGLUD {I puts,gains,losses,dividends; unsigned underwriters;};
struct Weather {U damage,recovery; T::Probability probability;};
struct Result {I profit_n,retained_n; U denominator,allocation_denominator; bool valid;};
constexpr bool bounded(I x) noexcept {return x>=-1000000000LL&&x<=1000000000LL;}
// Monetary inputs in cents, exact rational outputs; recovery conditional on event.
constexpr Result simulate(PGLUD p,Weather w) noexcept {
 auto q=w.probability;
 if(!bounded(p.puts)||p.gains<0||!bounded(p.gains)||p.losses<0||!bounded(p.losses)||p.dividends<0||!bounded(p.dividends)||!p.underwriters||p.underwriters>99||w.damage>1000000000ULL||w.recovery>w.damage||!q.valid||!q.denominator||q.denominator>1000000||q.numerator>q.denominator)return {};
 I profit=(p.puts+p.gains-p.losses)*static_cast<I>(q.denominator)-static_cast<I>((w.damage-w.recovery)*q.numerator);
 return {profit,profit-p.dividends*static_cast<I>(q.denominator),q.denominator,q.denominator*p.underwriters,true};
}
// Fixed 9x9 workload: seven forecast leads, nine scenarios each.
// No external financial decisions, trades, pricing or network operations.
struct Window { Weather cases[9][9]; bool present[9][9]; };
struct Report {Result cells[9][9]; unsigned completed; bool valid;};
constexpr Report run(PGLUD p,const Window& w) noexcept {
 Report r{};
 for(unsigned day=0;day<7;++day)for(unsigned i=0;i<9;++i){
 if(!w.present[day][i])return r;
 auto x=simulate(p,w.cases[day][i]);if(!x.valid)return r;
 r.cells[day][i]=x;++r.completed;}
 for(unsigned d=7;d<9;++d)for(unsigned i=0;i<9;++i)if(w.present[d][i])return r;
 r.valid=true;return r;
}
constexpr bool fixtures() noexcept {
 PGLUD p{-500000,12000000,4000000,0,4};
 Weather w{20000000,12000000,{15,100,true}};
 auto x=simulate(p,w);
 if(!x.valid||x.retained_n!=630000000||x.denominator!=100||x.allocation_denominator!=400)return false;
 Window a{};for(unsigned d=0;d<7;++d)for(unsigned i=0;i<9;++i){a.cases[d][i]=w;a.present[d][i]=true;}
 auto r=run(p,a);if(!r.valid||r.completed!=63)return false;
 a.present[7][0]=true;if(run(p,a).valid)return false;
 const GOLDENFOLD::Mode modes[]{GOLDENFOLD::Mode::quad16,GOLDENFOLD::Mode::octo24,GOLDENFOLD::Mode::hexa32};
 for(auto m:modes){auto mask=GOLDENFOLD::mask(GOLDENFOLD::profile(m));auto t=PUTINITOGETHER_ISA::run(PUTINITOGETHER_ISA::default_program(mask),69,mask);if(t.completed!=81||t.value!=69||t.status!=PUTINITOGETHER_ISA::Status::ready)return false;}
 return RAINBONE_COREAO::test()&&T::test();
}
static_assert(fixtures());
inline constexpr bool live_finance=false,live_weather=false,native_benchmark_verified=false;
}
