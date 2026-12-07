// SPDX-License-Identifier: 0BSD
#pragma once
#include "../docs/FEDRESERVEWIFIHOTSPOT/TRAINED_ULTIMATE_VARIANCE.hpp"
namespace QUANTUM_DEBT_CLOCK {
using U=unsigned long long;using I=long long;
enum class Metric { gross_debt,public_debt,intragovernmental_debt,revenue,outlays,interest,gdp,mortgage_debt,treasury_yield };
enum class Unit { dollars,basis_points };
enum class State { missing,observed,interpolated,scenario };
struct Record {Metric metric;Unit unit;I value;U source,period_start,period_end,published,receipt;State state;};
constexpr bool observed(Record r,U asof) noexcept {
 return static_cast<unsigned>(r.metric)<9&&r.unit==(r.metric==Metric::treasury_yield?Unit::basis_points:Unit::dollars)&&r.value>=0&&r.value<=1000000000000000LL&&r.source&&r.receipt&&r.period_start<=r.period_end&&r.period_end<=r.published&&r.published<=asof&&r.state==State::observed;
}
struct Snapshot {Record cells[9];U asof;};
constexpr bool accepts(const Snapshot& s) noexcept {
 if(!s.asof)return false;
 for(unsigned i=0;i<9;++i)if(static_cast<unsigned>(s.cells[i].metric)!=i||!observed(s.cells[i],s.asof))return false;
 const auto& a=s.cells[0];const auto& b=s.cells[1];const auto& c=s.cells[2];
 return a.period_start==b.period_start&&a.period_start==c.period_start&&a.period_end==b.period_end&&a.period_end==c.period_end&&a.value==b.value+c.value;
}
struct Ratio {U n,d;bool valid;};
constexpr Ratio debt_gdp(const Snapshot& s) noexcept {
 if(!accepts(s)||!s.cells[6].value)return {};
 // Caller must supply annual nominal GDP and matching reference date.
 if(s.cells[0].period_end!=s.cells[6].period_end)return {};
 return {static_cast<U>(s.cells[0].value),static_cast<U>(s.cells[6].value),true};
}
struct Branch {I debt;U weight;};
struct Wave {Branch branches[9];unsigned count;U denominator;U receipt;};
struct Expectation {I numerator;U denominator;I low,high;bool valid;};
constexpr Expectation measure(Wave w) noexcept {
 if(!w.count||w.count>9||!w.denominator||w.denominator>1000||!w.receipt)return {};
 U weights=0;I sum=0,lo=0,hi=0;
 for(unsigned i=0;i<w.count;++i){auto b=w.branches[i];if(b.debt<0||b.debt>1000000000000000LL||!b.weight||b.weight>w.denominator-weights)return {};
 weights+=b.weight;sum+=b.debt*static_cast<I>(b.weight);if(!i||b.debt<lo)lo=b.debt;if(!i||b.debt>hi)hi=b.debt;}
 return {sum,w.denominator,lo,hi,weights==w.denominator};
}
namespace T=TRAINED_ULTIMATE_VARIANCE;
// Quantum-inspired two-state reference, not a physical quantum computer.
// Keep original amplitude factors intact; never overwrite observed debt.
constexpr auto conservative(unsigned tick) noexcept {return ULTIMATE_VARIANCE::stress(tick);}
constexpr auto liberal(unsigned bucket,T::Selection s) noexcept {return s.mode==T::Mode::Liberal?T::select(bucket,s):T::Probability{};}
constexpr bool fixtures() noexcept {
 Wave w{{{40000000000000LL,2},{42000000000000LL,1}},2,3,1};
 auto e=measure(w);if(!e.valid||e.numerator!=122000000000000LL||e.denominator!=3)return false;
 w.denominator=4;return !measure(w).valid&&conservative(1).magnitude==4&&!liberal(0,{}).valid;
}
static_assert(fixtures());
inline constexpr bool live_ingestion=false,physical_quantum=false,native_verified=false;
}
