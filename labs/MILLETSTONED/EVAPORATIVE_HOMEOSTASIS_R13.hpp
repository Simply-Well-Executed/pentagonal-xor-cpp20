#pragma once
// SPDX-License-Identifier: 0BSD
#include "ROLLAPONGO_R12.hpp"
namespace milletstoned::lot24 {
using U=unsigned long long;
inline constexpr U LIMIT=1000000000ULL;
inline constexpr U ENERGY_LIMIT=1000000000000000ULL;
// Reference latent heat 2.45 J/mg = 2450 mJ/mg, approximate physical coefficient.
inline constexpr U LATENT_MJ_PER_MG=2450;
struct State {lot23::State water{};U fan_mj{},latent_mj{},air_ml{};};
struct Request {
 U recycle_mg{},evaporate_mg{},fan_mj{},air_ml{},now_as{};
 unsigned humidity_bp{},max_humidity_bp{};
 long long dry_mk{},wet_mk{},target_mk{},outlet_mk{};
 U max_evaporate_mg{}; // externally qualified moisture capacity
 U air_capacity_uj_per_mk{}; // externally supplied effective heat capacity
 bool sensor_valid=true;
};
constexpr bool valid(const State& s){
 return lot23::valid(s.water)&&s.fan_mj<=ENERGY_LIMIT&&s.latent_mj<=ENERGY_LIMIT&&s.air_ml<=ENERGY_LIMIT;
}
constexpr bool eligible(const State& s,const Request& r){
 if(!valid(s)||!r.sensor_valid||r.now_as<s.water.last_as||
 r.now_as-s.water.last_as<lot22::E::LAGTIME_ATTOSECONDS||
 r.humidity_bp>10000||r.max_humidity_bp>10000||r.humidity_bp>r.max_humidity_bp||
 r.dry_mk<0||r.dry_mk>500000||r.wet_mk<0||r.wet_mk>r.dry_mk||
 r.target_mk<r.wet_mk||r.target_mk>r.dry_mk||
 r.outlet_mk<r.target_mk||r.outlet_mk>r.dry_mk||
 r.recycle_mg>LIMIT||r.evaporate_mg>LIMIT||r.max_evaporate_mg>LIMIT||
 r.evaporate_mg>r.max_evaporate_mg||r.fan_mj>LIMIT||r.air_ml>LIMIT||
 r.air_capacity_uj_per_mk>LIMIT)return false;
 if(r.evaporate_mg&&(!r.fan_mj||!r.air_ml||!r.air_capacity_uj_per_mk||
 r.humidity_bp>=r.max_humidity_bp||r.wet_mk==r.dry_mk))return false;
 if(!r.evaporate_mg&&r.outlet_mk!=r.dry_mk)return false;
 // Sensible heat removal <= latent absorption, with fan heat conservatively
 // deposited in air. All integer products bounded by declared input limits.
 const U cooling_uj=static_cast<U>(r.dry_mk-r.outlet_mk)*r.air_capacity_uj_per_mk;
 const U latent_uj=r.evaporate_mg*LATENT_MJ_PER_MG*1000ULL;
 const U fan_uj=r.fan_mj*1000ULL;
 return cooling_uj+fan_uj<=latent_uj;
}
constexpr bool calci(const State& s,const Request& r,State& out){
 if(!eligible(s,r)||r.recycle_mg>s.water.collected_mg||
 r.recycle_mg>LIMIT-s.water.reservoir_mg)return false;
 State z=s;z.water.collected_mg-=r.recycle_mg;z.water.reservoir_mg+=r.recycle_mg;
 if(r.evaporate_mg>z.water.reservoir_mg||r.evaporate_mg>LIMIT-z.water.air_mg||
 r.fan_mj>LIMIT-z.water.energy_mj||r.fan_mj>ENERGY_LIMIT-z.fan_mj||
 r.air_ml>ENERGY_LIMIT-z.air_ml||r.evaporate_mg*LATENT_MJ_PER_MG>ENERGY_LIMIT-z.latent_mj)return false;
 z.water.reservoir_mg-=r.evaporate_mg;z.water.air_mg+=r.evaporate_mg;
 z.water.energy_mj+=r.fan_mj;z.fan_mj+=r.fan_mj;z.latent_mj+=r.evaporate_mg*LATENT_MJ_PER_MG;
 z.air_ml+=r.air_ml;z.water.last_as=r.now_as;
 z.water.route=r.evaporate_mg?lot23::Route::BiDi:lot23::Route::idle;
 out=z;return true;
}
// Independent signed-delta witness (shared eligibility contract).
constexpr bool calcu(const State& a,const Request& r,const State& b){
 if(!eligible(a,r)||!valid(b)||b.water.last_as!=r.now_as||
 b.water.route!=(r.evaporate_mg?lot23::Route::BiDi:lot23::Route::idle)||
 r.recycle_mg>a.water.collected_mg||r.recycle_mg>LIMIT-a.water.reservoir_mg||
 r.evaporate_mg>a.water.reservoir_mg+r.recycle_mg)return false;
 const auto delta=[](U x,U y){return static_cast<long long>(y)-static_cast<long long>(x);};
 const auto e=static_cast<long long>(r.evaporate_mg),c=static_cast<long long>(r.recycle_mg),f=static_cast<long long>(r.fan_mj);
 return delta(a.water.air_mg,b.water.air_mg)==e&&delta(a.water.reservoir_mg,b.water.reservoir_mg)==c-e&&
 delta(a.water.collected_mg,b.water.collected_mg)==-c&&
 delta(a.water.energy_mj,b.water.energy_mj)==f&&delta(a.fan_mj,b.fan_mj)==f&&
 delta(a.latent_mj,b.latent_mj)==e*static_cast<long long>(LATENT_MJ_PER_MG)&&
 delta(a.air_ml,b.air_ml)==static_cast<long long>(r.air_ml)&&
 a.water.air_mg+a.water.reservoir_mg+a.water.collected_mg==b.water.air_mg+b.water.reservoir_mg+b.water.collected_mg;
}
constexpr bool cycle(const lot22::Model& model,const Request& r,State& s){
 State z{};
 if(!lot22::qualified(model)||!calci(s,r,z)||!calcu(s,r,z))return false;
 s=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
// Simulation only. Wet bulb, moisture capacity and air heat capacity are
// supplied boundary conditions, not a validated psychrometric solver.
// No actuator interfaces, material authorization or physical timing claim.
}
