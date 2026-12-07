// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBONE_PRACTUM.hpp"
#include "THAILONGAZE_0403.hpp"
namespace RAINBONE_INTEGRATION {
using RAINBONE::U;using RAINBONE::I;
namespace S=VERTEX_SENSITIVITY_EXT;
namespace G=RAINBONE_M6_M7;
enum class Status {hold,ready,invalid};
struct GOLD {U source,cycle,location,receipt,issued,cutoff,protocol;bool normalized,authorized;};
constexpr bool admit(GOLD g) noexcept {return g.source&&g.cycle&&g.location&&g.receipt&&g.issued&&g.protocol&&g.issued<=g.cutoff&&g.normalized&&g.authorized;}
struct Variance {I sum;U squares,count,numerator,denominator;bool valid;};
// E[X^2]-E[X]^2, exact population variance in squared input units.
// Bound each coordinate to 1e8 so n*sum(x^2) fits U64 for nine members.
constexpr Variance variance(const RAINBONE::VEC96969696969NA& v,unsigned day,RAINBONE::Field field) noexcept {
 auto r=RAINBONE::range(v,day,field);if(!r.valid)return {};
 unsigned f=static_cast<unsigned>(field);U ss=0;
 for(unsigned i=0;i<r.count;++i){I x=v.days[day][i].value[f];if(x< -100000000LL||x>100000000LL)return {};ss+=static_cast<U>(x*x);}
 U sum2=static_cast<U>(r.sum*r.sum),n=r.count;
 if(n*ss<sum2)return {};
 return {r.sum,ss,n,n*ss-sum2,n*n,true};
}
struct DiagnosticsInput {VERTEX_SENSITIVITY::Rational normalized;S::XYZ lorenz;S::XY henon;S::R sigma,rho,beta,a,b,x,delta,dt,increment,mu,omega;bool increment_present;};
struct Diagnostics {RAINBONE::Sensitivity maps;S::XYZ flow;S::XY trajectory;S::R noise,saddle,transcritical,pitchfork;S::XY hopf;bool complete;};
constexpr Diagnostics diagnostics(DiagnosticsInput i) noexcept {
 auto m=RAINBONE::probe(i.normalized);
 auto l=S::lorenz(i.lorenz,i.sigma,i.rho,i.beta);
 auto h=S::henon(i.henon,i.a,i.b);
 auto n=i.increment_present&&S::bounded(i.dt)&&i.dt.n>0?S::noise_step(i.x,i.delta,i.dt,i.increment):S::R{};
 auto a=S::form(S::Form::saddle_node,i.x,i.mu),b=S::form(S::Form::transcritical,i.x,i.mu),c=S::form(S::Form::pitchfork,i.x,i.mu);
 auto p=S::hopf(i.henon,i.mu,i.omega);
 return {m,l,h,n,a,b,c,p,m.valid&&l.x.valid&&l.y.valid&&l.z.valid&&h.x.valid&&h.y.valid&&n.valid&&a.valid&&b.valid&&c.valid&&p.x.valid&&p.y.valid};
}
// Weather probability comes ONLY from caller-supplied calibrated forecast.
// Strategic payoff model reused without its synthetic economic probabilities.
struct Decision {I a,b;unsigned probability_bp;bool valid;}; // utility numerator / 10000
constexpr Decision decide(GAME_THEORIES::Choice a,GAME_THEORIES::Choice b,unsigned p,bool calibrated) noexcept {
 if(!calibrated||p>10000||static_cast<unsigned>(a)>2||static_cast<unsigned>(b)>2)return {};
 auto dry=GAME_THEORIES::payoff(a,b,false),wet=BRITISH_SUGAR::payoff(a,b,true);
 return {I(dry.a)*(10000-p)+I(wet.a)*p,I(dry.b)*(10000-p)+I(wet.b)*p,p,true};
}
struct COREAO {GOLD gold;G::Match match;Status status;};
constexpr COREAO reconcile(GOLD g,G::Forecast r,G::Forecast w,G::Observation o) noexcept {
 if(!admit(g))return {g,{},Status::hold};
 if(g.source!=r.source||g.location!=r.key.location||g.receipt!=r.receipt||g.issued!=r.issued||g.cutoff!=r.key.cutoff||g.protocol!=r.key.protocol)return {g,{},Status::invalid};
 auto m=G::compare(r,w,o);return {g,m,m.valid?Status::ready:Status::hold};
}
// THAILON pairs one theoretical contract with one computational witness.
struct Pair {unsigned id;U theory_receipt,computation_receipt;bool reference_checked,native_checked;};
constexpr bool qualified(Pair p) noexcept {return p.id<12&&p.theory_receipt&&p.computation_receipt&&p.reference_checked&&p.native_checked;}
constexpr bool fixtures() noexcept {
 RAINBONE::VEC96969696969NA v{};v.counts[0]=2;
 v.days[0][0]={1,1,1,1,1,{280000},{true}};v.days[0][1]={2,1,1,1,1,{282000},{true}};
 auto var=variance(v,0,RAINBONE::Field::temperature_mK);
 using C=GAME_THEORIES::Choice;auto d=decide(C::cooperate,C::cooperate,2500,true);
 if(!var.valid||var.numerator!=4000000||var.denominator!=4||!d.valid||d.a!=32500||decide(C::cooperate,C::cooperate,2500,false).valid)return false;
 DiagnosticsInput i{{1,4,true},{S::make(1),S::make(2),S::make(3)},{S::make(1),S::make(0)},S::make(10),S::make(28),S::make(8,3),S::make(7,5),S::make(3,10),S::make(1),S::make(0),S::make(1,10),S::make(0),S::make(1),S::make(1),true};
 auto diag=diagnostics(i);if(!diag.complete||diag.flow.y.n!=23)return false;
 i.increment_present=false;if(diagnostics(i).complete)return false;
 G::Key k{1,86400,172800,43200,1};G::Forecast r{k,1,40000,1,{280000,303000,true}},w{k,2,41000,2,{281000,305000,true}};G::Observation o{k,3,3,172800,{279000,304000,true}};
 GOLD g{1,1,1,1,40000,43200,1,true,true};
 if(reconcile(g,r,w,o).status!=Status::ready)return false;
 g.receipt=2;return reconcile(g,r,w,o).status==Status::invalid&&!qualified({0,1,2,true,false});
}
static_assert(fixtures());
inline constexpr bool live_verified=false,native_verified=false,day7_skill_verified=false;
// GOLD flags and receipt identifiers are caller assertions, not authentication.
// COREAO ready means structurally matched evidence only, never proven forecast skill.
}
