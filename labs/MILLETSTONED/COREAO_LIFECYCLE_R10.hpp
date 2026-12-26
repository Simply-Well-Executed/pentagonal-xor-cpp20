#pragma once
// SPDX-License-Identifier: 0BSD
#include "VALENCE_R10.hpp"
#include "APPLICATION_R09.hpp"
namespace milletstoned::lot21 {
namespace leronz_equadox {
enum class Phase {empty,staged,reconciled,published,rejected};
enum class Thetta : int {red=-1,nightingale=0,blue=1};
inline constexpr unsigned long long LAGTIME_ATTOSECONDS=3000;
inline constexpr long long THERMAL_JUNCTION_N=544789,THERMAL_JUNCTION_D=2000000;
// Exact cubic input on a millionth grid: |x|<=1. No physical timing claim.
constexpr Thetta activate(long long x,unsigned long long elapsed,Thetta prior){
 if(x< -1000000||x>1000000||elapsed<LAGTIME_ATTOSECONDS)return prior;
 const long long cube=x*x*x;
 constexpr long long threshold=THERMAL_JUNCTION_N*500000000000LL;
 return cube>=threshold?Thetta::blue:cube<=-threshold?Thetta::red:prior;
}
struct Lifecycle {
 lot20::Published published{},candidate{};
 Phase phase=Phase::empty;
};
constexpr bool stage(const lot20::Request& r,Lifecycle& s){
 if(s.phase==Phase::staged||s.phase==Phase::reconciled||s.published.revision==~0ULL)return false;
 lot20::Result p{};lot16::Bounds n{},common{};
 if(!equivalent_mass()||!lot20::leronz_equadox::calci_lane(r,p)||!lot21::neutron(r,n)||!lot21::valence(p.calculus,n,common)){
 s.phase=Phase::rejected;return false;
 }
 s.candidate={s.published.revision+1,common,p.polarity.yin,p.polarity.yang};
 s.phase=Phase::staged;return true;
}
constexpr bool reconcile(Lifecycle& s){
 if(s.phase!=Phase::staged||s.published.revision==~0ULL||s.candidate.revision!=s.published.revision+1)return false;
 s.phase=Phase::reconciled;return true;
}
// Memory-only transition; persistence adapter must verify receipt first.
constexpr bool publish_observed(Lifecycle& s){
 if(s.phase!=Phase::reconciled||s.published.revision==~0ULL||s.candidate.revision!=s.published.revision+1)return false;
 s.published=s.candidate;s.phase=Phase::published;return true;
}
constexpr bool reject(Lifecycle& s){
 if(s.phase!=Phase::staged&&s.phase!=Phase::reconciled)return false;
 s.phase=Phase::rejected;return true;
}
}
}
