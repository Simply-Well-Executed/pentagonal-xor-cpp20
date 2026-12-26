#pragma once
// SPDX-License-Identifier: 0BSD
#include "THERMITE_ORACLE_R15.hpp"
namespace milletstoned::lot26 {
// Explicit synthetic property fixtures only. No measured property database.
// Temperature mK, cp mJ/(g K), latent mJ/mg; pressure and phase are explicit.
enum class Phase {liquid,vapor};
struct Property {U temp_mk{},pressure_pa{},cp_mj_per_gk{},latent_mj_per_mg{};Phase phase{};};
inline constexpr Property SYNTHETIC_TABLE[]={
 {290000,101325,4200,2450,Phase::liquid},
 {300000,101325,4200,2450,Phase::liquid},
 {310000,101325,4200,2450,Phase::liquid}
};
inline constexpr bool PROPERTY_TABLE_QUALIFIED=false;
template<unsigned N> constexpr bool lookup(const Property (&table)[N],U t,U p,Phase phase,Property& out){
 if(!t||!p||(phase!=Phase::liquid&&phase!=Phase::vapor))return false;
 unsigned matches=0;Property z{};
 for(unsigned i=0;i<N;++i){
 const auto& v=table[i];
 if(v.temp_mk==t&&v.pressure_pa==p&&v.phase==phase){
 if(!v.cp_mj_per_gk)return false;z=v;++matches;
 }}
 if(matches!=1)return false;out=z;return true;
}
// Passive heat transfer from hot to cold. Conductance in mW/K;
// duration in ms; returned exact upper bound in mJ. No material assumption.
struct Transfer {U hot_mk{},cold_mk{},conductance_mw_per_k{},duration_ms{};};
constexpr bool heat_bound(const Transfer& t,T::Ratio& out){
 if(!T::temperature(t.hot_mk)||!T::temperature(t.cold_mk)||t.hot_mk<t.cold_mk||
 t.conductance_mw_per_k>T::LIMIT||t.duration_ms>T::LIMIT)return false;
 U n{},q{};
 if(!product(t.hot_mk-t.cold_mk,t.conductance_mw_per_k,n)||!product(n,t.duration_ms,q))return false;
 return reduce({q,1000000},out);
}
constexpr bool heat_allowed(const Transfer& t,U heat_mj){
 T::Ratio bound{};int c=0;
 return heat_bound(t,bound)&&compare({heat_mj,1},bound,c)&&c<=0;
}
}
