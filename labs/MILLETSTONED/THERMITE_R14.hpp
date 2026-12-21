#pragma once
// SPDX-License-Identifier: 0BSD
#include "EVAPORATIVE_HOMEOSTASIS_R13.hpp"
namespace milletstoned::lot25 {
namespace F=lot22;
using U=unsigned long long;
inline constexpr U LIMIT=1000000000ULL;
enum class Domain:long long {ROLLAPONGO=1,LOTTERIA=2,AQUAPHORE=3,HOMEOSTASIS=4,COREAOAOAOA=5};
constexpr bool fuse(F::Model& out){
 F::Head p[5]{},q[5]{};
 for(unsigned i=0;i<5;++i){p[i]={i+1,F::Polarity::p,true,static_cast<long long>(i+1)};q[i]={i+1,F::Polarity::q,true,static_cast<long long>(i+1)};}
 return F::fuse(p,q,out)&&F::qualified(out);
}
constexpr bool domains(const F::Model& m){
 if(!F::qualified(m))return false;
 for(unsigned i=0;i<5;++i)if(m.stars[i].p.payload!=static_cast<long long>(i+1)||m.stars[i].q.payload!=static_cast<long long>(i+1))return false;
 return true;
}
struct Ratio {U n{},d{1};};
struct Equilibrium {bool ab{},bc{},ac{};};
constexpr bool temperature(U t){return t>0&&t<=LIMIT;}
constexpr bool zeroth(U a,U b,U c,Equilibrium& out){
 if(!temperature(a)||!temperature(b)||!temperature(c))return false;
 out={a==b,b==c,a==c};return true;
}
// Closed system, signed internal energy change, heat in and work out.
constexpr bool first(U heat_in,U work_out,long long change){
 return heat_in<=LIMIT&&work_out<=LIMIT&&change==static_cast<long long>(heat_in)-static_cast<long long>(work_out);
}
enum class Mode {engine,refrigerator};
// Steady cyclic two-reservoir device. Temperatures in millikelvin;
// energy quantities in one common integer unit (mJ).
struct Request {Mode mode{};U cold_mk{},hot_mk{},cold_mj{},hot_mj{},work_mj{};};
struct Result {Ratio performance{},carnot{},entropy_mj_per_mk{};};
constexpr bool bounded(const Request& r){
 return (r.mode==Mode::engine||r.mode==Mode::refrigerator)&&temperature(r.cold_mk)&&temperature(r.hot_mk)&&r.hot_mk>r.cold_mk&&
 r.cold_mj<=LIMIT&&r.hot_mj<=LIMIT&&r.work_mj>0&&r.work_mj<=LIMIT&&r.hot_mj>0;
}
// Third-law boundary guard, not a microscopic entropy model or proof.
constexpr bool third(U t){return temperature(t);}
constexpr bool calci(const Request& r,Result& out){
 if(!bounded(r)||!third(r.cold_mk)||!third(r.hot_mk)||r.hot_mj!=r.cold_mj+r.work_mj)return false;
 const bool engine=r.mode==Mode::engine;
 const U a=r.hot_mj*r.cold_mk,b=r.cold_mj*r.hot_mk;
 if(engine?b<a:a<b)return false;
 Result z{};
 z.performance=engine?Ratio{r.work_mj,r.hot_mj}:Ratio{r.cold_mj,r.work_mj};
 z.carnot=engine?Ratio{r.hot_mk-r.cold_mk,r.hot_mk}:Ratio{r.cold_mk,r.hot_mk-r.cold_mk};
 z.entropy_mj_per_mk={engine?b-a:a-b,r.hot_mk*r.cold_mk};
 out=z;return true;
}
// Independent cross-product Carnot check and signed conservation.
constexpr bool calcu(const Request& r,const Result& z){
 if(!bounded(r)||!z.performance.d||!z.carnot.d||!z.entropy_mj_per_mk.d||
 r.hot_mj<r.cold_mj||r.hot_mj-r.cold_mj!=r.work_mj)return false;
 const bool engine=r.mode==Mode::engine;
 const U dt=r.hot_mk-r.cold_mk;
 if(engine?r.work_mj*r.hot_mk>r.hot_mj*dt:r.cold_mj*dt>r.work_mj*r.cold_mk)return false;
 const long long entropy=engine?
 static_cast<long long>(r.cold_mj*r.hot_mk)-static_cast<long long>(r.hot_mj*r.cold_mk):
 static_cast<long long>(r.hot_mj*r.cold_mk)-static_cast<long long>(r.cold_mj*r.hot_mk);
 return entropy>=0&&z.entropy_mj_per_mk.n==static_cast<U>(entropy)&&z.entropy_mj_per_mk.d==r.hot_mk*r.cold_mk&&
 z.performance.n==(engine?r.work_mj:r.cold_mj)&&z.performance.d==(engine?r.hot_mj:r.work_mj)&&
 z.carnot.n==(engine?dt:r.cold_mk)&&z.carnot.d==(engine?r.hot_mk:dt);
}
constexpr bool calculate(const F::Model& m,const Request& r,Result& out){
 Result z{};if(!domains(m)||!calci(r,z)||!calcu(r,z))return false;out=z;return true;
}
// Separate evaporative route: Carnot refrigeration COP is not applied here.
constexpr bool evaporative(const F::Model& m,const lot24::Request& r,lot24::State& s){
 return domains(m)&&lot24::cycle(m,r,s);
}
inline constexpr bool RELEASE_HOLD=true;
// THERMITE is a calculator name only; no chemical or hardware interfaces.
}
