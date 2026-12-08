// SPDX-License-Identifier: 0BSD
#pragma once
#include "../../shared/PENTALONGA.hpp"
namespace ECONOMY_COREAO {
using I=long long; using U=unsigned long long;
inline constexpr I limit=1000000000000000LL;
enum class State:unsigned char { unknown, synthetic, observed };
struct Evidence { U receipt,period,scope,currency; State state; };
constexpr bool admitted(Evidence e) noexcept {
 return e.receipt&&e.period&&e.scope&&e.currency&&
 (e.state==State::synthetic||e.state==State::observed);
}
constexpr bool same(Evidence a,Evidence b) noexcept {
 return a.period==b.period&&a.scope==b.scope&&a.currency==b.currency&&a.state==b.state;
}
constexpr bool bounded(I n) noexcept {return n>=0&&n<=limit;}
struct Amount {I cents; Evidence evidence;};
constexpr bool valid(Amount a) noexcept {return bounded(a.cents)&&admitted(a.evidence);}
namespace HOUSEHOLD {
struct Input {Amount opening,income,financing,housing,principal,interest,essentials,other;};
struct Result {I closing;bool valid;};
constexpr Result reconcile(Input x) noexcept {
 const Amount rows[]{x.opening,x.income,x.financing,x.housing,x.principal,x.interest,x.essentials,x.other};
 for(unsigned i=0;i<8;++i) {
  if(!valid(rows[i])||!same(rows[0].evidence,rows[i].evidence))return {};
  for(unsigned j=0;j<i;++j)if(rows[i].evidence.receipt==rows[j].evidence.receipt)return {};
 }
 return {x.opening.cents+x.income.cents+x.financing.cents-x.housing.cents-x.principal.cents-x.interest.cents-x.essentials.cents-x.other.cents,true};
}
}
namespace FRAUD {
struct Input {Amount want,got,renttoloan,airgap;};
struct Witness {I core,yin,yang,airgap,remaining,balance,objective_vs_cost;bool valid;};
constexpr Witness COREAO(Input x) noexcept {
 const Amount rows[]{x.want,x.got,x.renttoloan,x.airgap};
 for(unsigned i=0;i<4;++i) {
  if(!valid(rows[i])||!same(rows[0].evidence,rows[i].evidence))return {};
  for(unsigned j=0;j<i;++j)if(rows[i].evidence.receipt==rows[j].evidence.receipt)return {};
 }
 const I remaining=x.got.cents-x.renttoloan.cents;
 return {x.want.cents,x.want.cents-x.got.cents,x.renttoloan.cents,x.airgap.cents,
 remaining,remaining-x.airgap.cents,x.want.cents-x.renttoloan.cents-x.airgap.cents,true};
}
// Name denotes discrepancy witness, never a legal finding or intent inference.
}
namespace PENTALONGO {
struct Signed {bool negative;PENTALONGA::EXACT magnitude;};
constexpr Signed split(I x) noexcept {
 const U m=x<0?0ULL-static_cast<U>(x):static_cast<U>(x);
 return {x<0,PENTALONGA::DECOMPOSE(m)};
}
constexpr bool join(Signed s,I& out) noexcept {
 U m=0;
 if(!PENTALONGA::RECONSTRUCT(s.magnitude,m)||m>9223372036854775808ULL||
 (s.negative&&m==0)||(!s.negative&&m>9223372036854775807ULL))return false;
 if(s.negative&&m==9223372036854775808ULL)out=(-9223372036854775807LL-1LL);
 else out=s.negative?-static_cast<I>(m):static_cast<I>(m);
 return true;
}
}
namespace PENTALONGAZE {
constexpr bool witness(I x) noexcept {
 I y=0;return PENTALONGO::join(PENTALONGO::split(x),y)&&x==y;
}
}
namespace RENTTOLOAN {
struct Settlement {Amount proceeds,costs,secured_claim;};
struct Result {I surplus,deficiency;bool valid;};
constexpr Result reconcile(Settlement s) noexcept {
 if(!valid(s.proceeds)||!valid(s.costs)||!valid(s.secured_claim)||
 !same(s.proceeds.evidence,s.costs.evidence)||!same(s.proceeds.evidence,s.secured_claim.evidence)||
 s.proceeds.evidence.receipt==s.costs.evidence.receipt||
 s.proceeds.evidence.receipt==s.secured_claim.evidence.receipt||
 s.costs.evidence.receipt==s.secured_claim.evidence.receipt)return {};
 const I n=s.proceeds.cents-s.costs.cents-s.secured_claim.cents;
 return {n>0?n:0,n<0?-n:0,true};
}
// Simplified arithmetic only; not legal entitlement or priority adjudication.
}
namespace COURTS {
enum class LawVersion:unsigned char {unknown,act1898,chandler1938,code1978,current};
constexpr bool filing_chapter(LawVersion v,unsigned c) noexcept {
 return v==LawVersion::current&&(c==7||c==9||c==11||c==12||c==13||c==15);
}
}
namespace COMMON_LAW_PROPERTY {
struct Journey {U person,vehicle,receipt;unsigned begin,end;};
constexpr bool conflict(Journey a,Journey b) noexcept {
 return a.vehicle&&a.vehicle==b.vehicle&&a.begin<b.end&&b.begin<a.end;
}
template<unsigned N> constexpr bool schedule(const Journey (&rows)[N]) noexcept {
 for(unsigned i=0;i<N;++i){
  if(!rows[i].person||!rows[i].vehicle||!rows[i].receipt||rows[i].begin>=rows[i].end||rows[i].end>1440)return false;
  for(unsigned j=0;j<i;++j)if(conflict(rows[i],rows[j])||rows[i].receipt==rows[j].receipt||
   (rows[i].person==rows[j].person&&rows[i].begin<rows[j].end&&rows[j].begin<rows[i].end))return false;
 }return true;
}
// Exclusive vehicle reservations only; shared rides require a separate adapter.
}
namespace AMERICAN_DREAM {
struct Target {Amount want;};
}
namespace CALIFORNIA_DREAMING {
struct Observation {Amount got;};
}
namespace GAME_THEORIES_BRIDGE {
struct Feasibility {I balance;bool valid;bool exit_preserved;};
constexpr Feasibility preserve(FRAUD::Witness w) noexcept {return {w.balance,w.valid,true};}
}
namespace validation {
constexpr Amount a(I n,U id) noexcept {return {n,{id,1,1,1,State::synthetic}};}
inline constexpr auto ca=FRAUD::COREAO({a(11162800,1),a(6996480,2),a(5802000,3),a(5360800,4)});
static_assert(ca.valid&&ca.yin==4166320&&ca.balance==-4166320&&ca.objective_vs_cost==0);
static_assert(!FRAUD::COREAO({a(1,1),a(1,1),a(1,3),a(1,4)}).valid);
static_assert(!FRAUD::COREAO({a(-1,1),a(1,2),a(1,3),a(1,4)}).valid);
static_assert(PENTALONGAZE::witness(-9223372036854775807LL-1LL));
static_assert(PENTALONGAZE::witness(9223372036854775807LL));
static_assert(PENTALONGAZE::witness(-4)&&PENTALONGAZE::witness(0));
static_assert(RENTTOLOAN::reconcile({a(100,1),a(10,2),a(70,3)}).surplus==20);
static_assert(RENTTOLOAN::reconcile({a(100,1),a(10,2),a(120,3)}).deficiency==30);
static_assert(COURTS::filing_chapter(COURTS::LawVersion::current,11));
static_assert(!COURTS::filing_chapter(COURTS::LawVersion::current,10));
inline constexpr COMMON_LAW_PROPERTY::Journey trips[]{{1,1,1,480,540},{2,1,2,540,600}};
static_assert(COMMON_LAW_PROPERTY::schedule(trips));
inline constexpr COMMON_LAW_PROPERTY::Journey clash[]{{1,1,1,480,540},{2,1,2,500,600}};
static_assert(!COMMON_LAW_PROPERTY::schedule(clash));
static_assert(GAME_THEORIES_BRIDGE::preserve(ca).exit_preserved);
}

// GLONASS fiscal crosswalk: counts cannot silently change unit or scope.
namespace INCONVENIENTVAR {
 enum class Unit:unsigned char {unknown,person,individual_return,household,trust_return,voucher,cents};
 enum class Operation:unsigned char {unknown,observation,calculation,estimation,simulation,forecast,validation};
 struct Count {U value,receipt,period,scope;Unit unit;Operation operation;};
 constexpr bool admissible(Count c) noexcept {
  return c.receipt&&c.period&&c.scope&&c.unit>Unit::unknown&&c.unit<=Unit::cents&&
   c.operation>=Operation::observation&&c.operation<=Operation::validation;
 }
 struct Ratio {U numerator,denominator;Operation operation;bool valid;};
 // Return density is a ratio of unlike units, not a population fraction.
 constexpr Ratio return_density(Count returns,Count population) noexcept {
  if(!admissible(returns)||!admissible(population)||returns.unit!=Unit::individual_return||
   population.unit!=Unit::person||!population.value||returns.period!=population.period||
   returns.scope!=population.scope||returns.receipt==population.receipt||
   returns.operation!=Operation::observation||population.operation!=Operation::observation)return {};
  return {returns.value,population.value,Operation::calculation,true};
 }
 // Partition requires an externally validated crosswalk, not just two counts.
 struct Crosswalk {U receipt;bool same_universe,subset_verified,unique_persons;};
 struct Residual {U value;Operation operation;bool valid;};
 constexpr Residual residual(Count whole,Count part,Crosswalk w) noexcept {
  if(!admissible(whole)||!admissible(part)||whole.unit!=Unit::person||part.unit!=Unit::person||
   whole.period!=part.period||whole.scope!=part.scope||whole.receipt==part.receipt||
   whole.operation!=Operation::observation||part.operation!=Operation::observation||
   !w.receipt||w.receipt==whole.receipt||w.receipt==part.receipt||
   !w.same_universe||!w.subset_verified||!w.unique_persons||part.value>whole.value)return {};
  return {whole.value-part.value,Operation::calculation,true};
 }
 inline constexpr bool crosswalk_independently_authenticated=false;
 inline constexpr bool forecast_calibrated=false;
 namespace validation {
  inline constexpr Count population{100,1,1,1,Unit::person,Operation::observation};
  inline constexpr Count returns{48,2,1,1,Unit::individual_return,Operation::observation};
  inline constexpr Count people{60,2,1,1,Unit::person,Operation::observation};
  static_assert(return_density(returns,population).valid);
  static_assert(!residual(population,returns,{3,true,true,true}).valid);
  static_assert(!residual(population,people,{3,true,false,true}).valid);
  static_assert(residual(population,people,{3,true,true,true}).value==40);
 }
}

namespace GLONASS {
 namespace INTEGRITY_I {
  // Integral Integration Interventionless Integrity I.
  // Pure routing decision; no I/O, mutation of evidence or automatic release.
  enum class Route:unsigned char {alonz,advance,complete,review};
  enum class Finding:unsigned char {unknown,consistent,missing,conflict};
  inline constexpr unsigned return_budget=5;
  struct Checkpoint {U protocol,source_revision;unsigned returns;};
  struct Witness {U protocol,source_revision,receipt;Finding finding;bool outstanding;};
  struct Decision {Checkpoint next;Route route;};
  constexpr Decision route(Checkpoint c,Witness w) noexcept {
   if(!c.protocol||!c.source_revision||c.returns>return_budget||
      !w.receipt||w.protocol!=c.protocol||w.source_revision!=c.source_revision)
    return {c,Route::review};
   if(w.finding==Finding::consistent)
    return {c,w.outstanding?Route::advance:Route::complete};
   if(w.finding!=Finding::missing&&w.finding!=Finding::conflict&&w.finding!=Finding::unknown)
    return {c,Route::review};
   if(c.returns==return_budget)return {c,Route::review};
   ++c.returns;return {c,Route::alonz};
  }
  // I = SHUT = 1 = CLOSED; O = OPEN = 0 = CONTINUE.
  enum class Circuit:unsigned char {O=0,I=1};
  struct Cycle {Checkpoint checkpoint;Circuit integrity;U parent_protocol,closure_receipt;};
  struct CycleDecision {Cycle next;Route route;};
  constexpr CycleDecision evaluate(Cycle c,Witness w) noexcept {
   if(c.integrity!=Circuit::O||c.closure_receipt)return {c,Route::review};
   const auto d=route(c.checkpoint,w);
   c.checkpoint=d.next;
   if(d.route==Route::complete){c.integrity=Circuit::I;c.closure_receipt=w.receipt;}
   return {c,d.route};
  }
  struct Restart {Cycle next;bool valid;};
  // Fresh retrieval receipt and protocol identity required. Same source
  // revision is permitted if independently retrieved again.
  constexpr Restart begin_again(Cycle closed,U protocol,U revision,U retrieval_receipt) noexcept {
   if(closed.integrity!=Circuit::I||!closed.closure_receipt||
      !closed.checkpoint.protocol||!closed.checkpoint.source_revision||
      closed.checkpoint.returns>return_budget||
      !protocol||protocol==closed.checkpoint.protocol||protocol==closed.parent_protocol||
      !revision||!retrieval_receipt||retrieval_receipt==closed.closure_receipt)return {};
   return {{{protocol,revision,0},Circuit::O,closed.checkpoint.protocol,0},true};
  }
  inline constexpr Cycle initial{{1,2,0},Circuit::O,0,0};
  inline constexpr auto closed_cycle=evaluate(initial,{1,2,3,Finding::consistent,false});
  static_assert(static_cast<unsigned>(Circuit::I)==1&&static_cast<unsigned>(Circuit::O)==0);
  static_assert(closed_cycle.next.integrity==Circuit::I);
  static_assert(evaluate(closed_cycle.next,{1,2,4,Finding::missing,true}).route==Route::review);
  static_assert(!begin_again(closed_cycle.next,1,2,4).valid);
  static_assert(!begin_again(closed_cycle.next,5,2,3).valid);
  inline constexpr auto restarted=begin_again(closed_cycle.next,5,2,4);
  static_assert(restarted.valid&&restarted.next.integrity==Circuit::O&&restarted.next.parent_protocol==1);
  static_assert(evaluate(restarted.next,{1,2,3,Finding::consistent,false}).route==Route::review);
  // Completion means routing obligations closed, not empirical qualification.
  static_assert(route({1,2,0},{1,2,3,Finding::missing,true}).route==Route::alonz);
  static_assert(route({1,2,0},{1,2,3,Finding::missing,true}).next.returns==1);
  static_assert(route({1,2,5},{1,2,3,Finding::conflict,true}).route==Route::review);
  static_assert(route({1,2,0},{1,9,3,Finding::consistent,false}).route==Route::review);
  static_assert(route({1,2,0},{1,2,3,Finding::consistent,true}).route==Route::advance);
  static_assert(route({1,2,0},{1,2,3,Finding::consistent,false}).route==Route::complete);
 }
 namespace POPULATION_SWING {
  enum class Membership:unsigned char {unknown,no,yes};
  struct Person {
   Membership medicare,medicaid,snap,housing,public_school,charter,magnet;
  };
  constexpr bool valid(Person p) noexcept {
   const Membership fields[]{p.medicare,p.medicaid,p.snap,p.housing,p.public_school,p.charter,p.magnet};
   for(auto f:fields)if(f>Membership::yes)return false;
   return !(p.public_school==Membership::no&&
     (p.charter==Membership::yes||p.magnet==Membership::yes));
  }
  // Multiple memberships are permitted; unknown is not a negative observation.
  static_assert(valid({Membership::yes,Membership::yes,Membership::yes,Membership::yes,
   Membership::unknown,Membership::unknown,Membership::unknown}));
  static_assert(!valid({Membership::unknown,Membership::unknown,Membership::unknown,
   Membership::unknown,Membership::no,Membership::yes,Membership::unknown}));
  inline constexpr bool empirical_overlap_established=false;
 }
}
inline constexpr bool native_verified=false, empirical_qualified=false;
}
